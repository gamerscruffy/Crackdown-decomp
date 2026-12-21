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
