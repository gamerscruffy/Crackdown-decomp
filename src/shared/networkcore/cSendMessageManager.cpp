// networkcore (PROVISIONAL file).
#include "networkcore/cNetComm.h"
#include "networkcore/cNetCommManager.h"

// retail 8246CD00: true when the item is dealt with (result code 1), otherwise the send's failure code.
Fun_Runtime::RetVal sSendItem::Unknown8246CD00(int nLastNetID)
{
    Fun_Runtime::RetVal result;
    result.m_nCode = 1;
    BYTE nFlag = 0;
    switch (*reinterpret_cast<unsigned int*>(m_Data + 0x4))
    {
    case 0:
        nFlag = 2;
        break;
    case 1:
    case 2:
        nFlag = 1;
        break;
    }
    if (g_nNetState82DE3F90 == 2 || g_nNetState82DE3F90 == 4)
    {
        return result;
    }
    Fun_Runtime::RetVal sent = g_pNetCommManager->SendMsgTo(
        m_Data[0], nFlag, nLastNetID, m_Data + 0xC, *reinterpret_cast<int*>(m_Data + 0x40C));
    if (sent.m_nCode != g_NetCommOk.m_nCode)
    {
        result = sent;
    }
    return result;
}

// retail 8246CEA8: takes a free item from queue nQueue (0 = m_Queue, 1 = m_ListA, 2 = m_ListB) and stamps it.
BYTE* cSendMessageManager::AllocateSendItem(int nQueue, int nSize)
{
    sSendItem* pItem = 0;
    switch (static_cast<unsigned int>(nQueue))
    {
    case 0:
        EnterCriticalSection(&m_aQueueLocks[0]);
        pItem = m_Queue.AddTail();
        LeaveCriticalSection(&m_aQueueLocks[0]);
        break;
    case 1:
        EnterCriticalSection(&m_aQueueLocks[1]);
        pItem = m_ListA.AddTail();
        LeaveCriticalSection(&m_aQueueLocks[1]);
        break;
    case 2:
        if (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x48) > 100)
            return 0;
        EnterCriticalSection(&m_aQueueLocks[2]);
        pItem = m_ListB.AddTail();
        LeaveCriticalSection(&m_aQueueLocks[2]);
        break;
    }
    if (pItem)
    {
        *reinterpret_cast<int*>(pItem->m_Data + 0x4) = nQueue;
        *reinterpret_cast<int*>(pItem->m_Data + 0x8) = 0;
        *reinterpret_cast<int*>(pItem->m_Data + 0x40C) = nSize;
    }
    return reinterpret_cast<BYTE*>(pItem);
}

// retail 8246D1B0: sends every item in m_Queue, giving each one that went out back to the pool.
Fun_Runtime::RetVal cSendMessageManager::ProcessSendQueue()
{
    Fun_Runtime::RetVal result = g_NetCommOk;
    EnterCriticalSection(&m_aQueueLocks[0]);
    cSendQueue::QLNode* pNode = m_Queue.GetHead();
    while (pNode)
    {
        cSendQueue::QLNode* pNext = pNode->GetTail();
        result = pNode->Data().Unknown8246CD00(m_nLastNetID);
        if (result.m_nCode == 1)
        {
            m_Queue.RemoveNode(pNode);
            result = g_NetCommOk;
        }
        pNode = pNext;
    }
    LeaveCriticalSection(&m_aQueueLocks[0]);
    return result;
}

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

extern void sub_82549F80(cSendList* pList, void* pNode); // retail 82549F80 (list node removal, not inlined here)
extern char* g_pUnknown82DE3E98;                          // retail 82DE3E98
extern void sub_82B672C4(CRITICAL_SECTION* p);            // retail 82B672C4 (enter)
extern void sub_82B672D4(CRITICAL_SECTION* p);            // retail 82B672D4 (leave)

// retail 8246D2E0 (PROVISIONAL name): packs the queued items of m_ListA into 0x400-byte datagrams (0x10, a 16-bit sequence
// number, then length-prefixed payloads) and sends them, removing each packed item.
Fun_Runtime::RetVal cSendMessageManager::ProcessSendListA()
{
    char* p = reinterpret_cast<char*>(this);
    Fun_Runtime::RetVal result = g_NetCommOk;
    bool bSkip = (g_nNetState82DE3F90 == 2 || g_nNetState82DE3F90 == 4);
    if (!bSkip && *(reinterpret_cast<BYTE*>(g_pNetCommManager) + 0xC) != 0)
    {
        char* pOther = *reinterpret_cast<char**>(g_pUnknown82DE3E98 + 0x88);
        if (pOther != 0 && *reinterpret_cast<unsigned int*>(pOther + 0x50014) > 0xA000)
            return result;
    }
    // ORIGINAL BUG?: retail takes lock [2] (+0x84), the one AllocateSendItem uses for m_ListB, while walking m_ListA.
    CRITICAL_SECTION* pLock = &m_aQueueLocks[2];
    sub_82B672C4(pLock);
    unsigned int nCount = *reinterpret_cast<unsigned int*>(p + 0x34) & 0xFFFF;
    if (nCount > *reinterpret_cast<unsigned short*>(p + 0xAC))
        *reinterpret_cast<unsigned short*>(p + 0xAC) = static_cast<unsigned short>(nCount);
    if (nCount > *reinterpret_cast<unsigned short*>(p + 0xAE))
        *reinterpret_cast<unsigned short*>(p + 0xAE) = static_cast<unsigned short>(nCount);
    if (GetTickCount() - *reinterpret_cast<DWORD*>(p + 0xA8) > 1000)
    {
        *reinterpret_cast<unsigned short*>(p + 0xD4) = *reinterpret_cast<unsigned short*>(p + 0xD0);
        *reinterpret_cast<unsigned short*>(p + 0xD0) = 0;
        *reinterpret_cast<DWORD*>(p + 0xA8) = GetTickCount();
    }
    BYTE aBuffer[0x400];
    BYTE* pWrite = aBuffer;
    int nUsed = 0;
    char* pNode = *reinterpret_cast<char**>(p + 0x2C);
    while (pNode != 0)
    {
        char* pNext = *reinterpret_cast<char**>(pNode + 4);
        if (nUsed == 0)
        {
            aBuffer[0] = 0x10;
            unsigned short nSeq = static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(p + 0xE8) + 1);
            *reinterpret_cast<unsigned short*>(p + 0xE8) = nSeq;
            *reinterpret_cast<unsigned short*>(aBuffer + 1) = nSeq;
            pWrite = aBuffer + 3;
            nUsed = 3;
        }
        unsigned int nLen = *reinterpret_cast<unsigned int*>(pNode + 0x414) & 0xFFFF;
        int nTotal = static_cast<int>(nLen) + nUsed + 2;
        if (nTotal < 0x400)
        {
            *reinterpret_cast<unsigned short*>(pWrite) = static_cast<unsigned short>(nLen);
            pWrite += 2;
            memcpy(pWrite, pNode + 0x14, nLen);
            nUsed = nTotal;
            pWrite += nLen;
            sub_82549F80(&m_ListA, pNode);
        }
        else
        {
            Fun_Runtime::RetVal sent = g_pNetCommManager->SendMsgTo(0x10, 1, m_nLastNetID, aBuffer, nUsed);
            result = sent;
            pWrite = aBuffer;
            pNext = pNode;
            *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pNetComm) + 8) += nUsed;
            nUsed = 0;
        }
        pNode = pNext;
    }
    if (nUsed != 0)
    {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pNetComm) + 8) += nUsed;
        Fun_Runtime::RetVal sent = g_pNetCommManager->SendMsgTo(0x10, 1, m_nLastNetID, aBuffer, nUsed);
        result = sent;
        *reinterpret_cast<unsigned short*>(p + 0xDC) += 1;
        if (GetTickCount() - *reinterpret_cast<DWORD*>(p + 0xD8) > 1000)
        {
            *reinterpret_cast<unsigned short*>(p + 0xDE) = *reinterpret_cast<unsigned short*>(p + 0xDC);
            *reinterpret_cast<unsigned short*>(p + 0xDC) = 0;
            *reinterpret_cast<DWORD*>(p + 0xD8) = GetTickCount();
        }
    }
    sub_82B672D4(pLock);
    return result;
}

// retail 825344D0 (returns nonzero when sending is to be skipped; PROVISIONAL)
unsigned char sub_825344D0()
{
    return g_nNetState82DE3F90 == 2 || g_nNetState82DE3F90 == 4;
}

// retail 8246D530 (PROVISIONAL name): same datagram packing as ProcessSendListA for m_ListB, with message type 0x11 and flag 0.
Fun_Runtime::RetVal cSendMessageManager::ProcessSendListB()
{
    char* p = reinterpret_cast<char*>(this);
    Fun_Runtime::RetVal result = g_NetCommOk;
    CRITICAL_SECTION* pLock = &m_aQueueLocks[2];
    sub_82B672C4(pLock);
    unsigned int nCount = *reinterpret_cast<unsigned int*>(p + 0x48) & 0xFFFF;
    if (nCount > *reinterpret_cast<unsigned short*>(p + 0xAC))
        *reinterpret_cast<unsigned short*>(p + 0xAC) = static_cast<unsigned short>(nCount);
    if (nCount > *reinterpret_cast<unsigned short*>(p + 0xAE))
        *reinterpret_cast<unsigned short*>(p + 0xAE) = static_cast<unsigned short>(nCount);
    if (GetTickCount() - *reinterpret_cast<DWORD*>(p + 0xA8) > 1000)
    {
        *reinterpret_cast<unsigned short*>(p + 0xB0) = *reinterpret_cast<unsigned short*>(p + 0xAC);
        *reinterpret_cast<unsigned short*>(p + 0xAC) = 0;
        *reinterpret_cast<DWORD*>(p + 0xA8) = GetTickCount();
    }
    BYTE aBuffer[0x400];
    BYTE* pWrite = aBuffer;
    int nUsed = 0;
    char* pNode = *reinterpret_cast<char**>(p + 0x40);
    while (pNode != 0)
    {
        char* pNext = *reinterpret_cast<char**>(pNode + 4);
        if (nUsed == 0)
        {
            aBuffer[0] = 0x11;
            unsigned short nSeq = static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(p + 0xE8) + 1);
            *reinterpret_cast<unsigned short*>(p + 0xE8) = nSeq;
            *reinterpret_cast<unsigned short*>(aBuffer + 1) = nSeq;
            pWrite = aBuffer + 3;
            nUsed = 3;
        }
        unsigned int nLen = *reinterpret_cast<unsigned int*>(pNode + 0x414) & 0xFFFF;
        int nTotal = static_cast<int>(nLen) + nUsed + 2;
        if (nTotal < 0x400)
        {
            *reinterpret_cast<unsigned short*>(pWrite) = static_cast<unsigned short>(nLen);
            pWrite += 2;
            memcpy(pWrite, pNode + 0x14, nLen);
            nUsed = nTotal;
            pWrite += nLen;
            sub_82549F80(&m_ListB, pNode);
        }
        else
        {
            if (sub_825344D0() == 0)
            {
                Fun_Runtime::RetVal sent = g_pNetCommManager->SendMsgTo(0x11, 0, m_nLastNetID, aBuffer, nUsed);
                result = sent;
            }
            pWrite = aBuffer;
            pNext = pNode;
            *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pNetComm) + 8) += nUsed;
            nUsed = 0;
        }
        pNode = pNext;
    }
    if (nUsed != 0)
    {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(m_pNetComm) + 8) += nUsed;
        if (!(g_nNetState82DE3F90 == 2 || g_nNetState82DE3F90 == 4))
        {
            Fun_Runtime::RetVal sent = g_pNetCommManager->SendMsgTo(0x11, 0, m_nLastNetID, aBuffer, nUsed);
            result = sent;
        }
        *reinterpret_cast<unsigned short*>(p + 0xB8) += 1;
        if (GetTickCount() - *reinterpret_cast<DWORD*>(p + 0xB4) > 1000)
        {
            *reinterpret_cast<unsigned short*>(p + 0xBA) = *reinterpret_cast<unsigned short*>(p + 0xB8);
            *reinterpret_cast<unsigned short*>(p + 0xB8) = 0;
            *reinterpret_cast<DWORD*>(p + 0xB4) = GetTickCount();
        }
    }
    sub_82B672D4(pLock);
    return result;
}

// retail 8246D760: runs the three send steps at most once every 50ms.
Fun_Runtime::RetVal cSendMessageManager::ProcessSendMessages()
{
    if (GetTickCount() - m_nProcessTime > 50)
    {
        m_bProcessNow = 1;
        m_nProcessTime = GetTickCount();
    }
    else
        m_bProcessNow = 0;

    if (m_bProcessNow)
    {
        Fun_Runtime::RetVal result = ProcessSendQueue();
        if (result.m_nCode != g_NetCommOk.m_nCode)
            return result;
        result = ProcessSendListA();
        if (result.m_nCode != g_NetCommOk.m_nCode)
            return result;
        result = ProcessSendListB();
        if (result.m_nCode != g_NetCommOk.m_nCode)
            return result;
        m_nProcessTime = GetTickCount();
    }
    return g_NetCommOk;
}
