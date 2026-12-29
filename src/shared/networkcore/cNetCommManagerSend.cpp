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
    int tmp[1];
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

extern int g_nNetBusy_82DE3EA8; // PROVISIONAL name (also used by cNetBaseManager.cpp)
extern int* sub_82468310(int* pRetOut, char* pComm, int nArg1, int nArg2); // PROVISIONAL: sends the 0x0A-type message
extern int* sub_8246C5A8(int* pRetOut, int nSendMgr, int nMsgId, char* pMessage, int nSize, int nNetID, int nFlag);

#pragma pack(push, 1)
struct sNetPing_82468010
{
    BYTE m_nId;     // 0x0A
    DWORD m_nTick;  // GetTickCount()
    DWORD m_nValue; // copied from message +1
};
#pragma pack(pop)

// retail 82468010 - PROVISIONAL name: send-callback for the manager pManager (+0x328 = receiving comm, +0x330 its id). A message to the
// manager's own id is dropped unless busy flag 82DE3EA8 is set and the message id is 0x21. Ids 9/10/0x18-0x1A/0x1C are re-dispatched
// (9 builds and sends a 0x0A ping packet), anything else goes through 8246C5A8 with flag 2 (0x18-0x1C family: flag 1). A negative
// result is stored in the manager's +0x338; the function always returns the default result.
int* cNetCommManager_SendCallback_82468010(int* pResult, char* pManager, int nNetID, int nUnused, char* pMessage, int nSize)
{
    char* pComm = *(char**)(pManager + 0x328);
    int nResult = g_nNetDefault_8308DEBC;
    if (pComm != 0)
    {
        if (nNetID == 0)
            nNetID = *(int*)(pManager + 0x330);
        BYTE nMsgId = (BYTE)pMessage[0];
        bool bSend = true;
        if (nNetID == *(int*)(pManager + 0x330) && (g_nNetBusy_82DE3EA8 == 0 || nMsgId != 0x21))
            bSend = false;
        if (bSend)
        {
            int* pRet;
            int aRet[4];
            switch (nMsgId)
            {
            case 9:
            {
                sNetPing_82468010 ping;
                ping.m_nId = 0x0A;
                ping.m_nValue = *(DWORD*)(pMessage + 1);
                ping.m_nTick = GetTickCount();
                cNetCommManager* pNetComm = (cNetCommManager*)g_pSessionOwner_82DE3EA0;
                Fun_Runtime::RetVal r = pNetComm->SendMsgTo(0x0A, 0, nNetID, &ping, 9);
                aRet[0] = r.m_nCode;
                pRet = aRet;
                break;
            }
            case 10:
                pRet = sub_82468310(aRet, g_pSessionOwner_82DE3EA0, *(int*)(pMessage + 5), *(int*)(pMessage + 1));
                break;
            case 0x18:
            case 0x19:
            case 0x1A:
            case 0x1C:
                pRet = sub_8246C5A8(aRet, *(int*)(pComm + 0x6C), nMsgId, pMessage, nSize, nNetID, 1);
                break;
            default:
                pRet = sub_8246C5A8(aRet, *(int*)(pComm + 0x6C), nMsgId, pMessage, nSize, nNetID, 2);
                break;
            }
            nResult = *pRet;
            *(int*)(pComm + 0x14) += nSize;
        }
        if (nResult < 0)
            *(int*)(pManager + 0x338) = nResult;
    }
    *pResult = g_nNetDefault_8308DEBC;
    return pResult;
}

extern char* g_p82DE25C0;      // retail 82DE25C0 (+0x10: current time)
extern void* g_p82DE3EA8;      // retail 82DE3EA8

#pragma pack(push, 1)
struct sNetTextMsg82466AC0 // message 0x15
{
    BYTE m_nId;
    DWORD m_nValue;
    wchar_t m_wszText[200];
    DWORD m_nTime;
};
#pragma pack(pop)

// retail 82466AC0 (PROVISIONAL name): sends text (below 200 characters) and a value as message 0x15 to the NetComm at +0x32C.
Fun_Runtime::RetVal cNetCommManager_SendText_82466AC0(cNetCommManager* pManager, const wchar_t* pText, DWORD nValue)
{
    char* pTarget = *reinterpret_cast<char**>(reinterpret_cast<char*>(pManager) + 0x32C);
    if (pTarget != 0)
    {
        sNetTextMsg82466AC0 tMsg;
        tMsg.m_nId = 0x15;
        tMsg.m_nValue = nValue;
        if (g_p82DE3EA8 != 0)
            tMsg.m_nTime = *reinterpret_cast<DWORD*>(g_p82DE25C0 + 0x10) + 10;
        if (wcslen(pText) < 200)
        {
            size_t nLen = wcslen(pText);
            if (nLen != 0)
            {
                wcsncpy(tMsg.m_wszText, pText, nLen - 1);
                tMsg.m_wszText[nLen - 1] = 0;
            }
            return pManager->SendMsgTo(tMsg.m_nId, 2, *reinterpret_cast<int*>(pTarget + 0x58), &tMsg, sizeof(tMsg));
        }
    }
    return g_NetCommFailed;
}

#pragma pack(push, 1)
struct sNetTextMsg82466BC8 // message 0x16
{
    BYTE m_nId;
    DWORD m_nValue;
    DWORD m_nValue2;
    wchar_t m_wszText[200];
};
#pragma pack(pop)

// retail 82466BC8 (PROVISIONAL name): sends text (below 200 characters) and two values as message 0x16 to the given NetComm.
Fun_Runtime::RetVal cNetCommManager_SendText_82466BC8(cNetCommManager* pManager, const wchar_t* pText, DWORD nValue, DWORD nValue2, char* pTarget)
{
    if (pTarget != 0)
    {
        sNetTextMsg82466BC8 tMsg;
        tMsg.m_nId = 0x16;
        tMsg.m_nValue = nValue;
        tMsg.m_nValue2 = nValue2;
        if (wcslen(pText) < 200)
        {
            size_t nLen = wcslen(pText);
            if (nLen != 0)
            {
                wcsncpy(tMsg.m_wszText, pText, nLen - 1);
                tMsg.m_wszText[nLen - 1] = 0;
            }
            return pManager->SendMsgTo(tMsg.m_nId, 2, *reinterpret_cast<int*>(pTarget + 0x58), &tMsg, sizeof(tMsg));
        }
    }
    return g_NetCommFailed;
}
