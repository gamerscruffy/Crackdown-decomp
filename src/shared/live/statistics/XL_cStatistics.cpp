#include <xtl.h>
#include <string.h>
#include <string>
#include "fundamental/cLocalisedString.h"
#include "live/XL_cLive.h"
// XL_cStatistics.h inlines (raw-offset pass)
#include "fundamental/Memory.h"
#include "fundamental/Timers.h"
#include "savegame/cLoadStream.h"
#include "savegame/cSaveStream.h"

// retail 82453FF0 - PROVISIONAL name: free a list node and its two buffers (bDelete unused)
void sub_82453FF0(void* pNode, int bDelete)
{
    char* p = (char*)pNode;
    if (*(void**)(p + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 4), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    if (*(void**)(p + 8) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(p + 8), (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
        *(void**)(p + 8) = 0;
    }
    Fun_Runtime::cMemoryBlock block(p, (Fun_Runtime::eMemCtorType)1);
    block.Deallocate();
}

// retail 8244D9E0: PROVISIONAL name; delete every node of the two singly linked lists headed at +0 and +4
void XL_cStatistics_ClearLists_8244D9E0(int* pThis)
{
    while (pThis[0] != 0)
    {
        int* pNode = (int*)pThis[0];
        int pNext = pNode[0];
        if (pNode != 0)
        {
            sub_82453FF0(pNode, 1);
            pThis[0] = 0;
        }
        pThis[0] = pNext;
    }
    while (pThis[1] != 0)
    {
        int* pNode = (int*)pThis[1];
        int pNext = pNode[0];
        if (pNode != 0)
        {
            sub_82453FF0(pNode, 1);
            pThis[1] = 0;
        }
        pThis[1] = pNext;
    }
}

// Block of sixteen 16-byte nodes with a byte-index free stack.
struct XL_sStatBlock
{
    XL_sStatBlock* m_pNext;   // +0x00
    char* m_pData;            // +0x04
    char* m_pFreeStack;       // +0x08
    unsigned char m_nFree;    // +0x0C
    unsigned char m_nUsed;    // +0x0D
};

// retail 82456E80 - PROVISIONAL name: take one node from a block, creating its storage on first use.
char* XL_cStatistics_BlockAlloc_82456E80(XL_sStatBlock* pThis)
{
    if (!pThis->m_pData)
        pThis->m_pData = (char*)Fun_Runtime::FunMalloc(0x100, 0, (eMemType)0, false, Fun_Runtime::eMemCtorType_None, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.h", 0xee);
    if (!pThis->m_pFreeStack)
        pThis->m_pFreeStack = new((eMemType)0, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.h", 0xf0) char[0x10];
    if (pThis->m_nFree)
    {
        unsigned char i = --pThis->m_nFree;
        return pThis->m_pData + (unsigned char)pThis->m_pFreeStack[i] * 16;
    }
    return pThis->m_pData + pThis->m_nUsed++ * 16;
}

struct XL_sStatPool
{
    XL_sStatBlock* m_pHead;  // +0x00
    XL_sStatBlock* m_pFull;  // +0x04
};

// retail 824522D0 - PROVISIONAL name: allocate from the head block, moving it to the full chain once exhausted.
char* XL_cStatistics_PoolAlloc_824522D0(XL_sStatPool* pThis)
{
    if (!pThis->m_pHead)
    {
        XL_sStatBlock* pBlock = (XL_sStatBlock*)new((eMemType)0, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.h", 0x6d) char[0x10];
        if (pBlock)
        {
            pBlock->m_nUsed = 0;
            pBlock->m_pData = 0;
            pBlock->m_pFreeStack = 0;
            pBlock->m_nFree = 0;
            pBlock->m_pNext = 0;
        }
        pBlock->m_pNext = pThis->m_pHead; // ORIGINAL BUG: dereferences null if the allocation failed
        pThis->m_pHead = pBlock;
    }
    char* pNode = XL_cStatistics_BlockAlloc_82456E80(pThis->m_pHead);
    XL_sStatBlock* pHead = pThis->m_pHead;
    if (pHead->m_nFree == 0 && pHead->m_nUsed == 0x10)
    {
        XL_sStatBlock* pFull = pThis->m_pFull;
        XL_sStatBlock* pNext = pHead->m_pNext;
        pHead->m_pNext = pFull;
        pHead = pThis->m_pHead;
        pThis->m_pHead = pNext;
        pThis->m_pFull = pHead;
    }
    return pNode;
}

extern char* sub_823C65A0();              // Live::cSingleton<Live::cLocalPlayer>::Instance
extern int sub_82418938(void* pThis);     // sign-in state
extern unsigned char g_bUnknown82DE293F;  // retail 82DE293F: blocks statistics updates
__declspec(noinline) void XL_cStatistics_ProcessQueue_8242B668(char* pStats);
__declspec(noinline) void XL_cStatistics_WriteNext_8242B820(char* pStats);
__declspec(noinline) void XL_cStatistics_EndWrite_8242BB18(char* pStats);
extern void sub_824298B0(void* pLeaderboard); // refreshes the leaderboard's stats
extern void sub_8244E458(void** ppResult, void* pVector, void* pFirst, void* pLast); // vector erase
__declspec(noinline) void XL_cStatistics_FinishFlush_8242BC08(char* pStats);

// retail 8242B210: PROVISIONAL name; state machine step, pThis is the sub-object at +4.
void XL_cStatistics_Update_8242B210(char* pThis)
{
    if (g_bUnknown82DE293F || sub_82418938(sub_823C65A0()) != 2)
        return;
    char* pStats = pThis - 4;
    switch (*(unsigned int*)(pThis + 4))
    {
    case 0:
        XL_cStatistics_ProcessQueue_8242B668(pStats);
        break;
    case 1:
        XL_cStatistics_WriteNext_8242B820(pStats);
        break;
    case 2:
        XL_cStatistics_EndWrite_8242BB18(pStats);
        break;
    case 3:
    {
        XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pStats + 0x68);
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        DWORD dwResult = XSessionFlushStats(*(HANDLE*)(pStats + 0x84), pOverlapped);
        if (dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING)
            *(int*)(pStats + 8) = 4;
        else
        {
            Live::Log(L"Error flushing stats - 0x%x", dwResult);
            *(int*)(pStats + 8) = 0;
        }
        break;
    }
    case 4:
        XL_cStatistics_FinishFlush_8242BC08(pStats);
        break;
    }
}

extern void sub_82448420(void* pQueue, void* pEntry); // queues the failed request again
extern void sub_82448928(void* pVector, void* pEntry); // push_back

// retail 8242BB18: PROVISIONAL name; finishes the pending write and records its entry once
void XL_cStatistics_EndWrite_8242BB18(char* pStats)
{
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pStats + 0x68);
    if (!XHasOverlappedIoCompleted(pOverlapped))
        return;
    if (XGetOverlappedExtendedError(pOverlapped) != ERROR_SUCCESS)
        sub_82448420(pStats + 0xC, pStats + 0x20);
    else
    {
        char* pFirst = *(char**)(pStats + 0x54);
        char* pLast = *(char**)(pStats + 0x58);
        while (pFirst != pLast && *(int*)(pFirst + 4) != *(int*)(pStats + 0x2C))
            pFirst += 8;
        if (pFirst == pLast)
            sub_82448928(pStats + 0x50, pStats + 0x28);
        if (pStats[0x3C])
            pStats[0x60] = 1;
    }
    *(int*)(pStats + 8) = 0;
}

struct sRefPtr; // XL_U_cRefPtr.cpp
extern sRefPtr* RefPtr_AssignWeak_82459A38(sRefPtr* pThis, const sRefPtr* pOther);
extern void sub_82448D20(void* pQueue); // std::deque::pop_back
extern void sub_8244EBE0(void* pQueue); // empties the queue

int g_nUnknown82DE2948 = 0; // retail 82DE2948 PROVISIONAL name

struct sStatRequestHead // PROVISIONAL name
{
    int m_nType;          // +0x00
    int m_nUnknown04;     // +0x04
    __int64 m_nUnknown08; // +0x08, a sRefPtr follows at +0x10
};

// retail 8242A210: PROVISIONAL name; takes the next queued request and picks the state for it
void XL_cStatistics_NextRequest_8242A210(char* pThis)
{
    char* pQueue = pThis + 0xc;
    if (g_nUnknown82DE2948 == 0)
    {
        sub_8244EBE0(pQueue);
        return;
    }
    if (*(int*)(pThis + 0x1c) == 0)
        return;
    unsigned nIndex = *(int*)(pQueue + 0x10) + *(int*)(pQueue + 0xc) - 1;
    if (*(unsigned*)(pQueue + 8) <= nIndex)
        nIndex -= *(unsigned*)(pQueue + 8);
    char* pRequest = (*(char***)(pQueue + 4))[nIndex];
    sStatRequestHead* pCurrent = (sStatRequestHead*)(pThis + 0x20);
    pCurrent->m_nType = ((sStatRequestHead*)pRequest)->m_nType;
    pCurrent->m_nUnknown04 = ((sStatRequestHead*)pRequest)->m_nUnknown04;
    pCurrent->m_nUnknown08 = ((sStatRequestHead*)pRequest)->m_nUnknown08;
    RefPtr_AssignWeak_82459A38((sRefPtr*)(pThis + 0x30), (const sRefPtr*)(pRequest + 0x10));
    sub_82448D20(pQueue);
    if (pCurrent->m_nType == 0)
        *(int*)(pThis + 8) = 1;
    else if (pCurrent->m_nType == 1)
        *(int*)(pThis + 8) = 3;
}

extern void* g_p82DE3EA8;    // retail 82DE3EA8
extern float g_f82BA8A8C;    // retail 82BA8A8C (0.6)

// retail 8242A7C8: PROVISIONAL name; returns to the idle state once the wait for this kind of request is over
void XL_cStatistics_CheckWait_8242A7C8(char* pThis)
{
    float fSeconds;
    if (g_nUnknown82DE2948 == 1)
        fSeconds = g_p82DE3EA8 ? 3.0f : g_f82BA8A8C;
    else if (g_nUnknown82DE2948 == 2)
        fSeconds = 300.0f;
    else if (g_nUnknown82DE2948 == 3)
        fSeconds = g_f82BA8A8C;
    else
        return;
    unsigned __int64 nWait = (unsigned __int64)((float)Fun_Runtime::cTimer::GetTimerFreq() * fSeconds);
    unsigned __int64 nEnd = nWait + *(unsigned __int64*)(pThis + 0x68);
    if (Fun_Runtime::cTimer::GetTicks() >= nEnd)
        *(int*)(pThis + 8) = 0;
}

// retail 8242BC08: PROVISIONAL name; once the flush completes, logs and refreshes the flushed leaderboards
void XL_cStatistics_FinishFlush_8242BC08(char* pStats)
{
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pStats + 0x68);
    if (!XHasOverlappedIoCompleted(pOverlapped))
        return;
    DWORD dwResult = XGetOverlappedExtendedError(pOverlapped);
    if (dwResult)
    {
        Live::Log(L"Error flushing stats - 0x%x", dwResult);
        *(int*)(pStats + 8) = 0;
        return;
    }
    char** ppFirst = *(char***)(pStats + 0x54);
    // entries are 8-byte reference pointers: {proxy, leaderboard}
    for (; ppFirst != *(char***)(pStats + 0x58); ppFirst += 2)
    {
        std::wstring name(cLocalisedString::GetString(*(unsigned int*)(ppFirst[1] + 0x10)));
        Live::Log(L"Leaderboard flushed: %s\n", name.c_str());
    }
    for (ppFirst = *(char***)(pStats + 0x54); ppFirst != *(char***)(pStats + 0x58); ppFirst += 2)
    {
        sub_824298B0(ppFirst[1]);
    }
    void* pResult;
    sub_8244E458(&pResult, pStats + 0x50, *(void**)(pStats + 0x54), *(void**)(pStats + 0x58));
    *(pStats + 0x60) = 0;
    *(pStats + 0x40) = 0;
    *(unsigned __int64*)(pStats + 0x48) = Fun_Runtime::cTimer::GetTicks();
    *(int*)(pStats + 8) = 0;
    *(pStats + 0x41) = 1;
}

static unsigned int XL_cStatistics_WriteCount(const char* pStats) // PROVISIONAL name: vector size at +0x50
{
    const char* pBegin = *(const char* const*)(pStats + 0x54);
    return pBegin ? (unsigned int)(*(const char* const*)(pStats + 0x58) - pBegin) >> 3 : 0;
}

// retail 8242B668: PROVISIONAL name; writes queued requests until five leaderboards are pending, then decides
// whether to flush
void XL_cStatistics_ProcessQueue_8242B668(char* pStats)
{
    unsigned __int64 nNow = Fun_Runtime::cTimer::GetTicks();
    for (;;)
    {
        bool bRepeat = false;
        int nQueued = *(int*)(pStats + 0x1c);
        for (;;)
        {
            if (nQueued == 0 || XL_cStatistics_WriteCount(pStats) > 4)
                break;
            *(int*)(pStats + 8) = 1;
            do
            {
                if (*(int*)(pStats + 8) == 1)
                    XL_cStatistics_WriteNext_8242B820(pStats);
                else if (*(int*)(pStats + 8) == 2)
                    XL_cStatistics_EndWrite_8242BB18(pStats);
            } while (*(int*)(pStats + 8) != 0);
            bRepeat = true;
            int nLeft = *(int*)(pStats + 0x1c);
            if (nLeft == nQueued)
            {
                bRepeat = false;
                break;
            }
            nQueued = nLeft;
        }
        if (XL_cStatistics_WriteCount(pStats) != 0
            && (!*(pStats + 0x41)
                || Fun_Runtime::cTimer::Ticks2Secs(nNow - *(unsigned __int64*)(pStats + 0x48)) > 300.0f))
        {
            *(pStats + 0x40) = 1;
        }
        if (XL_cStatistics_WriteCount(pStats) > 4
            && (!*(pStats + 0x41)
                || Fun_Runtime::cTimer::Ticks2Secs(nNow - *(unsigned __int64*)(pStats + 0x48)) > 180.0f))
        {
            *(pStats + 0x40) = 1;
        }
        if (*(pStats + 0x60))
            *(pStats + 0x40) = 1;
        if (*(pStats + 0x40))
        {
            *(int*)(pStats + 8) = 3;
            return;
        }
        if (!bRepeat)
            return;
    }
}

struct sUnknown8242BAB0; // XL_U_cRefPtr.cpp: a queued leaderboard write
extern sUnknown8242BAB0* Assign_8242BAB0(sUnknown8242BAB0* pThis, const sUnknown8242BAB0* pOther);
extern void sub_824484C0(void* pQueue);                // std::deque::pop_back
extern void sub_82448420(void* pQueue, void* pRecord); // std::deque::push_front

class cStatValue // PROVISIONAL name: the virtual base of a queued value
{
public:
    virtual ~cStatValue();
    virtual void Get(XUSER_DATA* pData) = 0; // PROVISIONAL name
};

static char* XL_cStatistics_BackRecord(char* pStats) // PROVISIONAL name: back() of the queue at +0xC
{
    unsigned int nIndex = *(int*)(pStats + 0x1c) + *(int*)(pStats + 0x18) - 1;
    if (*(unsigned int*)(pStats + 0x14) <= nIndex)
        nIndex -= *(unsigned int*)(pStats + 0x14);
    return (*(char***)(pStats + 0x10))[nIndex];
}

// retail 8242B820: PROVISIONAL name; writes the last queued value to its leaderboard
void XL_cStatistics_WriteNext_8242B820(char* pStats)
{
    XSESSION_VIEW_PROPERTIES** ppView = (XSESSION_VIEW_PROPERTIES**)(pStats + 0x64);
    if (*ppView)
    {
        if ((*ppView)->pProperties)
        {
            Fun_Runtime::cMemoryBlock block((*ppView)->pProperties, (Fun_Runtime::eMemCtorType)1);
            block.Deallocate();
            (*ppView)->pProperties = 0;
        }
        if (*ppView)
        {
            Fun_Runtime::cMemoryBlock block(*ppView, (Fun_Runtime::eMemCtorType)1);
            block.Deallocate();
            *ppView = 0;
        }
    }
    *ppView = (XSESSION_VIEW_PROPERTIES*)operator new(
        sizeof(XSESSION_VIEW_PROPERTIES), eMem_XboxLive,
        "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.cpp", 0x6fd);
    (*ppView)->dwViewId = *(DWORD*)(*(char**)(XL_cStatistics_BackRecord(pStats) + 0xc) + 0xc);
    (*ppView)->dwNumProperties = 1;
    (*ppView)->pProperties = (XUSER_PROPERTY*)operator new(
        sizeof(XUSER_PROPERTY), eMem_XboxLive,
        "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.cpp", 0x700);
    (*ppView)->pProperties->dwPropertyId = *(DWORD*)(XL_cStatistics_BackRecord(pStats) + 0x10);
    char* pValue = *(char**)(XL_cStatistics_BackRecord(pStats) + 0x18);
    cStatValue* pBase = (cStatValue*)(pValue + 4 + (*(int**)(pValue + 4))[1]);
    pBase->Get(&(*ppView)->pProperties->value);
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pStats + 0x68);
    memset(pOverlapped, 0, sizeof(XOVERLAPPED));
    DWORD dwResult = XSessionWriteStats(*(HANDLE*)(pStats + 0x84), *(XUID*)XL_cStatistics_BackRecord(pStats), 1,
                                        *ppView, pOverlapped);
    Assign_8242BAB0((sUnknown8242BAB0*)(pStats + 0x20), (const sUnknown8242BAB0*)XL_cStatistics_BackRecord(pStats));
    if (dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING)
    {
        sub_824484C0(pStats + 0xc);
        *(int*)(pStats + 8) = 2;
        return;
    }
    sub_82448420(pStats + 0xc, pStats + 0x20);
    *(int*)(pStats + 8) = 0;
}

// PROVISIONAL name: std::wstring ordering functor used by the statistics maps
struct XL_cWStringLess
{
    bool operator()(const std::wstring& a, const std::wstring& b) const;
};

bool XL_cWStringLess::operator()(const std::wstring& a, const std::wstring& b) const
{
    return wcscmp(a.c_str(), b.c_str()) < 0;
}

struct sStatIdMapIterator
{
    sStatIdMapIterator() {} // non-POD: returned by hidden pointer
    char* m_pNode;
};
struct sStatIdMap
{
    int m_Unknown00;
    char* m_pHead;
};
extern sStatIdMapIterator sub_824496B8(sStatIdMap& map, const int& key); // std::map find

// PROVISIONAL name: looks up the XUID stored for a user index
bool XL_cStatistics_FindXuid_824344A0(char* pThis, unsigned __int64* pXuid, int userIndex)
{
    sStatIdMap& map = *(sStatIdMap*)(pThis + 8);
    sStatIdMapIterator it = sub_824496B8(map, userIndex);
    if (it.m_pNode == map.m_pHead)
        return false;
    *pXuid = *(unsigned __int64*)(it.m_pNode + 0x18);
    return true;
}

// Result of the text formatters below: a non-POD (string) type, returned by hidden pointer.
struct sStatText
{
    sStatText(const sStatText&);
    int m_Data[7];
};
extern sStatText sub_82428770(__int64 value);
extern sStatText sub_82435770(unsigned value);

// PROVISIONAL names: attribute accessors entered through a secondary base; the value sits just before it
sStatText XL_cStatistics_FormatValue_82434A88(char* pBase)
{
    return sub_82428770(*(int*)(pBase - 4));
}

sStatText XL_cStatistics_FormatDate_82434D10(char* pBase)
{
    return sub_82435770((unsigned)*(float*)(pBase - 4));
}

struct sStatProperty
{
    unsigned char m_Type;
    int m_Unknown04;
    int m_nSize;       // +8
    const void* m_pData; // +0xC
};
class cStatPropertySource
{
public:
    virtual const void* GetData(int* pSize) const = 0;
};

void XL_cStatistics_GetProperty_82434EC8(char* pBase, sStatProperty* pProperty)
{
    pProperty->m_Type = 6;
    int size;
    pProperty->m_pData = ((cStatPropertySource*)(pBase - 8))->GetData(&size);
    pProperty->m_nSize = size;
}

extern sStatIdMapIterator sub_824492A0(sStatIdMap& map, sStatIdMapIterator where); // std::map erase
extern unsigned __int64& sub_82449158(sStatIdMap& map, const int& key);            // std::map operator[]
extern int g_aUnknown82BA8AA8[];                                                   // 155 keys, 77 per page
extern void* XL_SingletonInstance_82459180();

// PROVISIONAL name: loads one page of stored XUIDs
void XL_cStatistics_LoadPage_824346B8(char* pThis, SaveGame::cLoadStream* pStream, int nPage)
{
    sStatIdMap& map = *(sStatIdMap*)(pThis + 8);
    int nFirst = nPage * 77;
    int nEnd = nFirst + 77;
    if (nEnd > 155)
        nEnd = 155;
    for (int i = nFirst; i < nEnd; ++i)
    {
        XL_SingletonInstance_82459180();
        int key = g_aUnknown82BA8AA8[i];
        __int64 value;
        pStream->Read(&value, sizeof(value));
        if (value != -1)
        {
            sub_82449158(map, key) = value;
        }
        else
        {
            sStatIdMapIterator it = sub_824496B8(map, key);
            bool found = it.m_pNode != map.m_pHead;
            if (found)
                sub_824492A0(map, it);
        }
    }
    pThis[0x14 + nPage] = 0;
}

// PROVISIONAL name: saves one page of stored XUIDs (-1 for missing entries)
void XL_cStatistics_SavePage_824347A8(char* pThis, SaveGame::cSaveStream* pStream, int nPage)
{
    sStatIdMap& map = *(sStatIdMap*)(pThis + 8);
    int nFirst = nPage * 77;
    int nEnd = nFirst + 77;
    if (nEnd > 155)
        nEnd = 155;
    for (int i = nFirst; i < nEnd; ++i)
    {
        XL_SingletonInstance_82459180();
        int key = g_aUnknown82BA8AA8[i];
        unsigned __int64 value = (unsigned __int64)-1;
        sStatIdMapIterator it = sub_824496B8(map, key);
        bool found = it.m_pNode != map.m_pHead;
        if (found)
            value = *(unsigned __int64*)(it.m_pNode + 0x18);
        pStream->WriteUInt64(value);
    }
    pThis[0x14 + nPage] = 0;
}

// PROVISIONAL name: records the XUID of a user index, time-stamping the first change in each of two slots
void XL_cStatistics_SetXuid_82434518(char* pThis, int userIndex, unsigned __int64 xuid)
{
    sStatIdMap& map = *(sStatIdMap*)(pThis + 8);
    sStatIdMapIterator it = sub_824496B8(map, userIndex);
    for (int i = 0; i < 2; ++i)
    {
        bool* pChanged = (bool*)(pThis + 0x14) + i;
        if (!*pChanged)
        {
            bool isEnd = it.m_pNode == map.m_pHead;
            if (isEnd || xuid != *(unsigned __int64*)(it.m_pNode + 0x18))
            {
                *pChanged = true;
                QueryPerformanceCounter((LARGE_INTEGER*)(pThis + 0x18) + i);
            }
        }
    }
    bool isEnd = it.m_pNode == map.m_pHead;
    if (isEnd)
        sub_82449158(map, userIndex) = xuid;
    else
        *(unsigned __int64*)(it.m_pNode + 0x18) = xuid;
}

struct sStatProgressEntry
{
    unsigned char m_bUnlocked;
    unsigned char m_Unknown01[0x27];
};
struct sStatProgressGroup
{
    sStatProgressEntry m_Entries[25];
    unsigned m_nCount; // +0x3E8
    int m_Unknown3EC;
};
extern sStatProgressGroup g_aUnknown82DE2A18[5];

// PROVISIONAL name: saves 155 values (stride 0x1C, from +8) and one flag byte per progress entry
void XL_cStatistics_SaveProgress_824414A8(char* pThis, SaveGame::cSaveStream* pStream)
{
    char* pValue = pThis + 8;
    for (int i = 0; i < 155; ++i, pValue += 0x1C)
        pStream->WriteValue(*(float*)pValue);
    for (sStatProgressGroup* pGroup = g_aUnknown82DE2A18; pGroup < g_aUnknown82DE2A18 + 5; ++pGroup)
    {
        for (unsigned j = 0; j < pGroup->m_nCount; ++j)
            pStream->WriteValue(pGroup->m_Entries[j].m_bUnlocked);
    }
}
