#include <xtl.h>
#include <string.h>
#include "live/XL_cLive.h"
// XL_cStatistics.h inlines (raw-offset pass)
#include "fundamental/Memory.h"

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
extern void sub_8242B668(void* pStats);
extern void sub_8242B820(void* pStats);
extern void sub_8242BB18(void* pStats);
extern void sub_8242BC08(void* pStats);

// retail 8242B210: PROVISIONAL name; state machine step, pThis is the sub-object at +4.
void XL_cStatistics_Update_8242B210(char* pThis)
{
    if (g_bUnknown82DE293F || sub_82418938(sub_823C65A0()) != 2)
        return;
    char* pStats = pThis - 4;
    switch (*(unsigned int*)(pThis + 4))
    {
    case 0:
        sub_8242B668(pStats);
        break;
    case 1:
        sub_8242B820(pStats);
        break;
    case 2:
        sub_8242BB18(pStats);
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
        sub_8242BC08(pStats);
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
