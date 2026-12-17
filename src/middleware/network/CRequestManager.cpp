// Network middleware: CRequestManager's queue of pending requests. The source path is not evidenced; method names
// come from the lock-owner strings. The queue, node and request types are PROVISIONAL (only their callees are seen).
#include "CNetworkLock.h"

// Built for size, like CNetworkManager.cpp.
#pragma optimize("s", on)

class CRequest
{
public:
    BOOL IsValid();               // retail 82A9B710
    BOOL IsReady();               // retail 82A9B720
    __declspec(noinline) void SetStatus(int nStatus);  // retail 82A9C0D0
    void Cancel();                // retail 82A9C280
    int Allocate(int nSize);      // retail 82A9BCE8 PROVISIONAL name
    int Reallocate(int nSize);    // retail 82A9BDA8 PROVISIONAL name
    int SetError(int nError, const char* pMessage, ...); // retail 82A9B068 PROVISIONAL name (variadic)
    static __int64 RetTime(void* pClock); // retail 82A99580 PROVISIONAL name; declared only
    static void* RetClock();              // retail 82A99228 PROVISIONAL name; declared only

    DWORD m_Unknown00[5];
    int m_nState;           // +0x14
    int m_nStatus;          // +0x18
    char* m_pData;          // +0x1C PROVISIONAL names from here on
    int m_nUnknown20;       // +0x20
    int m_nDataSize;        // +0x24
    int m_nBufferSize;      // +0x28 PROVISIONAL name
    DWORD m_Unknown2C[3];
    __int64 m_llStartTime;  // +0x38 PROVISIONAL name
    DWORD m_Unknown40[2];
    int m_nNeededSize;      // +0x48 PROVISIONAL name
};

extern void* (*g_pfnRequestAlloc)(int);  // retail 82BA37F4 PROVISIONAL name
extern void (*g_pfnRequestFree)(void*);  // retail 82BA37F0 PROVISIONAL name

// retail 82A9BCE8
int CRequest::Allocate(int nSize)
{
    if (nSize <= 0)
        return SetError(-99, "Can't allocate buffer of 0 or negative size.");
    if (m_pData != 0 && m_nBufferSize > 0)
        return SetError(-99, "Buffer already exists.  Can't allocate new, use ReAllocateDataBuffer.");
    m_pData = static_cast<char*>(g_pfnRequestAlloc(nSize));
    m_nUnknown20 = 0;
    m_nDataSize = 0;
    if (m_pData != 0)
    {
        m_nBufferSize = nSize;
        return 0;
    }
    m_pData = 0;
    m_nBufferSize = 0;
    return SetError(-99, "Could not allocate raw request buffer");
}

// retail 82A9BDA8
int CRequest::Reallocate(int nSize)
{
    if (nSize <= 0)
        return SetError(-99, "Can't reallocate buffer where new size is 0 or negative size.");
    if (m_pData == 0 || m_nBufferSize <= 0)
        return Allocate(nSize);
    int nNewSize = nSize + 0x40;
    char* pData = static_cast<char*>(g_pfnRequestAlloc(nNewSize));
    if (pData == 0)
        return SetError(-99, "Could not reallocate buffer, leaving old buffer untouched.");
    memcpy(pData, m_pData, m_nDataSize);
    g_pfnRequestFree(m_pData);
    m_pData = pData;
    m_nBufferSize = nNewSize;
    return 0;
}

class CRequestNode
{
public:
    static void* operator new(size_t nSize); // retail 82A9EF90
    CRequestNode(CRequest* pRequest);        // retail 82A9EF68
    ~CRequestNode();                         // retail 82A9EF80
    static void operator delete(void* p);    // retail 82A9B0A0

    CRequestNode* m_pNext; // +0x00
    CRequestNode* m_pPrev; // +0x04
    CRequest* m_pRequest;  // +0x08
};

class CRequestList
{
public:
    BOOL Add(CRequestNode* pNode);                   // retail 82A9B218
    void First();                                    // retail 82A9B290
    void Next();                                     // retail 82A9B2A0
    CRequest* Current();                             // retail 82A9B2C8
    BOOL Remove(CRequestNode* pNode, BOOL bDelete);  // retail 82A9B2E8

    BOOL IsEmpty() const { return m_pCurrent == NULL; }

    CRequestNode* m_pHead;    // +0x00
    CRequestNode* m_pTail;    // +0x04
    CRequestNode* m_pCurrent; // +0x08
    int m_nCount;             // +0x0C
};

// PROVISIONAL: the object that owns the request currently being processed.
class CRequestProcessor
{
public:
    void Abort(); // retail 82A9D3C8 PROVISIONAL name; declared only

    DWORD m_Unknown00[18];
    CRequest* m_pRequest; // +0x48
};

class CRequestManager
{
public:
    int PrepareForShutdown();                // retail 82A9CA68
    int SubmitRequest(CRequest* pRequest);   // retail 82A9CB08
    int RemoveRequest(CRequest* pRequest);   // retail 82A9CBC8
    CRequest* GetNextRequest();              // retail 82A9CC80

    static CRequestManager* ms_pInstance;          // retail 82D2B280 PROVISIONAL name
    static CRequestProcessor* ms_pProcessor;       // retail 82D2B284 PROVISIONAL name

    DWORD m_Unknown00[3];
    const char* m_szCategory; // +0x0C
    DWORD m_Unknown10;
    CRequestList m_Requests;  // +0x14
    int m_bAccepting;         // +0x24
    int m_bHold;              // +0x28
    CNetworkLock m_Lock;      // +0x2C
};

CRequestManager* CRequestManager::ms_pInstance = NULL;
CRequestProcessor* CRequestManager::ms_pProcessor = NULL;

int CRequestManager::PrepareForShutdown()
{
    m_bAccepting = 0;
    if (!m_Lock.TryEnter("CRequestManager::PrepareForShutdown"))
        return -696;
    m_Requests.First();
    while (m_Requests.m_pCurrent != NULL)
    {
        CRequest* pRequest = m_Requests.Current();
        if (pRequest->m_nState == 101 || pRequest->m_nState == 115)
            m_Requests.Next();
        else
        {
            pRequest->Cancel();
            m_Requests.First();
        }
    }
    m_Lock.Leave("CRequestManager::PrepareForShutdown");
    return 0;
}

int CRequestManager::SubmitRequest(CRequest* pRequest)
{
    if (!m_bAccepting)
        return -699;
    if (!pRequest->IsValid())
        return -700;
    // ORIGINAL BUG: the lock is taken under PrepareForShutdown's name.
    if (!m_Lock.TryEnter("CRequestManager::PrepareForShutdown"))
        return -696;
    int nResult;
    if (!m_Requests.Add(new CRequestNode(pRequest)))
        nResult = -698;
    else
        nResult = 0;
    m_Lock.Leave("CRequestManager::SubmitRequest");
    return nResult;
}

int CRequestManager::RemoveRequest(CRequest* pRequest)
{
    if (!m_Lock.TryEnter("CRequestManager::RemoveRequest"))
        return -696;
    NetworkLog(5, m_szCategory, "Removing Request", pRequest);
    int nResult = -697;
    m_Requests.First();
    CRequest* pCurrent;
    while ((pCurrent = m_Requests.Current()) != NULL)
    {
        if (pCurrent == pRequest)
        {
            m_Requests.Remove(m_Requests.m_pCurrent, TRUE);
            nResult = 0;
            break;
        }
        m_Requests.Next();
    }
    m_Lock.Leave("CRequestManager::RemoveRequest");
    return nResult;
}

CRequest* CRequestManager::GetNextRequest()
{
    // ORIGINAL BUG: the lock is taken under RemoveRequest's name.
    if (!m_Lock.TryEnter("CRequestManager::RemoveRequest"))
        return NULL;
    CRequest* pRequest;
    if (m_bHold)
        pRequest = NULL;
    else
    {
        m_Requests.First();
        for (;;)
        {
            pRequest = m_Requests.Current();
            if (!pRequest)
            {
                pRequest = NULL;
                break;
            }
            if (pRequest->IsReady())
            {
                m_Requests.Remove(m_Requests.m_pCurrent, TRUE);
                pRequest->SetStatus(0x100);
                break;
            }
            m_Requests.Next();
        }
    }
    m_Lock.Leave("CRequestManager::GetNextRequest");
    return pRequest;
}

void CRequest::SetStatus(int nStatus)
{
    m_nStatus = nStatus;
    if (nStatus == 0x300)
    {
        m_llStartTime = RetTime(RetClock());
        if (m_nNeededSize > m_nBufferSize && Reallocate(m_nNeededSize) != 0)
        {
            m_nStatus = 0x2000;
            SetError(-99, "ALLOCATION Failed, could not reallocate Request buffer, setting to error status.");
        }
    }
    if (m_nStatus == 0x2000)
        m_llStartTime = 0;
    else if (m_nStatus == 0x1000)
        m_llStartTime = RetTime(RetClock()) - m_llStartTime;
}

#pragma optimize("", on)
void CRequest::Cancel()
{
    SetStatus(0x103000);
    if (CRequestManager::ms_pInstance && CRequestManager::ms_pInstance->RemoveRequest(this) == -697)
    {
        CRequestProcessor* pProcessor = CRequestManager::ms_pProcessor;
        if (pProcessor && this == pProcessor->m_pRequest)
            pProcessor->Abort();
    }
}

#pragma optimize("s", on)

BOOL CRequestList::Remove(CRequestNode* pNode, BOOL bDelete)
{
    if (!pNode)
        return FALSE;
    if (m_pHead == pNode)
        m_pHead = pNode->m_pNext;
    if (m_pTail == pNode)
        m_pTail = pNode->m_pPrev;
    if (pNode->m_pPrev)
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
    if (pNode->m_pNext)
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
    if (pNode == m_pCurrent)
        m_pCurrent = pNode->m_pNext;
    if (bDelete)
        delete pNode;
    --m_nCount;
    return TRUE;
}
