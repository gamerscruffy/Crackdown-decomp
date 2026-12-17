// networkcore (PROVISIONAL file).
#include "networkcore/cNetComm.h"

// retail 8246CFC8: types 0-2 go into one of the manager's own queues, 3 and 4 straight to the net comm manager.
Fun_Runtime::RetVal cSendMessageManager::SendMessage(BYTE nType, BYTE nMsgId, int nNetID, void* pMessage, int nSize)
{
    if (static_cast<int>(nMsgId) > 0xFF)
    {
        NetworkCoreLog(g_pNetworkLog, L"cSendMessageManager - Reached SendMessage Buffer Limit - Bad Connection");
        return g_NetCommFailed;
    }
    BYTE* pItem;
    switch (nType)
    {
    case 0:
        pItem = AllocateSendItem(2, nSize);
        ++m_nSendCount;
        break;
    case 1:
        pItem = AllocateSendItem(1, nSize);
        if (!pItem)
        {
            Fun_Runtime::RetVal full;
            full.m_nCode = 3;
            return full;
        }
        break;
    case 2:
        pItem = AllocateSendItem(0, nSize);
        break;
    case 3:
        g_pNetCommManager->SendMsgTo(nMsgId, 2, nNetID, pMessage, nSize);
        return g_NetCommOk;
    case 4:
        g_pNetCommManager->SendMsgTo(nMsgId, 1, nNetID, pMessage, nSize);
        return g_NetCommOk;
    default:
        return g_NetCommFailed;
    }
    if (GetTickCount() - m_nRateTime > 1000)
    {
        m_nRateTime = GetTickCount();
        m_nLastSendRate = m_nSendCount;
        m_nSendCount = 0;
    }
    if (!pItem)
        return g_NetCommFailed;
    pItem[0] = nMsgId;
    *reinterpret_cast<cNetComm**>(pItem + 8) = m_pNetComm;
    m_nLastNetID = nNetID;
    if (static_cast<unsigned int>(nSize) >= 0x400)
        return g_NetCommFailed;
    memcpy(pItem + 0xC, pMessage, nSize);
    return g_NetCommOk;
}
