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

extern void sub_8246E978(void* pThis); // sub-object dtor (shared)
extern int g_nNetDefault_8308DEBC;     // PROVISIONAL name

// retail 82464DA8 - PROVISIONAL name: releases the three owned members of a cNetComm. The object at +0x70 has three embedded sub-objects
// (+0x38, +0x24, +0x10, each given vtable 0x820A1900 and destroyed) before being freed; the object at +0x6C is deleted through vtable slot 0;
// the object at +0x68 has one sub-object at +4 destroyed before being freed. Each pointer is cleared.
int* cNetComm_ReleaseMembers_82464DA8(int* pResult, char* pThis)
{
    char* pObj = *(char**)(pThis + 0x70);
    if (pObj != 0)
    {
        *(unsigned*)(pObj + 0x38) = 0x820A1900;
        sub_8246E978(pObj + 0x38);
        *(unsigned*)(pObj + 0x24) = 0x820A1900;
        sub_8246E978(pObj + 0x24);
        *(unsigned*)(pObj + 0x10) = 0x820A1900;
        sub_8246E978(pObj + 0x10);
        operator delete(pObj);
        *(int*)(pThis + 0x70) = 0;
    }
    char* pDel = *(char**)(pThis + 0x6C);
    if (pDel != 0)
    {
        ((void(*)(char*, int))*(int*)*(int*)pDel)(pDel, 1);
        *(int*)(pThis + 0x6C) = 0;
    }
    pObj = *(char**)(pThis + 0x68);
    if (pObj != 0)
    {
        *(unsigned*)(pObj + 4) = 0x820A1900;
        sub_8246E978(pObj + 4);
        operator delete(pObj);
        *(int*)(pThis + 0x68) = 0;
    }
    *pResult = g_nNetDefault_8308DEBC;
    return pResult;
}
