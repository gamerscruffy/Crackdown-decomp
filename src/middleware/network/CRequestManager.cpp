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
    int Append(const void* pData, int nLength); // retail 82A9BE60 PROVISIONAL name
    void Submit(); // retail 82A9C180 PROVISIONAL name
    unsigned short ReadU16(); // retail 82A9B828 PROVISIONAL name
    unsigned int ReadU32();   // retail 82A9B8B0 PROVISIONAL name
    void AppendString(const char* pStr, int bPrepend); // retail 82A9C850 PROVISIONAL name
    void Complete(); // retail 82A9C670 PROVISIONAL name
    char* ReadString(); // retail 82A9C538 PROVISIONAL name
    void SkipLengthPrefixed(); // retail 82A9C4D8 PROVISIONAL name
    bool ConsumeEndMarker(); // retail 82A9C488 PROVISIONAL name
    void AppendU16(unsigned short nValue, int bPrepend); // retail 82A9C340 PROVISIONAL name
    void AppendU32(unsigned int nValue, int bPrepend);   // retail 82A9C380 PROVISIONAL name
    void AppendByte(unsigned char nByte, int bPrepend); // retail 82A9C300 PROVISIONAL name
    void Notify(int nArg); // retail 82A9C218 PROVISIONAL name
    int ResetBuffer(); // retail 82A9BC78 PROVISIONAL name
    bool SkipUnknownBlock(unsigned char nId); // retail 82A9BBD0 PROVISIONAL name
    void ReadBytes(char** ppData, unsigned short* pCount); // retail 82A9BB18 PROVISIONAL name
    void ReadU32Array(unsigned int** ppArray, unsigned short* pCount); // retail 82A9BA50 PROVISIONAL name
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

// retail 82A9B828
unsigned short CRequest::ReadU16()
{
    if (m_pData == 0 || m_nBufferSize <= 0 || m_nDataSize - m_nUnknown20 < 2)
        return 0;
    unsigned short nValue = 0;
    memcpy(&nValue, m_pData + m_nUnknown20, 2);
    m_nUnknown20 += 2;
    return nValue;
}

// retail 82A9B8B0
unsigned int CRequest::ReadU32()
{
    if (m_pData == 0 || m_nBufferSize <= 0 || m_nDataSize - m_nUnknown20 < 4)
        return 0;
    unsigned int nValue = 0;
    memcpy(&nValue, m_pData + m_nUnknown20, 4);
    m_nUnknown20 += 4;
    return nValue;
}

// retail 82A9BA50
void CRequest::ReadU32Array(unsigned int** ppArray, unsigned short* pCount)
{
    if (pCount == 0)
        return;
    unsigned short nCount = ReadU16();
    *pCount = nCount;
    if (nCount == 0)
    {
        *ppArray = 0;
    }
    else if (m_pData != 0 && m_nBufferSize > 0 && (int)nCount <= m_nDataSize - m_nUnknown20)
    {
        *ppArray = (unsigned int*)g_pfnRequestAlloc((int)nCount << 2);
        if (*ppArray != 0 && *pCount != 0)
        {
            unsigned short i = 0;
            do
            {
                unsigned int nValue = ReadU32();
                (*ppArray)[i] = nValue;
                i = (unsigned short)(i + 1);
            } while (i < *pCount);
        }
    }
}

// retail 82A9BB18
void CRequest::ReadBytes(char** ppData, unsigned short* pCount)
{
    if (pCount == 0)
        return;
    unsigned short nCount = ReadU16();
    *pCount = nCount;
    if (nCount == 0)
    {
        *ppData = 0;
    }
    else if (m_pData != 0 && m_nBufferSize > 0 && (int)nCount <= m_nDataSize - m_nUnknown20)
    {
        *ppData = (char*)g_pfnRequestAlloc(nCount);
        if (*ppData != 0)
        {
            memcpy(*ppData, m_pData + m_nUnknown20, *pCount);
            m_nUnknown20 += *pCount;
        }
    }
}

// retail 82A9BBD0
bool CRequest::SkipUnknownBlock(unsigned char nId)
{
    if (nId > 199)
    {
        unsigned int nLen = ReadU32();
        m_nUnknown20 += nLen;
    }
    return nId > 199;
}

// retail 82A9BC78
int CRequest::ResetBuffer()
{
    if (m_pData == 0 || m_nBufferSize < 1)
        return SetError(-99, "ResetDataBuffer called on invalid buffer.");
    memset(m_pData, 0, m_nBufferSize);
    m_nUnknown20 = 0;
    m_nDataSize = 0;
    return 0;
}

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

// retail 82A9BE60
int CRequest::Append(const void* pData, int nLength)
{
    if (m_pData == 0 || m_nBufferSize <= 0)
    {
        SetError(-99, "Can't append to an invalid buffer.");
        return -1;
    }
    if (pData == 0 || nLength <= 0)
    {
        SetError(-99, "Data being passed to append is null or zero/negative length");
        return -1;
    }
    if (m_nBufferSize < m_nDataSize + nLength)
    {
        if (Reallocate(m_nDataSize + nLength) != 0)
            return -1;
    }
    memcpy(m_pData + m_nUnknown20, pData, nLength);
    m_nDataSize += nLength;
    m_nUnknown20 = m_nDataSize;
    return nLength;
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
    void CancelCurrent(); // retail 82A9DA40 PROVISIONAL name
    long long Disconnect(); // retail 82A9D2E8 PROVISIONAL name
    long long Connect();    // retail 82A9D1A8 PROVISIONAL name
    int UpdateBandwidthBudget(); // retail 82A9D670 PROVISIONAL name
    long long Send(const char* pData, int nTotal); // retail 82A9D790 PROVISIONAL name
    long long Receive(); // retail 82A9D898 PROVISIONAL name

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
    void ProcessRequests();                  // retail 82A9FE30 PROVISIONAL name
    int AddRequest(CRequest* pRequest);      // retail 82A9FD38 PROVISIONAL name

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

// retail 82A9C180
void CRequest::Submit()
{
    if (m_nStatus == 2)
    {
        SetStatus(*(int*)(*(char**)&m_Unknown2C[0] + 0x24));
        if (CRequestManager::ms_pInstance == NULL || CRequestManager::ms_pInstance->SubmitRequest(this) != 0)
        {
            SetStatus(0x2000);
            SetError(-1097, "Could not be submitted to RequestManager.");
        }
    }
    else
    {
        SetError(-1098, "Could not be submitted to RequestManager. Bad request status(%d).", m_nStatus);
    }
}

// retail 82A9DA40
void CRequestProcessor::CancelCurrent()
{
    if (m_pRequest != 0 && m_pRequest->m_nState != 0x65 && m_pRequest->m_nState != 0x73)
    {
        m_pRequest->Cancel();
        Abort();
    }
}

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

// retail 82A9C218
void CRequest::Notify(int nArg)
{
    SetStatus(0x2000);
    if ((m_nStatus & 0xF00000) == 0)
    {
        void* pListener = (void*)m_Unknown2C[0];
        typedef void (*PfnNotify)(void*, CRequest*, int);
        (*(PfnNotify*)(*(char**)pListener + 8))(pListener, this, nArg);
    }
}

extern unsigned sub_82AC3D40(const char*);
extern void sub_82A9BF20(CRequest* pThis, const void* pData, int nLength);  // retail Prepend, todo

// retail 82A9C300
void CRequest::AppendByte(unsigned char nByte, int bPrepend)
{
    unsigned char nLocal = nByte;
    if (bPrepend == 0)
        Append(&nLocal, 1);
    else
        sub_82A9BF20(this, &nLocal, 1);
}

// retail 82A9C340
void CRequest::AppendU16(unsigned short nValue, int bPrepend)
{
    unsigned short nLocal = nValue;
    if (bPrepend == 0)
        Append(&nLocal, 2);
    else
        sub_82A9BF20(this, &nLocal, 2);
}

// retail 82A9C380
void CRequest::AppendU32(unsigned int nValue, int bPrepend)
{
    unsigned int nLocal = nValue;
    if (bPrepend == 0)
        Append(&nLocal, 4);
    else
        sub_82A9BF20(this, &nLocal, 4);
}

extern char sub_82A9B7E0(CRequest* pThis, int nPos);   // retail peek byte, todo
extern void sub_82A9C000(CRequest* pThis, int nPos, int nLength);  // retail remove data, todo

// retail 82A9C488
bool CRequest::ConsumeEndMarker()
{
    char cVal = sub_82A9B7E0(this, m_nUnknown20);
    sub_82A9C000(this, m_nUnknown20, 1);  // r4 not set in retail (stale)
    return cVal == 3;
}

// retail 82A9C538
char* CRequest::ReadString()
{
    int nLen = ReadU16();
    if (m_pData == 0 || m_nBufferSize < 1 || m_nDataSize - m_nUnknown20 < nLen)
        return 0;
    char* pStr = (char*)g_pfnRequestAlloc(nLen + 1);
    if (pStr == 0)
        return 0;
    memcpy(pStr, m_pData + m_nUnknown20, nLen);
    memcpy(pStr + nLen, "", 1);
    m_nUnknown20 += nLen;
    return pStr;
}

// retail 82A9C670
void CRequest::Complete()
{
    SetStatus(0x1000);
    typedef int (*PfnVirt)(CRequest*);
    int nResult = (*(PfnVirt*)(*(char**)this + 4))(this);
    if (nResult == 0)
    {
        Notify(5);
    }
    else if ((m_nStatus & 0xF00000) == 0)
    {
        void* pListener = (void*)m_Unknown2C[0];
        typedef void (*PfnNotify)(void*, CRequest*);
        (*(PfnNotify*)(*(char**)pListener + 4))(pListener, this);
    }
}

// retail 82A9C850
void CRequest::AppendString(const char* pStr, int bPrepend)
{
    unsigned short nLen = 0;
    if (pStr != 0)
        nLen = (unsigned short)sub_82AC3D40(pStr);
    if (bPrepend == 0)
    {
        Append(&nLen, 2);
        Append(pStr, nLen);
    }
    else
    {
        sub_82A9BF20(this, pStr, nLen);
        sub_82A9BF20(this, &nLen, 2);
    }
}

// retail 82A9C4D8
void CRequest::SkipLengthPrefixed()
{
    int nPos = m_nUnknown20;
    unsigned short nCount;
    ReadBytes((char**)((char*)this + 0x30), &nCount);
    sub_82A9C000(this, nPos, 2);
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

// retail 82A9FD38
int CRequestManager::AddRequest(CRequest* pRequest)
{
    CRequestNode* pNode = new CRequestNode(pRequest);
    if (m_Requests.Add(pNode))
        return 0;
    return -1000;
}

extern void sub_82A9C2F8(CRequest* pRequest);  // retail 82A9C2F8, todo

// retail 82A9FE30
void CRequestManager::ProcessRequests()
{
    if (!ms_pInstance->m_Lock.TryEnter(m_szCategory))
        return;
    if (m_Requests.m_nCount != 0)
    {
        m_Requests.First();
        CRequest* pRequest;
        while ((pRequest = m_Requests.Current()) != 0)
        {
            if (pRequest->IsValid())
                sub_82A9C2F8(pRequest);
            m_Requests.Next();
        }
    }
    ms_pInstance->m_Lock.Leave(m_szCategory);
}

extern char* AI_CNetworkManager_FormatAddress_82AA08A8(void* pThis, unsigned* pAddress, char* pBuffer, int nSize);
extern int AI_CMassiveSocket_Close_82AA38B0(char* pThis);
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern long long sub_82A9B068(void* pThis, int nCode, const char* pMsg, ...);
extern const char Glob_8207CAA8[];
extern const char Glob_82060538[]; // "Disconnecting from %s..."
extern const char Glob_82060518[]; // "Failed to disconnected from %s"

// retail 82A9D2E8 - PROVISIONAL name: close the processor's socket (+0x60 sub-object, connected flag +0x5C, address +0x50)
long long CRequestProcessor::Disconnect()
{
    char* pThis = (char*)this;
    if (*(int*)(pThis + 0x5C) == 0)
        return 0;
    unsigned nAddress = *(unsigned*)(pThis + 0x50);
    char szAddress[0x10];
    AI_CNetworkManager_FormatAddress_82AA08A8((void*)2, &nAddress, szAddress, 0x10);
    sub_8294EF18(5, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_82060538, szAddress);
    if (AI_CMassiveSocket_Close_82AA38B0(pThis + 0x60) == 0)
    {
        sub_8294EF18(2, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_82060518, szAddress);
        *(int*)(pThis + 0x5C) = 0;
        *(int*)(pThis + 0x50) = 0;
        return sub_82A9B068(this, -800, Glob_8207CAA8);
    }
    *(int*)(pThis + 0x5C) = 0;
    *(int*)(pThis + 0x50) = 0;
    return 0;
}

class NetworkManager
{
public:
    static DWORD GetServerAddressU32(unsigned int nServer); // retail 82A9D050
    static int GetServerPortU16(unsigned int nServer);      // retail 82A9D138
};
extern unsigned sub_82A9B700(CRequest* pRequest);           // PROVISIONAL: the request's server index
extern int AI_CMassiveSocket_Connect_82AA3770(char* pThis, unsigned nAddr, unsigned short nPort, int nSendBuf, int nRecvBuf);
extern int g_f82BA37A0; // PROVISIONAL: socket receive buffer size
extern int g_f82BA37A4; // PROVISIONAL: socket send buffer size
extern const char Glob_820604E8[]; // "Server address is 0.0.0.0 for current request."
extern const char Glob_82060488[]; // "DNS must have failed for current request or we have not Located Services yet.  Cancelling it."
extern const char Glob_82060464[]; // "Connecting to %s on Port %d..."

// retail 82A9D1A8 - PROVISIONAL name: connect to the current request's server (-1 address = not ready yet)
long long CRequestProcessor::Connect()
{
    char* pThis = (char*)this;
    DWORD nAddress = NetworkManager::GetServerAddressU32(sub_82A9B700(m_pRequest));
    int nPort = NetworkManager::GetServerPortU16(sub_82A9B700(m_pRequest));
    int nError;
    if (nAddress == 0)
    {
        int nTag = *(int*)((char*)CRequestManager::ms_pProcessor + 0xC);
        sub_8294EF18(1, nTag, Glob_820604E8);
        sub_8294EF18(1, nTag, Glob_82060488);
        m_pRequest->Notify(2);
        nError = -799;
        m_pRequest = 0;
    }
    else
    {
        if (nAddress == (DWORD)-1)
            return 0;
        unsigned nAddr = nAddress;
        char szAddress[0x10];
        AI_CNetworkManager_FormatAddress_82AA08A8((void*)2, &nAddr, szAddress, 0x10);
        sub_8294EF18(5, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_82060464, szAddress, nPort & 0xFFFF);
        if (AI_CMassiveSocket_Connect_82AA3770(pThis + 0x60, NetworkManager::GetServerAddressU32(sub_82A9B700(m_pRequest)), (unsigned short)nPort, g_f82BA37A4, g_f82BA37A0) != 0)
        {
            *(int*)(pThis + 0x5C) = 1;
            return 0;
        }
        *(int*)(pThis + 0x5C) = 0;
        nError = -800;
    }
    return sub_82A9B068(this, nError, Glob_8207CAA8);
}

extern const char Glob_820606E0[]; // "BW Send Limit: %d bytes"
extern const char Glob_820606C4[]; // "BW Receive Limit: %d bytes"

// retail 82A9D670 - PROVISIONAL name: compute the per-tick byte budget (+0x18) from the send/recv KB/s limit (+0x14/+0x16) and the elapsed time
int CRequestProcessor::UpdateBandwidthBudget()
{
    char* pThis = (char*)this;
    unsigned __int64 nElapsed = *(unsigned __int64*)(pThis + 0x20) - *(unsigned __int64*)(pThis + 0x28);
    float fElapsed = (float)(double)nElapsed;
    int nState = *(int*)(pThis + 0x5C);
    if (nState == 3)
    {
        unsigned short nKb = *(unsigned short*)(pThis + 0x14);
        if (nKb != 0)
        {
            int nBytes = (int)((float)(int)(nKb << 10) * (fElapsed * 0.001f));
            *(int*)(pThis + 0x18) = nBytes;
            sub_8294EF18(7, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_820606E0, nBytes);
            return 0;
        }
        *(int*)(pThis + 0x18) = g_f82BA37A4;
    }
    else
    {
        if (nState != 4)
            return -793;
        unsigned short nKb = *(unsigned short*)(pThis + 0x16);
        if (nKb != 0)
        {
            int nBytes = (int)((float)(int)(nKb << 10) * (fElapsed * 0.001f));
            *(int*)(pThis + 0x18) = nBytes;
            sub_8294EF18(7, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_820606C4, nBytes);
            return 0;
        }
        *(int*)(pThis + 0x18) = g_f82BA37A0;
    }
    return 0;
}

extern int sub_82AA3658(char* pSocket, const void* pData, int nLen); // PROVISIONAL: send() on the socket sub-object
extern int AI_CMassiveSocket_IsFatalError_82AA36B8(char* pThis);
extern const char Glob_82060708[]; // "Fatal network error while sending.  Will try to send again."
extern const char Glob_820606F8[]; // "Sent %d bytes"

// retail 82A9D790 - PROVISIONAL name: send as much of the request data as the bandwidth budget (+0x18) allows
long long CRequestProcessor::Send(const char* pData, int nTotal)
{
    char* pThis = (char*)this;
    int nRemaining = nTotal - *(int*)(pThis + 0x58);
    m_pRequest->SetStatus(0x200);
    if (nRemaining == 0)
    {
        *(int*)(pThis + 0x5C) = 4;
    }
    else
    {
        int nBudget = *(int*)(pThis + 0x18);
        if (nBudget != 0)
        {
            int nChunk = nBudget;
            if (nRemaining <= nBudget)
                nChunk = nRemaining;
            int nSent = sub_82AA3658(pThis + 0x60, pData + *(int*)(pThis + 0x58), nChunk);
            if (nSent == -1 && AI_CMassiveSocket_IsFatalError_82AA36B8(pThis + 0x60) != 0)
            {
                sub_8294EF18(1, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_82060708);
                *(int*)(pThis + 0x58) = 0;
                Disconnect();
                return sub_82A9B068(this, -797, Glob_8207CAA8);
            }
            *(int*)(pThis + 0x58) = nSent + *(int*)(pThis + 0x58);
            sub_8294EF18(5, *(int*)((char*)CRequestManager::ms_pProcessor + 0xC), Glob_820606F8, nSent);
        }
    }
    return 0;
}

extern int AI_CMassiveSocket_Recv_82AA3688(char* pThis, void* pBuf, int nLen);
extern const char Glob_82060758[]; // "Error while receiving.  Can not retry request since we don't have original request data."
extern const char Glob_820607B8[]; // "Error while receiving.  Still have original request data, will try resending the request.."
extern const char Glob_82060744[]; // "Received %d bytes"

// retail 82A9D898 - PROVISIONAL name: receive up to the bandwidth budget into the +0x1C buffer and hand it to the +0x4C handler
long long CRequestProcessor::Receive()
{
    char* pThis = (char*)this;
    int nLog = *(int*)((char*)CRequestManager::ms_pProcessor + 0xC);
    memset(*(void**)(pThis + 0x1C), 0, g_f82BA37A0);
    int nBudget = *(int*)(pThis + 0x18);
    if (nBudget == 0)
        return 0;
    if (g_f82BA37A0 < nBudget)
        nBudget = g_f82BA37A0;
    int nRecv = AI_CMassiveSocket_Recv_82AA3688(pThis + 0x60, *(void**)(pThis + 0x1C), nBudget);
    if (nRecv == -1)
    {
        if (AI_CMassiveSocket_IsFatalError_82AA36B8(pThis + 0x60) == 0)
            return 0;
        if (m_pRequest->m_nStatus != 0x200)
        {
            sub_8294EF18(1, nLog, Glob_82060758);
            m_pRequest->Notify(2);
            m_pRequest = 0;
            Disconnect();
            return sub_82A9B068(this, -796, Glob_8207CAA8);
        }
    }
    else
    {
        sub_8294EF18(5, nLog, Glob_82060744, nRecv);
        if (m_pRequest->m_nStatus != 0x300 && nRecv != 0)
        {
            m_pRequest->SetStatus(0x300);
            *(int*)(pThis + 0x58) = 0;
            m_pRequest->ResetBuffer();
        }
        if (m_pRequest->m_nStatus == 0x300)
        {
            int* pHandler = *(int**)(pThis + 0x4C);
            if ((*(int (**)(int*, void*, int))(*(int*)pHandler + 8))(pHandler, *(void**)(pThis + 0x1C), nRecv) != 0)
            {
                m_pRequest = 0;
                *(int*)(pThis + 0x58) = 0;
                *(int*)(pThis + 0x5C) = 2;
            }
            if (nRecv == 0)
                Disconnect();
            return 0;
        }
    }
    sub_8294EF18(2, nLog, Glob_820607B8);
    *(int*)(pThis + 0x58) = 0;
    Disconnect();
    return sub_82A9B068(this, -796, Glob_8207CAA8);
}

extern void* sub_82A9EF90(unsigned nSize); // SDK operator new
extern void* sub_82AA3A80(void* pThis); // CTransactionHTTP::CTransactionHTTP
extern void sub_82A9CF50(void* pMgr, int nArg);
extern void* AI_CNetworkManager_Construct_82A9CD88(int* pThis);
extern void* (*g_f82BA37F4)(int);
extern const char Glob_820603C8[];  // "CNetworkManager"
extern const char Glob_82060690[];  // "Could not create a new instance of CNetworkManager"
extern const char Glob_8206066C[];  // "Could not create transaction object"
extern const char Glob_82060644[];  // "Successfully created transaction object"
extern const char Glob_82060620[];  // "Could not allocate receive buffer"
extern const char Glob_820605FC[];  // "NetworkManager intialization failed"
extern const char Glob_820605CC[];  // "Successfully allocated receive buffer(%d bytes)"
extern const char Glob_820605A4[];  // "NetworkManager successfully intialized"
extern const char Glob_8206057C[];  // "NetworkManager was already initialized"

// retail 82A9D490 - PROVISIONAL name: create the singleton network manager, its HTTP transaction and receive buffer
CRequestProcessor* CRequestManager_Initialize_82A9D490(char* pConfig, int nArg)
{
    CRequestProcessor* pMgr = CRequestManager::ms_pProcessor;
    if (pMgr != 0)
    {
        sub_8294EF18(2, *(int*)((char*)pMgr + 0xC), Glob_8206057C);
        return pMgr;
    }
    void* pMem = sub_82A9EF90(0x80);
    CRequestManager::ms_pProcessor = pMem ? (CRequestProcessor*)AI_CNetworkManager_Construct_82A9CD88((int*)pMem) : 0;
    pMgr = CRequestManager::ms_pProcessor;
    if (pMgr == 0)
    {
        sub_8294EF18(1, (int)Glob_820603C8, Glob_82060690);
        return 0;
    }
    void* pTx = sub_82A9EF90(0x44);
    *(void**)((char*)pMgr + 0x4C) = pTx ? sub_82AA3A80(pTx) : 0;
    const char* pMsg;
    if (*(int*)((char*)pMgr + 0x4C) == 0)
    {
        pMsg = Glob_8206066C;
    }
    else
    {
        sub_8294EF18(5, *(int*)((char*)pMgr + 0xC), Glob_82060644);
        unsigned short nFlags = *(unsigned short*)(pConfig + 0x14);
        int nSize;
        if ((nFlags & 0x20) != 0)
            nSize = 0x4000;
        else if ((nFlags & 0x40) != 0)
            nSize = 0x1000;
        else
            nSize = 0x2000;
        g_f82BA37A4 = nSize;
        g_f82BA37A0 = nSize;
        pMgr = CRequestManager::ms_pProcessor;
        *(void**)((char*)pMgr + 0x1C) = g_f82BA37F4(nSize);
        if (*(int*)((char*)pMgr + 0x1C) != 0)
        {
            sub_8294EF18(5, *(int*)((char*)pMgr + 0xC), Glob_820605CC, g_f82BA37A0);
            if (nArg != 0)
                sub_82A9CF50(pMgr, nArg);
            sub_8294EF18(5, *(int*)((char*)pMgr + 0xC), Glob_820605A4);
            return pMgr;
        }
        sub_8294EF18(1, *(int*)((char*)pMgr + 0xC), Glob_82060620);
        g_f82BA37A0 = 0;
        pMsg = Glob_820605FC;
    }
    sub_8294EF18(1, *(int*)((char*)pMgr + 0xC), pMsg);
    (*(void (**)(void*, int))(**(int**)pMgr))(pMgr, 1);
    CRequestManager::ms_pProcessor = 0;
    return 0;
}
