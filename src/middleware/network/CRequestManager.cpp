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
    void SetStatus(int nStatus);  // retail 82A9C0D0
    void Cancel();                // retail 82A9C280

    DWORD m_Unknown00[5];
    int m_nState; // +0x14
};

class CRequestNode
{
public:
    static void* operator new(size_t nSize); // retail 82A9EF90
    CRequestNode(CRequest* pRequest);        // retail 82A9EF68

    DWORD m_Unknown00[3];
};

class CRequestList
{
public:
    BOOL Add(CRequestNode* pNode);                   // retail 82A9B218
    void First();                                    // retail 82A9B290
    void Next();                                     // retail 82A9B2A0
    CRequest* Current();                             // retail 82A9B2C8
    void Remove(CRequestNode* pHead, BOOL bDelete);  // retail 82A9B2E8

    BOOL IsEmpty() const { return m_pHead == NULL; }

    DWORD m_Unknown00[2];
    CRequestNode* m_pHead; // +0x08
};

class CRequestManager
{
public:
    int PrepareForShutdown();                // retail 82A9CA68
    int SubmitRequest(CRequest* pRequest);   // retail 82A9CB08
    int RemoveRequest(CRequest* pRequest);   // retail 82A9CBC8
    CRequest* GetNextRequest();              // retail 82A9CC80

    DWORD m_Unknown00[3];
    const char* m_szCategory; // +0x0C
    DWORD m_Unknown10;
    CRequestList m_Requests;  // +0x14
    DWORD m_Unknown20;
    int m_bAccepting;         // +0x24
    int m_bHold;              // +0x28
    CNetworkLock m_Lock;      // +0x2C
};

int CRequestManager::PrepareForShutdown()
{
    m_bAccepting = 0;
    if (!m_Lock.TryEnter("CRequestManager::PrepareForShutdown"))
        return -696;
    m_Requests.First();
    while (!m_Requests.IsEmpty())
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
            m_Requests.Remove(m_Requests.m_pHead, TRUE);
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
                m_Requests.Remove(m_Requests.m_pHead, TRUE);
                pRequest->SetStatus(0x100);
                break;
            }
            m_Requests.Next();
        }
    }
    m_Lock.Leave("CRequestManager::GetNextRequest");
    return pRequest;
}
