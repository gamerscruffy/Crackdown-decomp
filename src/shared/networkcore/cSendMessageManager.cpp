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
