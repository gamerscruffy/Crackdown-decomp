// networkcore\cSyncManager.cpp (path from the assert strings). Only ReceiveControlData is written; the callee and
// global names are PROVISIONAL.
#include "cNetCommManager.h"
#include "fundamental/Memory.h"
#include "gameobjectmanager/cGameBase.h"

// PROVISIONAL names: only the members DebugLogCategory touches.
class cDebugLog
{
public:
    unsigned char m_Unknown00[0x2F9];
    unsigned char m_bPending;   // +0x2F9
    unsigned char m_nCategory;  // +0x2FA
    unsigned char m_Unknown2FB[0x304 - 0x2FB];
    int m_nState;               // +0x304
};
extern unsigned char* g_pUnknown82DE3EA0;     // retail 82DE3EA0
extern void* XUIFE_SingletonInstance_823C6640(); // retail 823C6640
extern void sub_8266DDC0(void* pFrontEnd, int nCategory); // retail 8266DDC0
extern cDebugLog* g_pDebugLog; // retail 82DE27E4
void DebugLogCategory(cDebugLog* pLog, int nCategory);       // retail 823C49A0 PROVISIONAL name
extern char* g_pUnknown82DE25C0;                              // retail 82DE25C0 (unmodeled global object)
extern DWORD g_bNetworkMaster;                                // retail 82DE3EA8

// retail 823C49A0
void DebugLogCategory(cDebugLog* pLog, int nCategory)
{
    pLog->m_nCategory = static_cast<unsigned char>(nCategory);
    if (g_pUnknown82DE3EA0)
        g_pUnknown82DE3EA0[0xD] = 1;
    int nState = pLog->m_nState;
    if (nState == 2 || nState == 4 || nState == 0xD || nState == 0xE || nState == 0xF)
        pLog->m_bPending = 1;
    sub_8266DDC0(XUIFE_SingletonInstance_823C6640(), nCategory);
}

class cSyncManager
{
public:
    void* AllocRecord(unsigned char bSecondPool); // retail 82469B18 (PROVISIONAL name)
    BOOL CheckTickSync(); // retail 8246A478 (PROVISIONAL name)
    BOOL ReceiveControlData(const BYTE* pData); // retail 8246BCC0

    // Per message type, each given the master flag; names are the type numbers.
    static void WriteRecord(void* pThis, BYTE** ppCursor, void* pRecord, int* pSize); // retail 8246B050 (PROVISIONAL name)
    static void ParseRecord(void* pThis, const BYTE** ppCursor, void* pRecord); // retail 8246B318 (PROVISIONAL name)
    static void ReceiveType25(DWORD bMaster, const BYTE* pData); // retail 8246B5C0
    static void ReceiveType26(DWORD bMaster, const BYTE* pData); // retail 8246B738
    static BOOL ReceiveType27(DWORD bMaster, const BYTE* pData); // retail 8246B890
    static void ReceiveType28(DWORD bMaster, const BYTE* pData); // retail 8246BB50
};

// retail 8246E648 (PROVISIONAL name; callers all here): takes the next node from a ring free list
// (capacity +4, used +8, index +0xC, slot array +0x14) and clears its +0x1C.
void* cSyncManager_TakeFreeNode_8246E648(void* pPool)
{
    unsigned int* p = static_cast<unsigned int*>(pPool);
    if (p[2] < p[1])
    {
        char* pNode = reinterpret_cast<char**>(p[5])[p[3]];
        if (pNode)
            *reinterpret_cast<int*>(pNode + 0x1C) = 0;
        reinterpret_cast<char**>(p[5])[p[3]] = 0;
        if (++p[3] >= p[1])
            p[3] = 0;
        ++p[2];
        return pNode;
    }
    return 0;
}
// retail 8246DDC8 (PROVISIONAL name): inserts pNode (next at +0, prev at +4) at the head of the list: head pointer at pPool+0xC, tail at +8 (set only when the list was empty), count at +0x10.
void sub_8246DDC8(void* pPool, void* pNode)
{
    int* pList = (int*)pPool;
    int* pN = (int*)pNode;
    if (pList[3] == 0)
    {
        pList[3] = (int)pN;
        pN[0] = 0;
        *(int*)(pList[3] + 4) = 0;
        pList[2] = pList[3];
        pList[4] = pList[4] + 1;
        return;
    }
    int* pHead = (int*)pList[3];
    pN[0] = (int)pHead;
    pN[1] = 0;
    pHead[1] = (int)pN;
    pList[3] = (int)pN;
    pList[4] = pList[4] + 1;
}

// retail 82469B18 - PROVISIONAL name: takes a node from the pool at +0x2C (or +0x40 when bSecondPool), links it into the pool and returns its 0x228-byte zeroed record (node + 8); the node's +0x1C gets a 32000-byte buffer when the manager flag +0x1D is set.
void* cSyncManager::AllocRecord(unsigned char bSecondPool)
{
    char* pThis = reinterpret_cast<char*>(this);
    char* pPool = pThis + 0x2C;
    if (bSecondPool != 0)
        pPool = pThis + 0x40;
    char* pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(*reinterpret_cast<void**>(pPool + 4)));
    if (pNode == 0)
    {
        DebugLogCategory(g_pDebugLog, 7);
        return 0;
    }
    sub_8246DDC8(pPool, pNode);
    char* pRecord = pNode + 8;
    if (pRecord == 0)
    {
        DebugLogCategory(g_pDebugLog, 7);
        return pRecord;
    }
    memset(pRecord, 0, 0x228);
    if (pThis[0x1D] != 0)
        *reinterpret_cast<void**>(pNode + 0x1C) = Fun_Runtime::FunMalloc(32000, 0, (eMemType)0x3D, false,
                                                                         Fun_Runtime::eMemCtorType_None, __FILE__, 0x232);
    return pRecord;
}

extern int cNetCommManager_GetTime_824671A0(void* pComm);                     // cNetCommManager.cpp
// retail 82469D18 - PROVISIONAL name: returns 1 when a node whose id (+8) equals nId is on the manager's list (head +0x34, or +0x48 when the flag is clear)
unsigned char sub_82469D18(void* pThis, unsigned int nId)
{
    char bFlag = (*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50];
    int* pCur = bFlag != 0 ? *reinterpret_cast<int**>((char*)pThis + 0x34) : *reinterpret_cast<int**>((char*)pThis + 0x48);
    while (pCur != 0)
    {
        if ((unsigned)pCur[2] == nId)
            return 1;
        pCur = reinterpret_cast<int*>(pCur[1]);
    }
    return 0;
}
// retail 8246DD68 (PROVISIONAL name): appends pNode (next at +0, prev at +4) to the doubly linked list: tail pointer at pPool+8, first node at +0xC (set only when the list was empty), count at +0x10.
void sub_8246DD68(void* pPool, void* pNode)
{
    int* pList = (int*)pPool;
    int* pN = (int*)pNode;
    if (pList[2] == 0)
    {
        pList[2] = (int)pN;
        pN[0] = 0;
        *(int*)(pList[2] + 4) = 0;
        pList[3] = pList[2];
        pList[4] = pList[4] + 1;
        return;
    }
    pN[0] = 0;
    pN[1] = pList[2];
    *(int*)pList[2] = (int)pN;
    pList[2] = (int)pN;
    pList[4] = pList[4] + 1;
}
// retail 82469BF8 - PROVISIONAL name: links pNode into the manager's list (head +0x34, or +0x48 when the flag is clear) ordered by the record id at node +8. An empty list, or a node that sorts before the head, goes through the pool call (8246DD68); a node sorting after the last one goes through 8246DDC8.
int sub_82469BF8(char* pThis, char* pNode)
{
    char bFlag = (*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50];
    int* pCur = bFlag != 0 ? *reinterpret_cast<int**>(pThis + 0x34) : *reinterpret_cast<int**>(pThis + 0x48);
    int* pPrev = 0;
    int* pNew = reinterpret_cast<int*>(pNode);
    while (pCur != 0)
    {
        if ((unsigned)pNew[2] < (unsigned)pCur[2])
        {
            if (pPrev == 0)
                break;
            pPrev[1] = (int)pNew;
            pNew[1] = (int)pCur;
            pNew[0] = (int)pPrev;
            pCur[0] = (int)pNew;
            ++*reinterpret_cast<int*>(pThis + 0x3C);
            return 1;
        }
        if (pCur[1] == 0)
        {
            sub_8246DDC8(bFlag != 0 ? pThis + 0x2C : pThis + 0x40, pNode);
            return 1;
        }
        pPrev = pCur;
        pCur = reinterpret_cast<int*>(pCur[1]);
    }
    sub_8246DD68(bFlag != 0 ? pThis + 0x2C : pThis + 0x40, pNode);
    return 1;
}
// retail 8246E6D0 - PROVISIONAL name: free the node's +0x1C buffer and put the node back on the pool's ring
void sub_8246E6D0(void* pPool, void* pNode)
{
    int* pRing = (int*)pPool;
    void*& pBuffer = *(void**)((char*)pNode + 0x1C);
    if (pBuffer != 0)
    {
        Fun_Runtime::cMemoryBlock block(pBuffer, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        pBuffer = 0;
    }
    ((void**)pRing[0x14 / 4])[pRing[0x10 / 4]] = pNode;
    int nNext = pRing[0x10 / 4] + 1;
    pRing[0x10 / 4] = nNext;
    --pRing[8 / 4];
    if ((unsigned)nNext >= (unsigned)pRing[4 / 4])
        pRing[0x10 / 4] = 0;
}

// retail 8246B050 - PROVISIONAL name: inverse of ParseRecord; packs the record into *ppCursor (stamping the record's +0x8C with the comm time) and adds the byte count to *pSize.
void cSyncManager::WriteRecord(void* pThisV, BYTE** ppCursor, void* pRecordV, int* pSize)
{
    char* pRec = static_cast<char*>(pRecordV);
    BYTE* p = *ppCursor;
    memcpy(p, pRec + 8, 8);
    p[8] = pRec[0x30];
    *ppCursor = p + 8;
    *pSize += 0xB;
    p[9] = pRec[0x82];
    p[10] = pRec[0x83];
    int nTime = cNetCommManager_GetTime_824671A0(g_pUnknown82DE3EA0);
    *reinterpret_cast<int*>(pRec + 0x8C) = nTime;
    *reinterpret_cast<int*>(p + 11) = nTime;
    BYTE* q = p + 11;
    q[4] = pRec[0x94];
    *pSize += 6;
    *ppCursor = q + 5;
    q[5] = pRec[0x10];
    *ppCursor = q + 6;
    if (pRec[0x10] == 0)
        return;
    q[6] = pRec[0x85];
    q[7] = pRec[0x22];
    q[8] = pRec[0x24];
    q[9] = pRec[0x25];
    q[10] = pRec[0x84];
    q[11] = pRec[0x26];
    q[12] = pRec[0x27];
    q[13] = pRec[0x28];
    q[14] = pRec[0x29];
    q[15] = pRec[0x2A];
    q[16] = pRec[0x2B];
    q[17] = pRec[0x2C];
    q[18] = pRec[0x2D];
    q[19] = pRec[0x2E];
    q[20] = pRec[0x2F];
    q[21] = pRec[0x86];
    q[22] = pRec[0x87];
    q[23] = pRec[0x88];
    *pSize += 0x13;
    BYTE* r = q + 25;
    *ppCursor = r;
    q[24] = pRec[0x18];
    if (pRec[0x18] != 0)
    {
        memcpy(r, pRec + 0x19, 5);
        q[30] = pRec[0x1E];
        q[31] = pRec[0x1F];
        *pSize += 7;
        r = q + 32;
        *ppCursor = r;
    }
    BYTE* pAfter = *ppCursor;
    r[0] = pRec[0x89];
    *ppCursor = pAfter + 1;
    *pSize += 1;
    if (pRec[0x89] != 0)
    {
        pAfter[1] = pRec[0x90];
        pAfter[2] = pRec[0x91];
        pAfter[3] = pRec[0x92];
        pAfter[4] = pRec[0x93];
        memcpy(pAfter + 5, pRec + 0x96, 400);
        *ppCursor = pAfter + 0x195;
        *pSize += 0x194;
    }
}

// retail 8246B318 - PROVISIONAL name: unpacks one wire record from *ppCursor into the 0x228-byte record, advancing the cursor. Sets the manager's +4 to the comm time minus the record's +0x8C stamp. The optional block (flag at +0x10) carries the header fields and, when its +0x18 byte is set, an extra 5+2 bytes; a trailing byte at +0x89 selects four more bytes and a 400-byte payload at +0x96.
void cSyncManager::ParseRecord(void* pThisV, const BYTE** ppCursor, void* pRecordV)
{
    char* pThis = static_cast<char*>(pThisV);
    char* pRec = static_cast<char*>(pRecordV);
    const BYTE* p = *ppCursor;
    memcpy(pRec + 8, p, 8);
    pRec[0x30] = p[8];
    pRec[0x82] = p[9];
    pRec[0x83] = p[10];
    pRec[0x8C] = p[11];
    pRec[0x8D] = p[12];
    pRec[0x8E] = p[13];
    pRec[0x8F] = p[14];
    *ppCursor = p + 15;
    *reinterpret_cast<int*>(pThis + 4) = cNetCommManager_GetTime_824671A0(g_pUnknown82DE3EA0) - *reinterpret_cast<int*>(pRec + 0x8C);
    const BYTE* q = *ppCursor;
    pRec[0x94] = q[0];
    pRec[0x10] = q[1];
    *ppCursor = q + 2;
    if (q[1] == 0)
        return;
    pRec[0x85] = q[2];
    pRec[0x22] = q[3];
    pRec[0x24] = q[4];
    pRec[0x25] = q[5];
    pRec[0x84] = q[6];
    pRec[0x26] = q[7];
    pRec[0x27] = q[8];
    pRec[0x28] = q[9];
    pRec[0x29] = q[10];
    pRec[0x2A] = q[11];
    pRec[0x2B] = q[12];
    pRec[0x2C] = q[13];
    pRec[0x2D] = q[14];
    pRec[0x2E] = q[15];
    pRec[0x2F] = q[16];
    pRec[0x86] = q[17];
    pRec[0x87] = q[18];
    pRec[0x88] = q[19];
    pRec[0x18] = q[20];
    const BYTE* r = q + 0x15;
    *ppCursor = r;
    if (q[20] != 0)
    {
        memcpy(pRec + 0x19, r, 5);
        pRec[0x1E] = q[0x1A];
        pRec[0x1F] = q[0x1B];
        r = q + 0x1C;
        *ppCursor = r;
    }
    pRec[0x89] = r[0];
    *ppCursor = r + 1;
    if (r[0] != 0)
    {
        pRec[0x90] = r[1];
        pRec[0x91] = r[2];
        pRec[0x92] = r[3];
        pRec[0x93] = r[4];
        memcpy(pRec + 0x96, r + 5, 400);
        *ppCursor = r + 0x195;
    }
}

// retail 8246B5C0 - PROVISIONAL name: receive handler for type 25. NOTE: the first argument is really the sync object (retail 82DE3EA8 holds a pointer), the parameter keeps the declared DWORD type. Takes a node from the pool at +0x30 (+0x44 when the session peer flag is clear), fills its record from the payload (id, optional name bytes, 32000-byte data buffer) and links it.
void cSyncManager::ReceiveType25(DWORD bMaster, const BYTE* pData)
{
    char* pThis = reinterpret_cast<char*>(bMaster);
    unsigned int nId = *reinterpret_cast<const unsigned int*>(pData + 2);
    unsigned int nValue = *reinterpret_cast<const unsigned int*>(pData + 6);
    const BYTE* pCursor = pData + 10;
    if (nValue > *reinterpret_cast<unsigned int*>(pThis + 0x20))
        *reinterpret_cast<unsigned int*>(pThis + 0x20) = nValue;
    char* pNode;
    int nLine;
    char* pPool;
    if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
    {
        pPool = pThis + 0x30;
        nLine = 0x80E;
    }
    else
    {
        pPool = pThis + 0x44;
        nLine = 0x815;
    }
    pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(*reinterpret_cast<void**>(pPool)));
    char* pRecord = pNode + 8;
    *reinterpret_cast<void**>(pRecord + 0x14) = Fun_Runtime::FunMalloc(32000, 0, (eMemType)0x3D, false,
                                                                      Fun_Runtime::eMemCtorType_None, __FILE__, nLine);
    *reinterpret_cast<unsigned int*>(pRecord) = nId;
    cSyncManager::ParseRecord(pThis, &pCursor, pRecord);
    unsigned char nNameLen = *pCursor;
    pCursor++;
    pRecord[0x81] = nNameLen;
    if (nNameLen != 0)
    {
        memcpy(pRecord + 0x31, pCursor, nNameLen);
        pCursor += static_cast<unsigned char>(pRecord[0x81]);
    }
    pRecord[0x20] = pCursor[0];
    pRecord[0x21] = pCursor[1];
    memcpy(*reinterpret_cast<void**>(pRecord + 0x14), pCursor + 2, *reinterpret_cast<unsigned short*>(pRecord + 0x20) << 3);
    if (sub_82469D18(pThis, nId) == 0)
    {
        sub_82469BF8(pThis, pNode);
        return;
    }
    if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x30), pNode);
    else
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x44), pNode);
}

// retail 8246B738 - PROVISIONAL name: receive handler for type 26 (like type 25 but only a name field follows the id; the 32000-byte buffer is allocated only when the manager flag +0x1D is set). First argument is the sync object, see ReceiveType25.
void cSyncManager::ReceiveType26(DWORD bMaster, const BYTE* pData)
{
    char* pThis = reinterpret_cast<char*>(bMaster);
    unsigned int nId = *reinterpret_cast<const unsigned int*>(pData + 2);
    unsigned int nValue = *reinterpret_cast<const unsigned int*>(pData + 6);
    const BYTE* pCursor = pData + 10;
    if (nValue > *reinterpret_cast<unsigned int*>(pThis + 0x20))
        *reinterpret_cast<unsigned int*>(pThis + 0x20) = nValue;
    char* pNode;
    int nLine;
    if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
    {
        pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(*reinterpret_cast<void**>(pThis + 0x30)));
        nLine = 0x870;
    }
    else
    {
        pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(*reinterpret_cast<void**>(pThis + 0x44)));
        nLine = 0x87B;
    }
    char* pRecord = pNode + 8;
    if (pThis[0x1D] != 0)
        *reinterpret_cast<void**>(pRecord + 0x14) = Fun_Runtime::FunMalloc(32000, 0, (eMemType)0x3D, false,
                                                                          Fun_Runtime::eMemCtorType_None, __FILE__, nLine);
    *reinterpret_cast<unsigned int*>(pRecord) = nId;
    cSyncManager::ParseRecord(pThis, &pCursor, pRecord);
    unsigned char nNameLen = *pCursor;
    pRecord[0x81] = nNameLen;
    memcpy(pRecord + 0x31, pCursor + 1, nNameLen);
    if (sub_82469D18(pThis, nId) == 0)
    {
        sub_82469BF8(pThis, pNode);
        return;
    }
    if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x30), pNode);
    else
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x44), pNode);
}

// retail 8246C3C0 (PROVISIONAL): per-tick adjust of the byte counter at +0x8A (raised when the +0x8C timer exceeds 10 and
// a pending flag +0x8F is set, lowered when the +0x8D timer exceeds 0x5F under the same flag)
void sub_8246C3C0(void* pThis)
{
    unsigned char* p = reinterpret_cast<unsigned char*>(pThis);
    if (p[0x8C] > 10)
    {
        bool bDone = false;
        if (g_pUnknown82DE3EA0[8] != 0 && p[0x8F] != 0 && p[0x8A] < 5)
        {
            p[0x8A] = p[0x8A] + 1;
            p[0x8F] = 0;
            bDone = true;
        }
        if (bDone)
            p[0x8C] = 0;
        return;
    }
    if (p[0x8D] <= 0x5F)
        return;
    if (*reinterpret_cast<unsigned*>(p + 4) >= 0x14)
    {
        if (p[8] <= 2)
            return;
    }
    else
    {
        if (p[8] <= 1)
            return;
    }
    if (g_pUnknown82DE3EA0[8] == 0)
        return;
    if (p[0x8F] == 0)
        return;
    if (p[0x8A] <= 1)
        return;
    p[0x8A] = p[0x8A] + 0xFF;
    p[0x8F] = 0;
}

// retail 8246B890 - PROVISIONAL name: receive handler for type 27 (two consecutive records: id at +2, a value, then record + name for the id and for id+1). Also keeps a 100-entry ring of id deltas against the current value at 82DE25C0+0x10 (counters at +0x8B/+0x8E), flushed to +0x2C9 when full. First argument is the sync object, see ReceiveType25.
BOOL cSyncManager::ReceiveType27(DWORD bMaster, const BYTE* pData)
{
    char* pThis = reinterpret_cast<char*>(bMaster);
    unsigned int nId = *reinterpret_cast<const unsigned int*>(pData + 2);
    const BYTE* pCursor;
    unsigned int nCur = *reinterpret_cast<unsigned int*>(g_pUnknown82DE25C0 + 0x10);
    int nDelta = *reinterpret_cast<int*>(pThis + 0x25C);
    if (nId < nCur)
    {
        if (nDelta == 0)
        {
            nDelta = nId - nCur;
            if (nDelta < -1)
                pThis[0x8E]++;
        }
        else if (nDelta > 0)
            pThis[0x8B]++;
    }
    else if (nDelta > 0)
        pThis[0x8B]++;
    else if (nId > nCur)
    {
        nDelta = nCur - nId;
        pThis[0x8E]++;
    }
    pThis[0x265 + static_cast<unsigned char>(pThis[0x264])] = static_cast<char>(nDelta);
    pThis[0x264] = static_cast<char>(pThis[0x264] + 1);
    if (static_cast<unsigned char>(pThis[0x264]) == 100)
    {
        char cFlag = pThis[0x1D];
        pThis[0x8D] = pThis[0x8E];
        pThis[0x8C] = pThis[0x8B];
        if (cFlag == 0)
            sub_8246C3C0(pThis);
        pThis[0x8B] = 0;
        pThis[0x8E] = 0;
        pThis[0x264] = 0;
        memcpy(pThis + 0x2C9, pThis + 0x265, 100);
    }
    unsigned int nValue = *reinterpret_cast<const unsigned int*>(pData + 6);
    pCursor = pData + 10;
    if (nValue > *reinterpret_cast<unsigned int*>(pThis + 0x20))
        *reinterpret_cast<unsigned int*>(pThis + 0x20) = nValue;

    for (int i = 0; i < 2; i++)
    {
        void* pPool = (*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0
                          ? *reinterpret_cast<void**>(pThis + 0x30)
                          : *reinterpret_cast<void**>(pThis + 0x44);
        char* pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(pPool));
        char* pRecord = pNode + 8;
        *reinterpret_cast<unsigned int*>(pRecord) = nId + i;
        cSyncManager::ParseRecord(pThis, &pCursor, pRecord);
        unsigned char nNameLen = *pCursor;
        pCursor++;
        pRecord[0x81] = nNameLen;
        if (nNameLen != 0)
        {
            memcpy(pRecord + 0x31, pCursor, nNameLen);
            if (i == 0)
                pCursor += static_cast<unsigned char>(pRecord[0x81]);
        }
        if (sub_82469D18(pThis, *reinterpret_cast<unsigned int*>(pRecord)) == 0)
            sub_82469BF8(pThis, pNode);
        else if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
            sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x30), pNode);
        else
            sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x44), pNode);
    }
    return TRUE;
}

// retail 8246BB50 - PROVISIONAL name: receive handler for type 28 (a count byte, a base id, then per entry a record parsed by 8246B318 and a name). Entries whose id is already in the list at +0x48/+0x34 are returned to the pool, otherwise 82469BF8 is called. First argument is the sync object, see ReceiveType25.
void cSyncManager::ReceiveType28(DWORD bMaster, const BYTE* pData)
{
    char* pThis = reinterpret_cast<char*>(bMaster);
    unsigned char nCount = pData[2];
    int nBaseId = *reinterpret_cast<const int*>(pData + 3);
    const BYTE* pCursor = pData + 0xB;
    unsigned int nValue = *reinterpret_cast<const unsigned int*>(pData + 7);
    if (nValue > *reinterpret_cast<unsigned int*>(pThis + 0x20))
        *reinterpret_cast<unsigned int*>(pThis + 0x20) = nValue;
    for (int i = 0; i < nCount; i++)
    {
        void* pPool;
        if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] == 0)
            pPool = *reinterpret_cast<void**>(pThis + 0x44);
        else
            pPool = *reinterpret_cast<void**>(pThis + 0x30);
        char* pNode = static_cast<char*>(cSyncManager_TakeFreeNode_8246E648(pPool));
        int* pRecord = reinterpret_cast<int*>(pNode + 8);
        *pRecord = i + nBaseId;
        cSyncManager::ParseRecord(pThis, &pCursor, pRecord);
        unsigned char nNameLen = *pCursor++;
        pNode[0x89] = nNameLen;
        if (nNameLen != 0)
        {
            memcpy(pNode + 0x39, pCursor, nNameLen);
            pCursor += static_cast<unsigned char>(pNode[0x89]);
        }
        char bFlag = (*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50];
        char* pIter;
        if (bFlag == 0)
            pIter = *reinterpret_cast<char**>(pThis + 0x48);
        else
            pIter = *reinterpret_cast<char**>(pThis + 0x34);
        bool bFound = false;
        for (; pIter != 0; pIter = *reinterpret_cast<char**>(pIter + 4))
        {
            if (*reinterpret_cast<int*>(pIter + 8) == *pRecord)
            {
                bFound = true;
                break;
            }
        }
        if (bFound)
        {
            if (bFlag == 0)
                sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x44), pNode);
            else
                sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x30), pNode);
        }
        else
            sub_82469BF8(pThis, pNode);
    }
}

// retail 8246A478 - PROVISIONAL name: looks for the current sequence (global +0x10 minus the byte at +8) in both record lists (+0x34 and +0x48); when a list entry is found whose owner (+0x7C / +0x80) is the local player, stores GetTickCount() at +0x334 and the offset to the entry's tick (+0xC) at +0xC. Returns 1 only when both lists matched (or the sequence is below the base).
BOOL cSyncManager::CheckTickSync()
{
    char* pThis = reinterpret_cast<char*>(this);
    bool bFoundA = false;
    bool bFoundB = false;
    unsigned int nSeq = *reinterpret_cast<unsigned int*>(g_pUnknown82DE25C0 + 0x10);
    unsigned int nBase = static_cast<unsigned char>(pThis[8]);
    if (nSeq < nBase)
        return 1;
    int nTarget = nSeq - nBase;
    for (int** pIter = *reinterpret_cast<int***>(pThis + 0x34); pIter != 0; pIter = reinterpret_cast<int**>(pIter[1]))
    {
        if (reinterpret_cast<int*>(pIter)[2] == nTarget &&
            (pIter[0] == 0 || *(reinterpret_cast<int*>(pIter[0]) + 2) == nTarget - 1))
        {
            bFoundA = true;
            if (reinterpret_cast<int>(g_pUnknown82DE3F3C) == *reinterpret_cast<int*>(pThis + 0x7C))
            {
                int nTick = GetTickCount();
                *reinterpret_cast<int*>(pThis + 0x334) = nTick;
                *reinterpret_cast<int*>(pThis + 0xC) = nTick - reinterpret_cast<int*>(pIter)[3];
            }
            break;
        }
    }
    for (int** pIter = *reinterpret_cast<int***>(pThis + 0x48); pIter != 0; pIter = reinterpret_cast<int**>(pIter[1]))
    {
        if (reinterpret_cast<int*>(pIter)[2] == nTarget &&
            (pIter[0] == 0 || *(reinterpret_cast<int*>(pIter[0]) + 2) == nTarget - 1))
        {
            if (reinterpret_cast<int>(g_pUnknown82DE3F3C) == *reinterpret_cast<int*>(pThis + 0x80))
            {
                int nTick = GetTickCount();
                *reinterpret_cast<int*>(pThis + 0x334) = nTick;
                *reinterpret_cast<int*>(pThis + 0xC) = nTick - reinterpret_cast<int*>(pIter)[3];
            }
            bFoundB = true;
            break;
        }
    }
    return bFoundA && bFoundB;
}

BOOL cSyncManager::ReceiveControlData(const BYTE* pData)
{
    DWORD bMaster = g_bNetworkMaster;
    if (pData[1] != pData[0])
    {
        DebugLogCategory(g_pDebugLog, 5);
        return FALSE;
    }
    switch (pData[1])
    {
    case 25:
        ReceiveType25(bMaster, pData);
        return TRUE;
    case 26:
        ReceiveType26(bMaster, pData);
        return TRUE;
    case 27:
        ReceiveType27(bMaster, pData);
        return TRUE;
    case 28:
        ReceiveType28(bMaster, pData);
        return TRUE;
    }
    DebugLogCategory(g_pDebugLog, 5);
    return TRUE;
}

extern char* g_pSyncManager_82DE3EA8;      // retail 82DE3EA8 (PROVISIONAL name: the cSyncManager instance)
extern char g_bFlag_82DE25EB;              // PROVISIONAL name: set while a session is live
extern int g_nValue_82C631F0;              // PROVISIONAL name: set while a session is live
extern char* XL_SingletonInstance_821FA3D8();

// Writes the 9-byte message header used by the two senders below: type byte, then the record id and the manager's +0x24 value, both big-endian.
static void SyncMsg_WriteHeader(unsigned char* pBuf, unsigned char nMsg, unsigned int nId, unsigned int nValue)
{
    pBuf[0] = nMsg;
    pBuf[1] = (unsigned char)(nId >> 24);
    *(unsigned short*)(pBuf + 2) = (unsigned short)(nId >> 8);
    pBuf[4] = (unsigned char)nId;
    pBuf[5] = (unsigned char)(nValue >> 24);
    *(unsigned short*)(pBuf + 6) = (unsigned short)(nValue >> 8);
    pBuf[8] = (unsigned char)nValue;
}

// retail 8246BDC8 - PROVISIONAL name: sends message 0x1B (type 4) carrying every record of the list (+0x38, or +0x4C when the comm byte +8 is clear) from the one whose id equals the manager's +0x20 up to the end of the list. The start is stored at +0x84; the header holds the record count; each record is written through WriteRecord followed by a name length and name (length 0 when the name equals the previous node's). Returns 0 when the list is empty, the start id is past the head or is not found, else whether the send succeeded.
int sub_8246BDC8(char* pThis)
{
    unsigned char aBuf[40000];
    char* pComm = reinterpret_cast<char*>(g_pUnknown82DE3EA0);
    char* pNode = *reinterpret_cast<char**>(pThis + (pComm[8] != 0 ? 0x38 : 0x4C));
    if (pNode == 0)
        return 0;
    unsigned int nStart = *reinterpret_cast<unsigned int*>(pThis + 0x20);
    if (*reinterpret_cast<unsigned int*>(pNode + 8) < nStart)
        return 0;
    *reinterpret_cast<unsigned int*>(pThis + 0x84) = nStart;
    unsigned char nCount = (unsigned char)(*reinterpret_cast<unsigned int*>(pNode + 8) - nStart + 1);
    for (;;)
    {
        if (*reinterpret_cast<unsigned int*>(pNode + 8) == nStart)
            break;
        pNode = *reinterpret_cast<char**>(pNode);
        if (pNode == 0)
            return 0;
    }
    char* pRecord = pNode + 8;
    aBuf[0] = 0x1B;
    aBuf[1] = nCount;
    *reinterpret_cast<unsigned short*>(aBuf + 2) = (unsigned short)(*reinterpret_cast<unsigned int*>(pRecord) >> 16);
    *reinterpret_cast<unsigned short*>(aBuf + 4) = (unsigned short)*reinterpret_cast<unsigned int*>(pRecord);
    unsigned int nValue = *reinterpret_cast<unsigned int*>(pThis + 0x24);
    *reinterpret_cast<unsigned short*>(aBuf + 6) = (unsigned short)(nValue >> 16);
    *reinterpret_cast<unsigned short*>(aBuf + 8) = (unsigned short)nValue;
    BYTE* pCursor = aBuf + 10;
    int nSize = 10;
    bool bDone = false;
    while (!bDone)
    {
        cSyncManager::WriteRecord(pThis, &pCursor, pRecord, &nSize);
        char* pPrev = *reinterpret_cast<char**>(pNode);
        unsigned char nNameLen = 0;
        bool bSame = false;
        if (pPrev != 0)
        {
            int nLen = (unsigned char)pNode[0x89];
            if (nLen > 0)
            {
                bSame = true;
                for (int i = 0; i < nLen; i++)
                {
                    if ((unsigned char)pNode[0x39 + i] != (unsigned char)pPrev[0x39 + i])
                    {
                        bSame = false;
                        break;
                    }
                }
            }
        }
        if (!bSame)
            nNameLen = (unsigned char)pRecord[0x81];
        *pCursor = nNameLen;
        memcpy(pCursor + 1, pRecord + 0x31, nNameLen);
        pCursor = pCursor + 1 + nNameLen;
        nSize += nNameLen + 1;
        pNode = *reinterpret_cast<char**>(pNode + 4);
        pRecord = pNode + 8;
        if (pNode == 0)
            bDone = true;
    }
    Fun_Runtime::RetVal sent = reinterpret_cast<cNetCommManager*>(g_pUnknown82DE3EA0)->SendMsgTo(0x1B, 4, 0, aBuf, nSize);
    return sent.IsOK();
}

// Name length that follows a record in the 0x1A / 0x1B messages: 0 when the node's name equals its predecessor's (first node[0x89] bytes at +0x39), else the record's own length byte.
static unsigned char SyncNode_NameLen(char* pNode)
{
    char* pPrev = *reinterpret_cast<char**>(pNode);
    if (pPrev != 0)
    {
        int nLen = (unsigned char)pNode[0x89];
        if (nLen <= 0)
            return 0;
        int i = 0;
        for (; i < nLen; i++)
        {
            if ((unsigned char)pNode[0x39 + i] != (unsigned char)pPrev[0x39 + i])
                return (unsigned char)pNode[0x89];
        }
        return 0;
    }
    return (unsigned char)pNode[0x89];
}

// retail 8246C1D0 - PROVISIONAL name: sends message 0x1A (type 4, or 3 when the byte at +0x1E is clear) with the last two records of the list at +0x38 (or +0x4C when bSecond): the node before the tail (node[0]) and the tail node, each followed by a name length (0 when equal to the predecessor's) and name. No empty-list check.
int sub_8246C1D0(char* pThis, unsigned char bSecond)
{
    unsigned char aBuf[40000];
    char* pTail = *reinterpret_cast<char**>(pThis + (bSecond != 0 ? 0x4C : 0x38));
    char* pFirst = *reinterpret_cast<char**>(pTail);
    char* pRecord = pFirst + 8;
    BYTE* pCursor = aBuf + 9;
    int nSize = 9;
    SyncMsg_WriteHeader(aBuf, 0x1A, *reinterpret_cast<unsigned int*>(pRecord), *reinterpret_cast<unsigned int*>(pThis + 0x24));
    cSyncManager::WriteRecord(pThis, &pCursor, pRecord, &nSize);
    unsigned char nNameLen = SyncNode_NameLen(pFirst);
    *pCursor = nNameLen;
    memcpy(pCursor + 1, pRecord + 0x31, nNameLen);
    nSize += nNameLen + 1;
    pCursor = pCursor + 1 + nNameLen;
    char* pRecord2 = pTail + 8;
    cSyncManager::WriteRecord(pThis, &pCursor, pRecord2, &nSize);
    nNameLen = SyncNode_NameLen(pTail);
    *pCursor = nNameLen;
    memcpy(pCursor + 1, pRecord2 + 0x31, nNameLen);
    reinterpret_cast<cNetCommManager*>(g_pUnknown82DE3EA0)->SendMsgTo(0x1A, pThis[0x1E] != 0 ? 4 : 3, 0, aBuf, nSize + nNameLen + 1);
    return 1;
}

// retail 8246BFA0 - PROVISIONAL name: sends the first record of the list at +0x38 (or +0x4C when bSecond) as message 0x1C (type 4): header, the record through WriteRecord, name length + name, the two bytes at +0x20/+0x21 and the (+0x20)*8 payload bytes from +0x14. Returns 0 when the list is empty.
int sub_8246BFA0(char* pThis, unsigned char bSecond)
{
    unsigned char aBuf[40000];
    char* pNode = *reinterpret_cast<char**>(pThis + (bSecond != 0 ? 0x4C : 0x38));
    if (pNode == 0)
        return 0;
    char* pRecord = pNode + 8;
    BYTE* pCursor = aBuf + 9;
    int nSize = 9;
    SyncMsg_WriteHeader(aBuf, 0x1C, *reinterpret_cast<unsigned int*>(pRecord), *reinterpret_cast<unsigned int*>(pThis + 0x24));
    cSyncManager::WriteRecord(pThis, &pCursor, pRecord, &nSize);
    unsigned char nNameLen = (unsigned char)pRecord[0x81];
    *pCursor = nNameLen;
    memcpy(pCursor + 1, pRecord + 0x31, nNameLen);
    pCursor[1 + nNameLen] = (unsigned char)pRecord[0x20];
    pCursor[2 + nNameLen] = (unsigned char)pRecord[0x21];
    int nCount = (*reinterpret_cast<unsigned short*>(pRecord + 0x20) & 0x1FFF) << 3;
    memcpy(pCursor + 3 + nNameLen, *reinterpret_cast<void**>(pRecord + 0x14), nCount);
    reinterpret_cast<cNetCommManager*>(g_pUnknown82DE3EA0)->SendMsgTo(0x1C, 4, 0, aBuf, nSize + nNameLen + nCount + 3);
    return 1;
}

// retail 8246C0D0 - PROVISIONAL name: like sub_8246BFA0 (message 0x19) but without the payload: header, record and name only; the message type is 4 when the byte at +0x1E is set, else 3. No empty-list check.
int sub_8246C0D0(char* pThis, unsigned char bSecond)
{
    unsigned char aBuf[40000];
    char* pRecord = *reinterpret_cast<char**>(pThis + (bSecond != 0 ? 0x4C : 0x38)) + 8;
    BYTE* pCursor = aBuf + 9;
    int nSize = 9;
    SyncMsg_WriteHeader(aBuf, 0x19, *reinterpret_cast<unsigned int*>(pRecord), *reinterpret_cast<unsigned int*>(pThis + 0x24));
    cSyncManager::WriteRecord(pThis, &pCursor, pRecord, &nSize);
    unsigned char nNameLen = (unsigned char)pRecord[0x81];
    *pCursor = nNameLen;
    memcpy(pCursor + 1, pRecord + 0x31, nNameLen);
    reinterpret_cast<cNetCommManager*>(g_pUnknown82DE3EA0)->SendMsgTo(0x19, pThis[0x1E] != 0 ? 4 : 3, 0, aBuf, nSize + nNameLen + 1);
    return 1;
}

// retail 824699A0 - PROVISIONAL name: resets the sync manager's per-session state (flags, counters, 100-byte tables at +0x265/+0x2C9).
void SyncManager_ResetSession_824699A0()
{
    char* pThis = g_pSyncManager_82DE3EA8;
    g_bFlag_82DE25EB = 1;
    pThis[0x1D] = 0;
    char* p = pThis + 0x2C9;
    pThis[0x1E] = 0;
    pThis[9] = 0;
    pThis[0x32D] = 1;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0x264] = 0;
    *(int*)(pThis + 0x25C) = 0;
    pThis[8] = 1;
    int n = 100;
    do
    {
        n--;
        p[-100] = 0;
        *p = 0;
        p++;
    } while (n != 0);
    pThis[0x8B] = 0;
    pThis[0x8D] = 0;
    pThis[0x8E] = 0;
    *(int*)(pThis + 0x330) = 0;
    pThis[0x8A] = pThis[8];
    *(int*)(pThis + 0x334) = 0;
    *(int*)(pThis + 0x20) = 0;
    pThis[0x8F] = 1;
    pThis[0x90] = 0;
    g_nValue_82C631F0 = 1;
    pThis[0x91] = 0;
    pThis[0x92] = 0;
    pThis[0x95] = 0;
    pThis[0x93] = 0;
    pThis[0x94] = 0;
    *(int*)(pThis + 0xAC) = 0;
    *(int*)(pThis + 0xB0) = 0;
    *(int*)(pThis + 0xB4) = 0;
    pThis[0xBA] = 0;
    pThis[0xBB] = 0;
    pThis[0xBC] = 0;
    pThis[0x96] = 0;
    pThis[0x97] = 0;
    *(short*)(pThis + 0x98) = 0;
    *(short*)(pThis + 0x9A) = 0;
    pThis[0xB8] = 0;
    pThis[0xB9] = 0;
    *(short*)(pThis + 0x9C) = 0;
    *(short*)(pThis + 0x9E) = 0;
    *(int*)(pThis + 0xA0) = 0;
    *(int*)(pThis + 0xA4) = 0;
    *(int*)(pThis + 0xA8) = 0;
    pThis[0xBD] = 0;
    pThis[0xBE] = 0;
    char* pSingleton = XL_SingletonInstance_821FA3D8();
    char bFlag = 0;
    if (*(int*)(pSingleton + 0x1C0) != 0 && *(int*)(pSingleton + 0x1C0) == 1)
        bFlag = 1;
    pThis[0xBF] = bFlag;
    pThis[0x258] = 0;
    char* pTime = g_pUnknown82DE25C0;
    *(int*)(pTime + 0x10) = 0;
    pTime[0xE] = 1;
    pThis[0x10] = 0;
    pThis[0x11] = 0;
    pThis[0x12] = 0;
    pThis[0x13] = 0;
    pThis[0x14] = 0;
    pThis[0x259] = 0;
    pThis[0x25A] = 0;
    pThis[0xC1] = 0;
    *(int*)(pThis + 0xC4) = 0;
    *(int*)(pThis + 0x18) = 0;
    pThis[0x1C] = 0;
    *(int*)(pThis + 4) = 0;
}

extern void CWNet_ReleaseMember_82466468(char* pThis); // cSockets.cpp

// retail 8246E900 - PROVISIONAL name: releases the node's member (node +8) and returns the node to the pool's ring (+0x14 array, +0x10 write index, +4 capacity, +8 live count).
void sub_8246E900(void* pPool, void* pNode)
{
    int* pRing = (int*)pPool;
    CWNet_ReleaseMember_82466468((char*)pNode + 8);
    ((int*)pRing[5])[pRing[4]] = (int)pNode;
    unsigned int nIndex = pRing[4] + 1;
    pRing[4] = nIndex;
    pRing[2] = pRing[2] - 1;
    if ((unsigned int)pRing[1] <= nIndex)
        pRing[4] = 0;
}

// retail 8246D8F8 - PROVISIONAL name: pooled-list destructor (vtable 0x820A1900): returns every node (list head at +8, next at node+4) to the pool at +4, then clears the list fields.
void PooledList_Dtor_8246D8F8(void* pThis)
{
    int* p = (int*)pThis;
    p[0] = 0x820A1900;
    if (p[1] != 0)
    {
        int* pNode = (int*)p[2];
        while (pNode != 0)
        {
            int* pNext = (int*)pNode[1];
            sub_8246E900((void*)p[1], pNode);
            pNode = pNext;
        }
        p[4] = 0;
        p[3] = 0;
        p[2] = 0;
        *(int*)(p[1] + 0x1C) = 0;
    }
    p[3] = 0;
    p[2] = 0;
    p[4] = 0;
    p[1] = 0;
}

// retail 8246DCC8 - PROVISIONAL name: like PooledList_Dtor_8246D8F8 but returns nodes through sub_8246E6D0 and also deletes the owned pool (deleting dtor, vtable slot 0).
void PooledList_DtorOwned_8246DCC8(void* pThis)
{
    int* p = (int*)pThis;
    p[0] = 0x820A1900;
    if (p[1] != 0)
    {
        int* pNode = (int*)p[2];
        while (pNode != 0)
        {
            int* pNext = (int*)pNode[1];
            sub_8246E6D0((void*)p[1], pNode);
            pNode = pNext;
        }
        p[4] = 0;
        p[3] = 0;
        p[2] = 0;
        *(int*)(p[1] + 0x1C) = 0;
    }
    int* pPool = (int*)p[1];
    if (pPool != 0)
    {
        ((void(*)(int*, int))((int*)*pPool)[0])(pPool, 1);
        p[1] = 0;
    }
    p[3] = 0;
    p[2] = 0;
    p[4] = 0;
    p[1] = 0;
}

extern void sub_82463160(void* pRecord); // retail 82463160, declared only

// retail 8246E098 - PROVISIONAL name: pops a node from the pool's ring (pool at list+4: +4 capacity, +8 count, +0xC read index, +0x14 array), constructs its record (node+8), pushes it at the list's head (+0xC, tail +8, count +0x10) and returns the record, or 0 when the pool is exhausted.
int* PooledList_Push_8246E098(void* pThis)
{
    int* p = (int*)pThis;
    int* pPool = (int*)p[1];
    if ((unsigned int)pPool[2] < (unsigned int)pPool[4 - 3])
    {
        int* pNode = *(int**)(pPool[3] * 4 + pPool[5]);
        if (pNode != 0)
            sub_82463160(pNode + 2);
        *(int*)(pPool[3] * 4 + pPool[5]) = 0;
        unsigned int nIndex = pPool[3] + 1;
        pPool[3] = nIndex;
        if ((unsigned int)pPool[1] <= nIndex)
            pPool[3] = 0;
        pPool[2] = pPool[2] + 1;
        if (pNode != 0)
        {
            if (p[3] == 0)
            {
                p[3] = (int)pNode;
                pNode[0] = 0;
                *(int*)(p[3] + 4) = 0;
                p[2] = p[3];
            }
            else
            {
                pNode[0] = p[3];
                pNode[1] = 0;
                *(int*)(p[3] + 4) = (int)pNode;
                p[3] = (int)pNode;
            }
            p[4] = p[4] + 1;
            return pNode + 2;
        }
    }
    return 0;
}

// retail 8246E978 - PROVISIONAL name: PooledList_DtorOwned without the vtable store and with the node return inlined (ring push as in sub_8246E6D0-style helpers).
void sub_8246E978(void* pThis)
{
    int* p = (int*)pThis;
    if (p[1] != 0)
    {
        int* pNode = (int*)p[2];
        while (pNode != 0)
        {
            int* pPool = (int*)p[1];
            int* pNext = (int*)pNode[1];
            ((int*)pPool[5])[pPool[4]] = (int)pNode;
            unsigned int nIndex = pPool[4] + 1;
            pPool[4] = nIndex;
            pPool[2] = pPool[2] - 1;
            pNode = pNext;
            if ((unsigned int)pPool[1] <= nIndex)
                pPool[4] = 0;
        }
        p[4] = 0;
        p[3] = 0;
        p[2] = 0;
        *(int*)(p[1] + 0x1C) = 0;
    }
    int* pOwned = (int*)p[1];
    if (pOwned != 0)
    {
        ((void(*)(int*, int))((int*)*pOwned)[0])(pOwned, 1);
        p[1] = 0;
    }
    p[3] = 0;
    p[2] = 0;
    p[4] = 0;
    p[1] = 0;
}

// retail 8246E7C8 - PROVISIONAL name: destroys a 16-entry (0x18-byte) node pool. Entries still referenced by the ring (+0x20..) are marked free; every other entry's owned member (entry+0x6C-0xC.. i.e. +0x18 within the entry) is released (vtable slot 1, then deleting dtor) and the entry is pushed back on the ring (+0x14 array, +0x10 index, +4 capacity, +8 count).
void sub_8246E7C8(void* pThis)
{
    int* p = (int*)pThis;
    if ((unsigned int)p[2] > 0)
    {
        char flags[0x10];
        int* pSlot = p + 8;
        for (int i = 0; i < 0x10; i++)
            flags[i] = 1;
        int n = 0x10;
        do
        {
            if (*pSlot != 0)
            {
                int nIdx = (*pSlot - p[6]) / 0x18;
                flags[nIdx] = 0;
            }
            n--;
            pSlot++;
        } while (n != 0);
        unsigned int i = 0;
        int* pMember = p + 0x1B;
        do
        {
            if (flags[i] != 0)
            {
                if ((int*)*pMember != 0)
                {
                    char tmp[0x10];
                    ((void(*)(char*, int*))((int*)*(int*)*pMember)[1])(tmp, (int*)*pMember);
                    int* pObj = (int*)*pMember;
                    if (pObj != 0)
                    {
                        ((void(*)(int*, int))((int*)*pObj)[0])(pObj, 1);
                        *pMember = 0;
                    }
                }
                ((int**)p[5])[p[4]] = pMember - 3;
                unsigned int nIndex = p[4] + 1;
                p[4] = nIndex;
                p[2] = p[2] - 1;
                if ((unsigned int)p[1] <= nIndex)
                    p[4] = 0;
            }
            i++;
            pMember += 6;
        } while (i < 0x10);
    }
}

// retail 8246ECE0 - PROVISIONAL name: pops a 0xA024-byte buffer node from the pool ring (+0xC read index, +0x14 array, +4 capacity, +8 count), clears it and returns it, or 0 when exhausted.
char* sub_8246ECE0(void* pThis)
{
    int* p = (int*)pThis;
    char* pNode;
    if ((unsigned int)p[2] < (unsigned int)p[1])
    {
        pNode = (char*)((int*)p[5])[p[3]];
        if (pNode != 0)
        {
            pNode[8] = 0;
            memset(pNode + 9, 0, 0xA000);
            *(int*)(pNode + 0xA00C) = 0;
            *(int*)(pNode + 0xA010) = 0;
            *(int*)(pNode + 0xA014) = 0;
            *(int*)(pNode + 0xA018) = 0;
            *(int*)(pNode + 0xA01C) = 0;
            pNode[0xA020] = 0;
            pNode[0xA021] = 0;
        }
        ((int*)p[5])[p[3]] = 0;
        unsigned int nIndex = p[3] + 1;
        p[3] = nIndex;
        if ((unsigned int)p[1] <= nIndex)
            p[3] = 0;
        p[2] = p[2] + 1;
    }
    else
    {
        pNode = 0;
    }
    return pNode;
}

extern int* g_pCWNetObjectList_82D98EFC; // cSockets.cpp: global object list (list at +0xC)

// retail 8246C498 - PROVISIONAL name: dispatches a received message record. Types below 100 go to the session owner's vtable slot 0xB; others are routed to the object whose id (+0x30 & 0xFFFF) equals the record's id (+2), via that object's vtable slot 0xE. A failing delivery logs category 7 and is swallowed.
int* sub_8246C498(int* pResult, unsigned char* pMsg)
{
    int nResult;
    char tmp[0x10];
    if (*pMsg < 100)
    {
        int* pOwner = (int*)g_pUnknown82DE3EA0;
        int* pRet = ((int*(*)(char*, int*, unsigned char*))((int*)*pOwner)[0xB])(tmp, pOwner, pMsg);
        nResult = *pRet;
    }
    else
    {
        for (int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC); pNode != 0; pNode = (int*)pNode[1])
        {
            if ((*(unsigned int*)(pNode[2] + 0x30) & 0xFFFF) == *(unsigned int*)(pMsg + 2))
            {
                int* pObj = (int*)pNode[2];
                if (pObj != 0 && pObj[0x10] != 0)
                {
                    int* pRet = ((int*(*)(char*, int*, int, int, unsigned char*, int))((int*)*pObj)[0xE])(
                        tmp, pObj, *pMsg, *(int*)(pMsg + 0xA010), pMsg + 1, *(int*)(pMsg + 0xA008));
                    nResult = *pRet;
                    if (nResult >= 0)
                        goto done;
                    DebugLogCategory(g_pDebugLog, 7);
                }
                break;
            }
        }
        nResult = 1;
    }
done:
    *pResult = nResult;
    return pResult;
}

extern int g_nCWNetDefault_8308DEBC;
extern int g_nNetFailed_82C624B8;
extern void sub_82B672C4(void* pLock);     // enter
extern void sub_82B672D4(void* pLock);     // leave

// retail 8246C5A8 - PROVISIONAL name: queues an outgoing message on the send queue: takes a 0xA024-byte buffer node from the pool (queue +0x1C) via sub_8246ECE0, links it at the head (+0x24, tail +0x20, count +0x28), fills type/data/size/param/ticks. The queue lock (+0x30) is taken only when the owner's byte +6 is set. Failure (no node) logs category 7.
int* sub_8246C5A8(int* pResult, char* pQueue, unsigned char nType, void* pData, unsigned int nSize, int nParam, unsigned char nFlag)
{
    if (g_pUnknown82DE3EA0[6] != 0)
        sub_82B672C4(pQueue + 0x30);
    int* pNode = (int*)sub_8246ECE0(*(void**)(pQueue + 0x1C));
    if (pNode != 0)
    {
        if (*(int*)(pQueue + 0x24) == 0)
        {
            *(int**)(pQueue + 0x24) = pNode;
            pNode[0] = 0;
            *(int*)(*(int*)(pQueue + 0x24) + 4) = 0;
            *(int*)(pQueue + 0x20) = *(int*)(pQueue + 0x24);
        }
        else
        {
            pNode[0] = *(int*)(pQueue + 0x24);
            pNode[1] = 0;
            *(int**)(*(int*)(pQueue + 0x24) + 4) = pNode;
            *(int**)(pQueue + 0x24) = pNode;
        }
        *(int*)(pQueue + 0x28) = *(int*)(pQueue + 0x28) + 1;
        if (pNode + 2 != 0)
        {
            *(unsigned char*)(pNode + 2) = nType;
            if (nSize < 0xA000)
                memcpy((char*)pNode + 9, pData, nSize);
            pNode[0x2804] = (int)nSize;
            int nQueueId = *(int*)(pQueue + 0x2C);
            pNode[0x2806] = nParam;
            pNode[0x2803] = nQueueId;
            int nTick = (int)GetTickCount();
            pNode[0x2805] = nTick;
            unsigned char* pOwner = g_pUnknown82DE3EA0;
            pNode[0x2807] = nTick;
            *((unsigned char*)pNode + 0xA021) = nFlag;
            if (pOwner[6] != 0)
                sub_82B672D4(pQueue + 0x30);
            *pResult = g_nCWNetDefault_8308DEBC;
            return pResult;
        }
    }
    DebugLogCategory(g_pDebugLog, 7);
    if (g_pUnknown82DE3EA0[6] != 0)
        sub_82B672D4(pQueue + 0x30);
    *pResult = g_nNetFailed_82C624B8;
    return pResult;
}

// 8246FCA8: rebuild the free-ring of a 1000-entry pool of 0x120-byte records (PROVISIONAL name)
void sub_8246FCA8(char* pPool)
{
    if (*(int*)(pPool + 8) != 0)
    {
        char used[1000];
        memset(used, 1, 1000);
        int* pSlot = (int*)(pPool + 0x20);
        int n = 1000;
        do
        {
            if (*pSlot != 0)
            {
                int d = *pSlot - *(int*)(pPool + 0x18);
                used[d / 0x120] = 0;
            }
            n--;
            pSlot++;
        } while (n != 0);
        unsigned i = 0;
        int pRec = (int)(pPool + 0xFC0);
        do
        {
            if (used[i] != 0)
            {
                *(int*)(*(int*)(pPool + 0x10) * 4 + *(int*)(pPool + 0x14)) = pRec;
                unsigned w = *(unsigned*)(pPool + 0x10) + 1;
                *(unsigned*)(pPool + 0x10) = w;
                *(int*)(pPool + 8) = *(int*)(pPool + 8) - 1;
                if (*(unsigned*)(pPool + 4) <= w)
                    *(unsigned*)(pPool + 0x10) = 0;
            }
            i++;
            pRec += 0x120;
        } while (i < 1000);
    }
}

// 82470950: join a player into the game session if the session owner is active, return default result (PROVISIONAL name)
extern int* cGameSessionManager_AddJoinPlayer_823C4BD0(int* pOut, void* pUnused, char* pJoin);
extern char* g_pUnknown82DE27E4;
extern int g_nDefault_8308F9F8;
int* sub_82470950(int* pResult, char* pJoin)
{
    if (*(char*)(g_pUnknown82DE3EA0 + 8) != '\0')
    {
        int tmp[8];
        cGameSessionManager_AddJoinPlayer_823C4BD0(tmp, g_pUnknown82DE27E4, pJoin);
    }
    *pResult = g_nDefault_8308F9F8;
    return pResult;
}

// 82470E50: init session state then invoke vtable slot 3 on the object, return default result (PROVISIONAL name)
extern int* CWNet_InitSessionState_82466640(int* pResult, char* pThis);
int* sub_82470E50(int* pResult, int* pObj)
{
    int tmp[8];
    CWNet_InitSessionState_82466640(tmp, (char*)pObj);
    ((void(*)(int*))((int*)*(int*)pObj)[3])(pObj);
    *pResult = g_nDefault_8308F9F8;
    return pResult;
}

// 82470A70: open a remote player slot from a join message and copy its wide name (PROVISIONAL name)
extern int* g_pUnknown82DE2674;
extern int g_nFailed_82C62520;
int* sub_82470A70(int* pResult, char* pThis, char* pMsg)
{
    int nDefault = g_nDefault_8308F9F8;
    int* pMgr = g_pUnknown82DE2674;
    if (*(char*)(pThis + 0x52) == '\0')
    {
        short* pName = (short*)(pMsg + 10);
        char* pSlot = ((char*(*)(int*, int, int, short*))((int*)*pMgr)[0x154 / 4])(pMgr, 1, *(int*)(pThis + 0x98), pName);
        if (pSlot == 0)
        {
            *pResult = g_nFailed_82C62520;
            return pResult;
        }
        char* pPlayer = *(char**)(pThis + 0x98);
        *(char*)(pPlayer + 0x140) = 1;
        *(char**)(pPlayer + 0x1DC) = pSlot;
        int* pInner = *(int**)(pSlot + 0xC4);
        *(char*)(pSlot + 0x14F1) = *(char*)(pMsg + 9);
        *(char*)((char*)pInner + 0x24) = *(char*)(pThis + 0x50);
        char c50 = *(char*)(pThis + 0x50);
        *(char*)((char*)pInner + 0x1D) = 1;
        *(char*)((char*)pInner + 0x23) = c50;
        int tmp[8];
        int* pSub = (int*)pMgr[0x31];
        ((void(*)(int*, int*, char*))((int*)*pSub)[0x68 / 4])(tmp, pSub, pSlot);
        short s = *pName;
        unsigned i;
        for (i = 0; s != 0 && i < 0xFE; i++)
        {
            short* p = pName;
            pName++;
            *(char*)(pSlot + 0x1534 + i) = (char)*p;
            s = *pName;
        }
        *(char*)(pSlot + 0x1534 + i) = 0;
        int r = ((int(*)(int*))((int*)*pInner)[0x40 / 4])(pInner);
        *(int*)(pThis + 0x94) = r;
    }
    *pResult = nDefault;
    return pResult;
}

// 82475A28: dispatch a net command id (0xAA-0xAD) to a vtable slot (PROVISIONAL name)
int* sub_82475A28(int* pResult, int* pObj, int nCmd, int nArg4, int nArg5)
{
    switch (nCmd)
    {
    case 0xAA:
        ((void(*)(int*, int*))((int*)*pObj)[0x6C / 4])(pResult, pObj);
        break;
    case 0xAB:
        ((void(*)(int*, int*))((int*)*pObj)[0x68 / 4])(pResult, pObj);
        break;
    case 0xAC:
        ((void(*)(int*, int*))((int*)*pObj)[0x70 / 4])(pResult, pObj);
        break;
    case 0xAD:
        ((void(*)(int*, int*, int))((int*)*pObj)[0x74 / 4])(pResult, pObj, nArg5);
        break;
    default:
        *pResult = 1;
    }
    return pResult;
}
