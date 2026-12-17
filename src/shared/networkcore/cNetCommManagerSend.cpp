// networkcore (PROVISIONAL file).
#include "networkcore/cNetComm.h"

extern int g_nNetState82DE3F90; // retail 82DE3F90 PROVISIONAL name

// retail 82467BF0: the message's first byte has to be its id. Types 0 and 3 send with flag 0, the others with 1.
Fun_Runtime::RetVal cNetCommManager::SendMsgTo(BYTE nMsgId, BYTE nType, int nNetID, void* pMessage, int nSize)
{
    EnterCriticalSection(&m_SendSection);
    BYTE nDataId = *static_cast<BYTE*>(pMessage);
    if (g_nNetState82DE3F90 == 2 || g_nNetState82DE3F90 == 4 || m_bSendDisabled)
    {
        LeaveCriticalSection(&m_SendSection);
        return g_NetCommOk;
    }
    if (nDataId != nMsgId)
    {
        NetworkCoreLog(g_pNetworkLog, L"NetworkCommLink::SendMsgTo - MsgId to send not same as Data");
        LeaveCriticalSection(&m_SendSection);
        return g_NetCommFailed;
    }
    Fun_Runtime::RetVal result;
    switch (nType)
    {
    case 0:
    case 3:
        result = SendPacket(0, nNetID, pMessage, nSize);
        break;
    case 1:
    case 2:
    case 4:
        result = SendPacket(1, nNetID, pMessage, nSize);
        break;
    default:
        LeaveCriticalSection(&m_SendSection);
        return g_NetCommFailed;
    }
    if (result.m_nCode < 0)
    {
        LeaveCriticalSection(&m_SendSection);
        if (result.m_nCode == -0x3F7)
            return g_NetCommOk;
        return result;
    }
    if (GetTickCount() - m_nRateTime > 1000)
    {
        m_nSendRate = m_nWindowBytes;
        m_nWindowBytes = 0;
        m_nRateTime = GetTickCount();
    }
    m_nWindowBytes += nSize;
    m_nBytesSent += nSize;
    LeaveCriticalSection(&m_SendSection);
    return g_NetCommOk;
}
