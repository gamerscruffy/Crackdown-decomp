// networkcore (PROVISIONAL file).
#include "networkcore/cNetComm.h"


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

extern int* sub_82464E98(int* pRetOut, char* pComm); // cNetComm::CreateReceivedMessageBuffer
extern int* sub_82464F80(int* pRetOut, char* pComm); // cNetComm::CreateSendMessageManager
extern int g_nNetDefault_8308DEBC;                   // PROVISIONAL name
extern int g_nNetFailed_82C624B8;                    // PROVISIONAL name

// retail 824649D8 - PROVISIONAL name: attaches the comm record pInfo->+4 to the manager pThis. Copies pInfo's fields into the comm
// (+0x50/+0x51/+0x52 bytes, +0x58 id). A set pInfo->+8 flag registers it as the receiving comm (+0x328/+0x354/+0x330) and creates its
// received-message buffer; otherwise it creates the send manager and calls vtable slot 2. A set pInfo->+9 flag also registers it as the
// sending comm (+0x32C/+0x334). A negative step returns 82C624B8.
int* cNetCommManager_AttachComm_824649D8(int* pResult, char* pThis, int* pInfo)
{
    int tmp[4];
    char* pComm = (char*)pInfo[1];
    pComm[0x50] = (char)pInfo[0];
    pComm[0x51] = *((char*)pInfo + 9);
    pComm[0x52] = *((char*)pInfo + 8);
    *(int*)(pComm + 0x58) = pInfo[3];
    if (*((unsigned char*)pInfo + 8) != 0)
    {
        *(char**)(pThis + 0x354) = pComm;
        *(char**)(pThis + 0x328) = pComm;
        *(int*)(pThis + 0x330) = pInfo[3];
        if (*sub_82464E98(tmp, pComm) < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
    }
    else
    {
        if (*sub_82464F80(tmp, pComm) < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
        if (*((int*(*)(int*, char*))((int*)*(int*)pComm)[2])(tmp, pComm) < 0)
        {
            *pResult = g_nNetFailed_82C624B8;
            return pResult;
        }
    }
    if (*((unsigned char*)pInfo + 9) != 0)
    {
        *(char**)(pThis + 0x32C) = pComm;
        *(int*)(pThis + 0x334) = pInfo[3];
    }
    *pResult = g_nNetDefault_8308DEBC;
    return pResult;
}

extern char* g_pSessionOwner_82DE3EA0;

// retail 82464BB0 - PROVISIONAL name: finds the comm for the id at pRec+0xA010 (0 = the manager's sending comm at +0x32C, otherwise the
// entry of the list at +0x2BC whose comm +0x58 matches) and calls its vtable slot 0xB. A missing comm returns 82C624B8.
int* cNetCommManager_ForwardToComm_82464BB0(int* pResult, int nUnused, char* pRec)
{
    unsigned int nId = *(unsigned int*)(pRec + 0xA010);
    char* pComm;
    if (nId == 0)
        pComm = *(char**)(g_pSessionOwner_82DE3EA0 + 0x32C);
    else
    {
        char* pEntry = *(char**)(g_pSessionOwner_82DE3EA0 + 0x2BC);
        for (;;)
        {
            if (pEntry == 0)
            {
                *pResult = g_nNetFailed_82C624B8;
                return pResult;
            }
            if (*(unsigned int*)(*(char**)(pEntry + 0xC) + 0x58) == nId)
                break;
            pEntry = *(char**)(pEntry + 4);
        }
        pComm = *(char**)(pEntry + 0xC);
    }
    if (pComm == 0)
    {
        *pResult = g_nNetFailed_82C624B8;
        return pResult;
    }
    ((void(*)(int*, char*))((int*)*(int*)pComm)[0xB])(pResult, pComm);
    return pResult;
}
