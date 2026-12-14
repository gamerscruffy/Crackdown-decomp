// networkcore\cNetComm.cpp (path from the assert strings). Partly written; the member, global and
// callee names are PROVISIONAL, taken from how they are used and from the message text.
#include "fundamental/Memory.h"
#include "cNetComm.h"

QLIST_WITH_POOL_CTOR(sSendItem, 50)
QLIST_WITH_POOL_CTOR(sSendItem, 100)
QLIST_WITH_POOL_CTOR(sReceiveItem, 1000)
QLIST_WITH_POOL_CTOR(sReceivedItem, 100)

Fun_Runtime::RetVal cNetComm::CreateReceivedMessageBuffer()
{
    Fun_Runtime::RetVal result = g_NetCommOk;
    cReceivedMessageBuffer* pBuffer = new((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcore\\cNetComm.cpp", 181)
        cReceivedMessageBuffer;
    m_pReceivedMessageBuffer = pBuffer;
    result = pBuffer->Initialize();
    if (result.m_nCode < 0)
        return result;
    m_pReceivedMessageBuffer->m_pNetComm = this;
    return result;
}

Fun_Runtime::RetVal cNetComm::CreateSendMessageManager()
{
    Fun_Runtime::RetVal result = g_NetCommOk;
    m_pSendMessageManager = new((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcore\\cNetComm.cpp", 212)
        cSendMessageManager(this);
    result = m_pSendMessageManager->Initialize();
    return result;
}

Fun_Runtime::RetVal cNetComm::CreateReceiveMessageManager()
{
    Fun_Runtime::RetVal result = g_NetCommOk;
    cReceiveMessageManager* pManager = new((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcore\\cNetComm.cpp", 239)
        cReceiveMessageManager;
    m_pReceiveMessageManager = pManager;
    pManager->m_pNetComm = this;
    pManager->m_Unknown00 = 0;
    pManager->m_Unknown1C = 0;
    result = g_NetCommOk;
    return result;
}

Fun_Runtime::RetVal cNetComm::SendMessageTo(BYTE nType, BYTE nMsgId, void* pMessage, int nSize)
{
    Fun_Runtime::RetVal result = g_NetCommOk;
    if (m_bIsMaster)
    {
        NetworkCoreLog(g_pNetworkLog, L"cNetComm::SendMessageTo-Cannot be Master ID%d NetID%d", m_nMasterID, m_nNetID);
        return g_NetCommFailed;
    }
    if (!g_bNetworkMaster && nType != 2)
    {
        if (!m_pSendMessageManager)
        {
            NetworkCoreLog(g_pNetworkLog, L"cNetComm::SendMessageTo - No Send Message Manager%d NetID%d", m_nMasterID,
                           m_nNetID);
            return g_NetCommFailed;
        }
        EnterCriticalSection(&m_Section);
        if (m_pSendMessageManager && m_pSendMessageManager->m_bEnabled)
            result = m_pSendMessageManager->SendMessage(nType, nMsgId, m_nNetID, pMessage, nSize);
        LeaveCriticalSection(&m_Section);
        return result;
    }
    return g_pNetCommManager->SendMsgTo(nMsgId, nType, m_nNetID, pMessage, nSize);
}
