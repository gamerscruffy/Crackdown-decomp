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
    static void ReceiveType27(DWORD bMaster, const BYTE* pData); // retail 8246B890
    static void ReceiveType28(DWORD bMaster, const BYTE* pData); // retail 8246BB50
};

extern void* sub_8246E648(void* pPool);                  // retail 8246E648, declared only
extern void sub_8246DDC8(void* pPool, void* pNode);       // retail 8246DDC8, declared only

// retail 82469B18 - PROVISIONAL name: takes a node from the pool at +0x2C (or +0x40 when bSecondPool), links it into the pool and returns its 0x228-byte zeroed record (node + 8); the node's +0x1C gets a 32000-byte buffer when the manager flag +0x1D is set.
void* cSyncManager::AllocRecord(unsigned char bSecondPool)
{
    char* pThis = reinterpret_cast<char*>(this);
    char* pPool = pThis + 0x2C;
    if (bSecondPool != 0)
        pPool = pThis + 0x40;
    char* pNode = static_cast<char*>(sub_8246E648(*reinterpret_cast<void**>(pPool + 4)));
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
extern unsigned char sub_82469D18(void* pThis, unsigned int nId);          // retail 82469D18, declared only
extern void sub_82469BF8(void* pThis);                                     // retail 82469BF8, declared only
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
    pNode = static_cast<char*>(sub_8246E648(*reinterpret_cast<void**>(pPool)));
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
        sub_82469BF8(pThis);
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
        pNode = static_cast<char*>(sub_8246E648(*reinterpret_cast<void**>(pThis + 0x30)));
        nLine = 0x870;
    }
    else
    {
        pNode = static_cast<char*>(sub_8246E648(*reinterpret_cast<void**>(pThis + 0x44)));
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
        sub_82469BF8(pThis);
        return;
    }
    if ((*reinterpret_cast<char**>(g_pUnknown82DE3EA0 + 0x328))[0x50] != 0)
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x30), pNode);
    else
        sub_8246E6D0(*reinterpret_cast<void**>(pThis + 0x44), pNode);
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
        char* pNode = static_cast<char*>(sub_8246E648(pPool));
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
            sub_82469BF8(pThis);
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
