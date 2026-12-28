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

// retail 82447778 - PROVISIONAL name: construct three empty list pairs and a self-linked sentinel node taken from the pool.
int* XL_cStatistics_Construct_82447778(int* pThis)
{
    pThis[0] = 0;
    pThis[1] = 0;
    XL_cStatistics_ClearLists_8244D9E0(pThis);
    pThis[2] = 0;
    pThis[3] = 0;
    XL_cStatistics_ClearLists_8244D9E0(pThis + 2);
    pThis[4] = 0;
    pThis[5] = 0;
    XL_cStatistics_ClearLists_8244D9E0(pThis + 4);
    int* pSentinel = (int*)XL_cStatistics_PoolAlloc_824522D0((XL_sStatPool*)pThis);
    if (pSentinel)
        pSentinel[0] = (int)pSentinel;
    if (pSentinel + 1)
        pSentinel[1] = (int)pSentinel;
    pThis[6] = (int)pSentinel;
    pThis[7] = 0;
    return pThis;
}

struct sRefPtr; // XL_U_cRefPtr.cpp
extern void RefPtr_Release_8245B9B8(sRefPtr* pThis);
extern int LinearHelper_8244DA70(int, int, int); // retail 8244DA70: frees a list node

// retail 82447890 - PROVISIONAL name: unlink one node from the circular list (sentinel at +0x18), free it and
// return the following node through pResult.
int* XL_cStatistics_ListErase_82447890(int* pResult, int* pThis, int* pNode)
{
    int pNext = pNode[0];
    if (pNode != (int*)pThis[6])
    {
        *(int*)pNode[1] = pNode[0];
        *(int*)(pNode[0] + 4) = pNode[1];
        pNode[2] = (int)0x820ACE24; // vtable of the node payload
        RefPtr_Release_8245B9B8((sRefPtr*)(pNode + 2));
        LinearHelper_8244DA70((int)pThis, (int)pNode, 1);
        pThis[7] = pThis[7] - 1;
    }
    *pResult = pNext;
    return pResult;
}

// retail 82447910 - PROVISIONAL name: empty the circular node list, releasing and freeing every node, keeping the sentinel.
void XL_cStatistics_ListClear_82447910(int* pThis)
{
    int* pSentinel = (int*)pThis[6];
    int* pNode = (int*)pSentinel[0];
    pSentinel[0] = (int)pSentinel;
    *(int*)(pThis[6] + 4) = pThis[6];
    pThis[7] = 0;
    if (pNode != (int*)pThis[6])
    {
        int* pNext;
        do
        {
            pNext = (int*)pNode[0];
            pNode[2] = (int)0x820ACE24; // vtable of the node payload
            RefPtr_Release_8245B9B8((sRefPtr*)(pNode + 2));
            LinearHelper_8244DA70((int)pThis, (int)pNode, 1);
            pNode = pNext;
        } while (pNext != (int*)pThis[6]);
    }
}

// retail 82447830 - PROVISIONAL name: destroy the lists and sentinel built by XL_cStatistics_Construct_82447778.
int* XL_cStatistics_Destruct_82447830(int* pThis)
{
    XL_cStatistics_ListClear_82447910(pThis);
    LinearHelper_8244DA70((int)pThis, pThis[6], 1);
    pThis[6] = 0;
    XL_cStatistics_ClearLists_8244D9E0(pThis + 4);
    XL_cStatistics_ClearLists_8244D9E0(pThis + 2);
    XL_cStatistics_ClearLists_8244D9E0(pThis);
    return pThis;
}

extern void* cAllocator_Allocate_824571A0(void* pThis, unsigned n); // cAllocatorInstances.cpp

// retail 82447B10 - PROVISIONAL name: map constructor; allocates the red-black tree header node (parent/left/right
// all pointing at itself, flagged as the nil node) and empties the element count.
int* XL_cStatistics_MapConstruct_82447B10(int* pThis)
{
    int* pHead = (int*)cAllocator_Allocate_824571A0(pThis + 1, 1);
    if (pHead)
        pHead[0] = 0;
    if (pHead + 1)
        pHead[1] = 0;
    if (pHead + 2)
        pHead[2] = 0;
    ((char*)pHead)[0x19] = 0;
    ((char*)pHead)[0x18] = 1;
    pThis[1] = (int)pHead;
    ((char*)pHead)[0x19] = 1;
    *(int*)(pThis[1] + 4) = pThis[1];
    *(int*)pThis[1] = pThis[1];
    *(int*)(pThis[1] + 8) = pThis[1];
    pThis[2] = 0;
    return pThis;
}

extern void* cAllocator_Allocate_82457238(void* pThis, unsigned n); // cAllocatorInstances.cpp

// retail 82448200 - PROVISIONAL name: second map constructor (larger node, flags at +0x20/+0x21); same header-node
// setup as XL_cStatistics_MapConstruct_82447B10.
int* XL_cStatistics_MapConstruct_82448200(int* pThis)
{
    int* pHead = (int*)cAllocator_Allocate_82457238(pThis + 1, 1);
    if (pHead)
        pHead[0] = 0;
    if (pHead + 1)
        pHead[1] = 0;
    if (pHead + 2)
        pHead[2] = 0;
    ((char*)pHead)[0x21] = 0;
    ((char*)pHead)[0x20] = 1;
    pThis[1] = (int)pHead;
    ((char*)pHead)[0x21] = 1;
    *(int*)(pThis[1] + 4) = pThis[1];
    *(int*)pThis[1] = pThis[1];
    *(int*)(pThis[1] + 8) = pThis[1];
    pThis[2] = 0;
    return pThis;
}

extern void LinearHelper_8244D778(int* pVector, int nNewCapacity); // retail 8244D778: vector reserve
extern void LinearHelper_82454AF8(int* pVector, int* pWhere, int nCount, int* pValue); // retail 82454AF8: vector insert n

// retail 824475F0 - PROVISIONAL name: vector<RefPtr>::push_back. Elements are 8 bytes (vtable, object); the vector
// begin/end/capacity pointers sit at +4/+8/+0xC.
void XL_cStatistics_VectorPushBack_824475F0(int* pThis, int* pValue)
{
    int nSize;
    int nCap;
    if (pThis[1] == 0)
    {
        nSize = 0;
        nCap = 0;
    }
    else
    {
        nSize = (pThis[2] - pThis[1]) >> 3;
        nCap = (pThis[3] - pThis[1]) >> 3;
    }
    if (nSize == nCap)
        LinearHelper_8244D778(pThis, 0);
    if (pThis[1] == 0 || (unsigned)((pThis[3] - pThis[1]) >> 3) <= (unsigned)((pThis[2] - pThis[1]) >> 3))
    {
        LinearHelper_82454AF8(pThis, (int*)pThis[2], 1, pValue);
    }
    else
    {
        int* pSlot = (int*)pThis[2];
        if (pSlot)
        {
            pSlot[1] = 0;
            pSlot[0] = 0x820ACB50;
            int pObj = pValue[1];
            if (pObj == 0)
            {
                pSlot[1] = 0;
                pThis[2] = (int)(pSlot + 2);
                return;
            }
            pSlot[1] = pObj;
            int pCount = *(int*)(*(int*)(pObj + 4) + 4) + pObj;
            *(int*)(pCount + 8) = *(int*)(pCount + 8) + 1;
        }
        pThis[2] = (int)(pSlot + 2);
    }
}

extern void LinearHelper_8244DB70(int* pVector, int nNewCapacity); // retail 8244DB70: vector reserve (12-byte elements)
extern void LinearHelper_82454DF8(int* pVector, int* pWhere, int nCount, int* pValue); // retail 82454DF8: vector insert n

// retail 82447988 - PROVISIONAL name: vector of 12-byte POD elements push_back; begin/end/capacity at +4/+8/+0xC.
void XL_cStatistics_VectorPushBack12_82447988(int* pThis, int* pValue)
{
    int nSize;
    int nCap;
    if (pThis[1] == 0)
    {
        nSize = 0;
        nCap = 0;
    }
    else
    {
        nSize = (pThis[2] - pThis[1]) / 12;
        nCap = (pThis[3] - pThis[1]) / 12;
    }
    if (nSize == nCap)
        LinearHelper_8244DB70(pThis, 0);
    if (pThis[1] == 0 || (unsigned)((pThis[3] - pThis[1]) / 12) <= (unsigned)((pThis[2] - pThis[1]) / 12))
    {
        LinearHelper_82454DF8(pThis, (int*)pThis[2], 1, pValue);
    }
    else
    {
        int* pSlot = (int*)pThis[2];
        if (pSlot)
        {
            pSlot[0] = pValue[0];
            pSlot[1] = pValue[1];
            pSlot[2] = pValue[2];
        }
        pThis[2] = (int)(pSlot + 3);
    }
}

// retail 82451AE0 - PROVISIONAL name: empty a circular node list (sentinel at +4, count at +8), freeing each node's
// owned buffer at +0x38, its string storage at +0x1C and the node itself.
void XL_cStatistics_NodeListClear_82451AE0(int* pThis)
{
    int* pSentinel = (int*)pThis[1];
    int* pNode = (int*)pSentinel[0];
    pSentinel[0] = (int)pSentinel;
    *(int*)(pThis[1] + 4) = pThis[1];
    pThis[2] = 0;
    if (pNode != (int*)pThis[1])
    {
        int* pNext;
        do
        {
            pNext = (int*)pNode[0];
            pNode[2] = 0x820ACB34; // vtable of the node payload
            if (pNode[0xe] != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pNode[0xe], (Fun_Runtime::eMemCtorType)2);
                block.Deallocate();
                pNode[0xe] = 0;
            }
            if (7 < (unsigned)pNode[0xc] && pNode[7] != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pNode[7], Fun_Runtime::eMemCtorType_None);
                block.Deallocate();
            }
            pNode[0xc] = 7;
            pNode[0xb] = 0;
            *(short*)(pNode + 7) = 0;
            Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            pNode = pNext;
        } while (pNext != (int*)pThis[1]);
    }
}

extern int* LinearHelper_82451F10(int* pResult, int* pTree, int bLeft, int* pParent, unsigned long long* pValue); // retail 82451F10: tree node insert
extern void LinearHelper_82453D88(int** pIterator); // retail 82453D88: iterator decrement

// retail 82451CC0 - PROVISIONAL name: map<unsigned long long, ...>::insert (unique); fills pResult with the
// {iterator, inserted} pair. Nodes keep the 64-bit key at +0x10 and the nil flag at +0x29.
int* XL_cStatistics_MapInsert64_82451CC0(int* pResult, int* pTree, unsigned long long* pKey)
{
    bool bLeft = true;
    int* pParent = (int*)pTree[1];
    if (*(char*)(pParent[1] + 0x29) == 0)
    {
        int* pCur = (int*)pParent[1];
        do
        {
            pParent = pCur;
            bLeft = *pKey < *(unsigned long long*)(pParent + 4);
            if (bLeft)
                pCur = (int*)pParent[0];
            else
                pCur = (int*)pParent[2];
        } while (*(char*)((int)pCur + 0x29) == 0);
    }
    int aTemp[4];
    if (bLeft)
    {
        if (*(int**)pTree[1] == pParent)
        {
            int* pInserted = LinearHelper_82451F10(aTemp, pTree, 1, pParent, pKey);
            ((char*)pResult)[4] = 1;
            pResult[0] = pInserted[0];
            return pResult;
        }
        int* pIter = pParent;
        LinearHelper_82453D88(&pIter);
        pParent = pIter;
    }
    if (*(unsigned long long*)(pParent + 4) < *pKey)
    {
        int* pInserted = LinearHelper_82451F10(aTemp, pTree, bLeft, pParent, pKey);
        ((char*)pResult)[4] = 1;
        pResult[0] = pInserted[0];
    }
    else
    {
        pResult[0] = (int)pParent;
        ((char*)pResult)[4] = 0;
    }
    return pResult;
}

struct sNode_82457088; // XL_U_cRefPtr.cpp
extern void RefTree_Erase_82457088(void* pTree, sNode_82457088* pRoot);
extern void LinearHelper_8267F8C8(int** pIterator); // retail 8267F8C8: iterator increment
extern void LinearHelper_82447090(int* pResult, int* pTree, int* pWhere); // retail 82447090: erase one node

// retail 82451E18 - PROVISIONAL name: map::erase(first, last). Erasing the whole range just resets the tree.
int* XL_cStatistics_MapEraseRange_82451E18(int* pResult, int* pTree, int* pFirst, int* pLast)
{
    int* pHeader = (int*)pTree[1];
    if ((int*)pHeader[0] == pFirst && pHeader == pLast)
    {
        RefTree_Erase_82457088(pTree, (sNode_82457088*)pHeader[1]);
        *(int*)(pTree[1] + 4) = pTree[1];
        pTree[2] = 0;
        *(int*)pTree[1] = pTree[1];
        *(int*)(pTree[1] + 8) = pTree[1];
        *pResult = *(int*)pTree[1];
        return pResult;
    }
    while (pLast != pFirst)
    {
        int* pErase = pFirst;
        LinearHelper_8267F8C8(&pFirst);
        int aTemp[4];
        LinearHelper_82447090(aTemp, pTree, pErase);
    }
    *pResult = (int)pFirst;
    return pResult;
}

extern int* LinearHelper_8244CF20(int* pResult, int* pTree, int bLeft, int* pParent, unsigned* pValue); // retail 8244CF20: tree node insert
extern void LinearHelper_82453ED8(int** pIterator); // retail 82453ED8: iterator decrement

// retail 82452A30 - PROVISIONAL name: map<unsigned, ...>::insert (unique), same shape as the 64-bit key variant at
// 82451CC0; 32-bit key at +0x10 and nil flag at +0x21.
int* XL_cStatistics_MapInsert32_82452A30(int* pResult, int* pTree, unsigned* pKey)
{
    bool bLeft = true;
    int* pParent = (int*)pTree[1];
    if (*(char*)(pParent[1] + 0x21) == 0)
    {
        int* pCur = (int*)pParent[1];
        do
        {
            pParent = pCur;
            bLeft = *pKey < (unsigned)pParent[4];
            if (bLeft)
                pCur = (int*)pParent[0];
            else
                pCur = (int*)pParent[2];
        } while (*(char*)((int)pCur + 0x21) == 0);
    }
    int aTemp[4];
    if (bLeft)
    {
        if (*(int**)pTree[1] == pParent)
        {
            int* pInserted = LinearHelper_8244CF20(aTemp, pTree, 1, pParent, pKey);
            ((char*)pResult)[4] = 1;
            pResult[0] = pInserted[0];
            return pResult;
        }
        int* pIter = pParent;
        LinearHelper_82453ED8(&pIter);
        pParent = pIter;
    }
    if ((unsigned)pParent[4] < *pKey)
    {
        int* pInserted = LinearHelper_8244CF20(aTemp, pTree, bLeft, pParent, pKey);
        ((char*)pResult)[4] = 1;
        pResult[0] = pInserted[0];
    }
    else
    {
        pResult[0] = (int)pParent;
        ((char*)pResult)[4] = 0;
    }
    return pResult;
}

extern void LinearHelper_8270FC40(int* pTree, int* pRoot); // retail 8270FC40: std::_Tree::_Erase
extern void LinearHelper_8270FBB0(int** pIterator); // retail 8270FBB0: iterator increment
extern void LinearHelper_824492A0(int* pResult, int* pTree, int* pWhere); // retail 824492A0: erase one node

// retail 82452B70 - PROVISIONAL name: map::erase(first, last) for the 8270FC40 tree instantiation (same shape as
// XL_cStatistics_MapEraseRange_82451E18).
int* XL_cStatistics_MapEraseRangeB_82452B70(int* pResult, int* pTree, int* pFirst, int* pLast)
{
    int* pHeader = (int*)pTree[1];
    if ((int*)pHeader[0] == pFirst && pHeader == pLast)
    {
        LinearHelper_8270FC40(pTree, (int*)pHeader[1]);
        *(int*)(pTree[1] + 4) = pTree[1];
        pTree[2] = 0;
        *(int*)pTree[1] = pTree[1];
        *(int*)(pTree[1] + 8) = pTree[1];
        *pResult = *(int*)pTree[1];
        return pResult;
    }
    while (pLast != pFirst)
    {
        int* pErase = pFirst;
        LinearHelper_8270FBB0(&pFirst);
        int aTemp[4];
        LinearHelper_824492A0(aTemp, pTree, pErase);
    }
    *pResult = (int)pFirst;
    return pResult;
}

// retail 82452C68 - PROVISIONAL name: uninitialized fill of nCount 0xB0-byte virtual-base objects, each copied from
// pSource (vtables set, then 0xA4 bytes of body copied from +4).
void XL_cStatistics_UninitFill176_82452C68(char* pDest, unsigned nCount, char* pSource)
{
    for (; nCount != 0; --nCount)
    {
        if (pDest)
        {
            int* pObj = (int*)pDest;
            pObj[0] = 0x820ACBD8;
            pObj[0x2a] = 0x820E5958;
            pObj[0x2b] = 0;
            *(int*)(pDest + *(int*)(pObj[0] + 4)) = 0x820ACBD4;
            memcpy(pDest + 4, pSource + 4, 0xa4);
        }
        pDest += 0xb0;
    }
}

extern int* LinearHelper_824530F0(int* pResult, int* pTree, int bLeft, int* pParent, unsigned long long* pValue); // retail 824530F0: tree node insert

// retail 82452EA0 - PROVISIONAL name: map<unsigned long long, ...>::insert (unique); 64-bit key at +0x10, nil flag at +0x21.
int* XL_cStatistics_MapInsert64B_82452EA0(int* pResult, int* pTree, unsigned long long* pKey)
{
    bool bLeft = true;
    int* pParent = (int*)pTree[1];
    if (*(char*)(pParent[1] + 0x21) == 0)
    {
        int* pCur = (int*)pParent[1];
        do
        {
            pParent = pCur;
            bLeft = *pKey < *(unsigned long long*)(pParent + 4);
            if (bLeft)
                pCur = (int*)pParent[0];
            else
                pCur = (int*)pParent[2];
        } while (*(char*)((int)pCur + 0x21) == 0);
    }
    int aTemp[4];
    if (bLeft)
    {
        if (*(int**)pTree[1] == pParent)
        {
            int* pInserted = LinearHelper_824530F0(aTemp, pTree, 1, pParent, pKey);
            ((char*)pResult)[4] = 1;
            pResult[0] = pInserted[0];
            return pResult;
        }
        int* pIter = pParent;
        LinearHelper_82453ED8(&pIter);
        pParent = pIter;
    }
    if (*(unsigned long long*)(pParent + 4) < *pKey)
    {
        int* pInserted = LinearHelper_824530F0(aTemp, pTree, bLeft, pParent, pKey);
        ((char*)pResult)[4] = 1;
        pResult[0] = pInserted[0];
    }
    else
    {
        pResult[0] = (int)pParent;
        ((char*)pResult)[4] = 0;
    }
    return pResult;
}

struct sTreeNode_824501A8; // XL_U_cRefPtr.cpp
extern void RefTree_Erase_824501A8(void* pTree, sTreeNode_824501A8* pRoot);
extern void LinearHelper_82570F68(int** pIterator); // retail 82570F68: iterator increment
extern void LinearHelper_8244A908(int* pResult, int* pTree, int* pWhere); // retail 8244A908: erase one node

// retail 82453528 - PROVISIONAL name: map::erase(first, last), third instantiation (see MapEraseRange_82451E18).
int* XL_cStatistics_MapEraseRangeC_82453528(int* pResult, int* pTree, int* pFirst, int* pLast)
{
    int* pHeader = (int*)pTree[1];
    if ((int*)pHeader[0] == pFirst && pHeader == pLast)
    {
        RefTree_Erase_824501A8(pTree, (sTreeNode_824501A8*)pHeader[1]);
        *(int*)(pTree[1] + 4) = pTree[1];
        pTree[2] = 0;
        *(int*)pTree[1] = pTree[1];
        *(int*)(pTree[1] + 8) = pTree[1];
        *pResult = *(int*)pTree[1];
        return pResult;
    }
    while (pLast != pFirst)
    {
        int* pErase = pFirst;
        LinearHelper_82570F68(&pFirst);
        int aTemp[4];
        LinearHelper_8244A908(aTemp, pTree, pErase);
    }
    *pResult = (int)pFirst;
    return pResult;
}

extern void* cAllocator_Allocate_82457A68(void* pThis, unsigned n); // cAllocatorInstances.cpp

// retail 82453CF0 - PROVISIONAL name: std::_Tree::_Buynode; allocate a node holding a copy of the ref-counted value
// at pValue and link it with the given left/parent/right pointers and colour.
void XL_cStatistics_BuyNode_82453CF0(int* pThis, int pLeft, int pParent, int pRight, int* pValue, char nColor)
{
    int* pNode = (int*)cAllocator_Allocate_82457A68(pThis + 1, 1);
    if (pNode)
    {
        pNode[0] = pLeft;
        pNode[1] = pParent;
        pNode[2] = pRight;
        pNode[3] = 0x820ACBB8; // vtable of the node payload
        pNode[4] = 0;
        int pObj = pValue[1];
        if (pObj == 0)
        {
            pNode[4] = 0;
            ((char*)pNode)[0x14] = nColor;
            ((char*)pNode)[0x15] = 0;
            return;
        }
        pNode[4] = pObj;
        *(int*)(pObj + 4) = *(int*)(pObj + 4) + 1;
        ((char*)pNode)[0x14] = nColor;
        ((char*)pNode)[0x15] = 0;
    }
}

extern void* cAllocator_Allocate_82452238(void* pThis, unsigned n); // cAllocatorInstances.cpp
extern void sub_8239E900(); // std::vector<...>::_Xlen
extern void CallVirt0Range(int a, unsigned* b, unsigned* e); // retail 82452E40: destroy range (XL_U_cRefPtr.cpp)

// retail 82453A98 - PROVISIONAL name: vector<RefPtr>::reserve(n) (8-byte elements; begin/end/capacity at +4/+8/+0xC).
void XL_cStatistics_VectorReserve_82453A98(int* pThis, unsigned nCount)
{
    if (nCount > 0x1fffffff)
    {
        sub_8239E900();
        return;
    }
    int nOldSize = 0;
    unsigned nCap;
    if (pThis[1] == 0)
        nCap = 0;
    else
        nCap = (unsigned)(pThis[3] - pThis[1]) >> 3;
    if (nCap < nCount)
    {
        int pNew = (int)cAllocator_Allocate_82452238(pThis, nCount);
        int pSrc = pThis[1];
        int pEnd = pThis[2];
        if (pEnd != pSrc)
        {
            int* pDst = (int*)(pNew + 4);
            do
            {
                if (pDst != (int*)4)
                {
                    *pDst = 0;
                    pDst[-1] = 0x820ACE24; // vtable of the ref-counted element
                    int pObj = *(int*)(pSrc + 4);
                    if (pObj == 0)
                    {
                        *pDst = 0;
                    }
                    else
                    {
                        *pDst = pObj;
                        *(int*)(pObj + 4) = *(int*)(pObj + 4) + 1;
                    }
                }
                pSrc += 8;
                pDst += 2;
            } while (pEnd != pSrc);
        }
        pSrc = pThis[1];
        if (pSrc != 0)
        {
            nOldSize = (pThis[2] - pSrc) >> 3;
            CallVirt0Range((int)pThis, (unsigned*)pSrc, (unsigned*)pThis[2]);
            if (pThis[1] != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pThis[1], Fun_Runtime::eMemCtorType_None);
                block.Deallocate();
            }
        }
        pThis[1] = pNew;
        pThis[3] = (int)(nCount << 3) + pNew;
        pThis[2] = nOldSize * 8 + pNew;
    }
}

extern unsigned* sub_8259D630(unsigned nCount, int nUnused, int nMemType); // allocates nCount 4-byte elements

// retail 824533A0 - PROVISIONAL name: vector<unsigned>::reserve(n) (4-byte elements; begin/end/capacity at +4/+8/+0xC).
void XL_cStatistics_VectorReserve4_824533A0(int* pThis, unsigned nCount)
{
    if (nCount > 0x3fffffff)
    {
        sub_8239E900();
        return;
    }
    unsigned nCap = 0;
    if (pThis[1] != 0)
        nCap = (unsigned)(pThis[3] - pThis[1]) >> 2;
    if (nCap < nCount)
    {
        unsigned* pNew = sub_8259D630(nCount, 0, 0x40);
        unsigned* pEnd = (unsigned*)pThis[2];
        unsigned* pDst = pNew;
        for (unsigned* pSrc = (unsigned*)pThis[1]; pEnd != pSrc; ++pSrc)
        {
            if (pDst)
                *pDst = *pSrc;
            ++pDst;
        }
        int nOldSize;
        if (pThis[1] == 0)
        {
            nOldSize = 0;
        }
        else
        {
            nOldSize = (pThis[2] - pThis[1]) >> 2;
            Fun_Runtime::cMemoryBlock block((void*)pThis[1], Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
        pThis[1] = (int)pNew;
        pThis[3] = (int)(nCount << 2) + (int)pNew;
        pThis[2] = (int)(pNew + nOldSize);
    }
}

// retail 8245AFD0 - PROVISIONAL name: uninitialized copy of the 0xB0-byte virtual-base objects in [pFirst, pLast)
// to pDest (same element as XL_cStatistics_UninitFill176_82452C68).
void XL_cStatistics_UninitCopy176_8245AFD0(char* pFirst, char* pLast, char* pDest)
{
    if (pFirst != pLast)
    {
        int nDelta = (int)pFirst - (int)pDest;
        do
        {
            if (pDest)
            {
                int* pObj = (int*)pDest;
                pObj[0] = 0x820ACBD8;
                pObj[0x2a] = 0x820E5958;
                pObj[0x2b] = 0;
                *(int*)(pDest + *(int*)(pObj[0] + 4)) = 0x820ACBD4;
                memcpy(pDest + 4, pDest + nDelta + 4, 0xa4);
            }
            pDest += 0xb0;
        } while (pDest + nDelta != pLast);
    }
}

extern char LinearHelper_827407D0(int* pFirst, int* pLast); // retail 827407D0: vector<bool> iterator inequality

// retail 8245B290 - PROVISIONAL name: vector<bool>::copy; copies bits from [pFirst, pLast) to the bit iterator pDest
// (iterators are {word pointer, bit index}) and returns the advanced destination iterator in pResult.
int* XL_cStatistics_BitCopy_8245B290(int* pResult, int* pFirst, int* pLast, int* pDest)
{
    char bMore = LinearHelper_827407D0(pFirst, pLast);
    while (bMore)
    {
        unsigned nBit = 1u << (pDest[1] & 0x3f);
        unsigned nWord = *(unsigned*)pDest[0];
        if ((1u << (pFirst[1] & 0x3f) & *(unsigned*)pFirst[0]) == 0)
            nBit = nWord & ~nBit;
        else
            nBit = nBit | nWord;
        *(unsigned*)pDest[0] = nBit;
        if ((unsigned)pDest[1] < 0x1f)
        {
            pDest[1] = pDest[1] + 1;
        }
        else
        {
            pDest[1] = 0;
            pDest[0] = pDest[0] + 4;
        }
        if ((unsigned)pFirst[1] < 0x1f)
        {
            pFirst[1] = pFirst[1] + 1;
        }
        else
        {
            pFirst[1] = 0;
            pFirst[0] = pFirst[0] + 4;
        }
        bMore = LinearHelper_827407D0(pFirst, pLast);
    }
    int nBitIndex = pDest[1];
    pResult[0] = pDest[0];
    pResult[1] = nBitIndex;
    return pResult;
}

// retail 8245B398 - PROVISIONAL name: vector<bool>::copy_backward; walks pLast and pDest backwards while pFirst != pLast.
int* XL_cStatistics_BitCopyBackward_8245B398(int* pResult, int* pFirst, int* pLast, int* pDest)
{
    char bMore = LinearHelper_827407D0(pFirst, pLast);
    while (bMore)
    {
        if (pLast[1] == 0)
        {
            pLast[1] = 0x1f;
            pLast[0] = pLast[0] - 4;
        }
        else
        {
            pLast[1] = pLast[1] - 1;
        }
        unsigned* pSrcWord = (unsigned*)pLast[0];
        unsigned nSrcBit = pLast[1];
        if (pDest[1] == 0)
        {
            pDest[1] = 0x1f;
            pDest[0] = pDest[0] - 4;
        }
        else
        {
            pDest[1] = pDest[1] - 1;
        }
        unsigned nWord = *(unsigned*)pDest[0];
        unsigned nBit = 1u << (pDest[1] & 0x3f);
        if ((1u << (nSrcBit & 0x3f) & *pSrcWord) == 0)
            nBit = nWord & ~nBit;
        else
            nBit = nBit | nWord;
        *(unsigned*)pDest[0] = nBit;
        bMore = LinearHelper_827407D0(pFirst, pLast);
    }
    int nBitIndex = pDest[1];
    pResult[0] = pDest[0];
    pResult[1] = nBitIndex;
    return pResult;
}

extern int* LinearHelper_8244DCD0(int* pResult, int* pTree, int* pHint, int* pValue); // retail 8244DCD0: map insert with hint

// retail 82447BB0 - PROVISIONAL name: map<unsigned, ...>::operator[]; lower_bound on the key, inserting a default
// element when it is absent. Returns the address of the mapped value (node + 0x10).
int* XL_cStatistics_MapIndex_82447BB0(int* pThis, unsigned* pKey)
{
    int* pEnd = (int*)pThis[1];
    int* pBound = pEnd;
    if (*(char*)(pEnd[1] + 0x19) == 0)
    {
        int* pCur = (int*)pEnd[1];
        int* pNext;
        do
        {
            if ((unsigned)pCur[3] < *pKey)
            {
                pNext = (int*)pCur[2];
            }
            else
            {
                pNext = (int*)pCur[0];
                pBound = pCur;
            }
            pCur = pNext;
        } while (*(char*)((int)pNext + 0x19) == 0);
    }
    if ((int*)pThis[1] == pBound || *pKey < (unsigned)pBound[3])
    {
        int aResult[2];
        int aKeyed[4]; // pair<key, default value>: key, vtable, null refptr
        aKeyed[0] = (int)*pKey;
        aKeyed[1] = 0x820ACE24;
        aKeyed[2] = 0;
        int* pInserted = LinearHelper_8244DCD0(aResult, pThis, pBound, aKeyed);
        pBound = (int*)pInserted[0];
        RefPtr_Release_8245B9B8((sRefPtr*)&aKeyed[1]);
        RefPtr_Release_8245B9B8((sRefPtr*)&aResult[0]);
    }
    return pBound + 4;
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
void sub_82448928(void* pVector, void* pEntry); // push_back (defined below)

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

extern int sub_82744570(); // retail 82744570: result of the pending enumeration (library wrapper)
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern void sub_8242A2E8(char* pThis);
extern void sub_8242A580(char* pThis);
extern void sub_8242A910(char* pThis, char* pRequest);
void XL_cStatistics_DequePushFront_82448AA0(int* pThis, int* pValue);

struct sRefPtr;
struct sStatDequeIter { void* m_pDeque; unsigned m_nPos; };
extern sRefPtr* RefPtr_AssignWeak_82459A38(sRefPtr* pThis, const sRefPtr* pOther);
extern void RefPtr_ReleaseWeak_8245B938(sRefPtr* pThis);
extern char Vtbl_820ACE50[];
void XL_cStatistics_DequePopFront_82448B88(int* pThis);
void XL_cStatistics_DequePushBack_82448C20(int* pThis, int* pValue);
extern void sub_8244E808(sStatDequeIter* pResult, void* pDeque, sStatDequeIter* pFirst, sStatDequeIter* pLast); // deque::erase(first, last)

// retail 82429CF0: PROVISIONAL name; queues a refresh request {type 0, key, weak ref}, trimming the queue to 32 entries
// and dropping any identical request already queued
void XL_cStatistics_QueueRefresh_82429CF0(char* pThis, unsigned __int64 nKey, sRefPtr* pRef)
{
    if (sub_82418938(sub_823C65A0()) != 2)
        return;
    while (*(unsigned*)(pThis + 0x1c) > 0x20)
        XL_cStatistics_DequePopFront_82448B88((int*)(pThis + 0xc));
    struct { int m_nType; int m_Unknown04; unsigned __int64 m_nKey; void* m_pVtbl; int m_pTarget; } request;
    request.m_nKey = nKey;
    request.m_pVtbl = Vtbl_820ACE50;
    request.m_pTarget = 0;
    request.m_nType = 0;
    RefPtr_AssignWeak_82459A38((sRefPtr*)&request.m_pVtbl, pRef);
    char* pQueue = pThis + 0xc;
    unsigned nPos = *(unsigned*)(pQueue + 0xc);
    unsigned nEnd = *(unsigned*)(pQueue + 0x10) + nPos;
    unsigned nMapSize = *(unsigned*)(pQueue + 8);
    char** pMap = *(char***)(pQueue + 4);
    while (nPos != nEnd)
    {
        unsigned nIndex = nPos;
        if (nMapSize <= nIndex)
            nIndex -= nMapSize;
        char* pElem = pMap[nIndex];
        if (*(int*)pElem == request.m_nType && *(unsigned __int64*)(pElem + 8) == nKey && *(int*)(pElem + 0x14) == request.m_pTarget)
        {
            sStatDequeIter first = { pQueue, nPos };
            sStatDequeIter last = { pQueue, nPos + 1 };
            sStatDequeIter result;
            sub_8244E808(&result, pQueue, &first, &last);
            break;
        }
        ++nPos;
    }
    XL_cStatistics_DequePushBack_82448C20((int*)pQueue, (int*)&request);
    request.m_pVtbl = Vtbl_820ACE50;
    RefPtr_ReleaseWeak_8245B938((sRefPtr*)&request.m_pVtbl);
}

// retail 82429E80: PROVISIONAL name; as XL_cStatistics_QueueRefresh_82429CF0 but for a type 1 request keyed by an int
void XL_cStatistics_QueueRefreshByPosition_82429E80(char* pThis, unsigned nKey, sRefPtr* pRef)
{
    if (sub_82418938(sub_823C65A0()) != 2)
        return;
    while (*(unsigned*)(pThis + 0x1c) > 0x20)
        XL_cStatistics_DequePopFront_82448B88((int*)(pThis + 0xc));
    struct { int m_nType; unsigned m_nKey; unsigned __int64 m_Unknown08; void* m_pVtbl; int m_pTarget; } request;
    request.m_nKey = nKey;
    request.m_pVtbl = Vtbl_820ACE50;
    request.m_pTarget = 0;
    request.m_nType = 1;
    RefPtr_AssignWeak_82459A38((sRefPtr*)&request.m_pVtbl, pRef);
    char* pQueue = pThis + 0xc;
    unsigned nPos = *(unsigned*)(pQueue + 0xc);
    unsigned nEnd = *(unsigned*)(pQueue + 0x10) + nPos;
    unsigned nMapSize = *(unsigned*)(pQueue + 8);
    char** pMap = *(char***)(pQueue + 4);
    while (nPos != nEnd)
    {
        unsigned nIndex = nPos;
        if (nMapSize <= nIndex)
            nIndex -= nMapSize;
        char* pElem = pMap[nIndex];
        if (*(int*)pElem == request.m_nType && *(unsigned*)(pElem + 4) == nKey && *(int*)(pElem + 0x14) == request.m_pTarget)
        {
            sStatDequeIter first = { pQueue, nPos };
            sStatDequeIter last = { pQueue, nPos + 1 };
            sStatDequeIter result;
            sub_8244E808(&result, pQueue, &first, &last);
            break;
        }
        ++nPos;
    }
    XL_cStatistics_DequePushBack_82448C20((int*)pQueue, (int*)&request);
    request.m_pVtbl = Vtbl_820ACE50;
    RefPtr_ReleaseWeak_8245B938((sRefPtr*)&request.m_pVtbl);
}

// retail 8242A8B0 (migrated from HandSmall18.cpp): PROVISIONAL name; fetches the pending result unless the task still
// reports 0x3E5 (overlapped I/O incomplete)
int XL_cStatistics_FetchResult_8242A8B0(char* pThis, int* pResult)
{
    if (*(int*)(pThis + 0x4c) == 0x3e5)
        return 0;
    *pResult = sub_82744570();
    return 1;
}

// retail 8242A018: PROVISIONAL name; state machine for the leaderboard read requests (state at +8)
void XL_cStatistics_ProcessRead_8242A018(char* pThis)
{
    if (g_bUnknown82DE293F)
        return;
    if (sub_82418938(sub_823C65A0()) != 2)
        return;
    int nResult;
    switch (*(unsigned*)(pThis + 8))
    {
    case 0:
        XL_cStatistics_NextRequest_8242A210(pThis);
        break;
    case 1:
        sub_8242A2E8(pThis);
        break;
    case 2:
        if (!XL_cStatistics_FetchResult_8242A8B0(pThis, &nResult))
            break;
        if (nResult != 0)
        {
            std::wstring name(cLocalisedString::GetString(*(unsigned int*)(*(char**)(pThis + 0x34) + 0x10)));
            sub_82299000(L"Unable to read stat for player %d in leaderboard \"%s\" - 0x%x",
                         *(unsigned __int64*)(pThis + 0x28), name.c_str(), nResult);
            XL_cStatistics_DequePushFront_82448AA0((int*)(pThis + 0xc), (int*)(pThis + 0x20));
        }
        else
            sub_8242A910(pThis, pThis + 0x30);
        *(int*)(pThis + 8) = 5;
        break;
    case 3:
        sub_8242A580(pThis);
        break;
    case 4:
        if (!XL_cStatistics_FetchResult_8242A8B0(pThis, &nResult))
            break;
        if (nResult != 0)
        {
            sub_82299000(L"Unable to read top stats - error 0x%x", nResult);
            XL_cStatistics_DequePushFront_82448AA0((int*)(pThis + 0xc), (int*)(pThis + 0x20));
        }
        else
        {
            sub_8242A910(pThis, pThis + 0x30);
            if (!CloseHandle(*(HANDLE*)(pThis + 0x48)))
                sub_82299000(L"Unable to close handle on stats enumerator");
        }
        *(int*)(pThis + 8) = 5;
        break;
    case 5:
    {
        LARGE_INTEGER nNow;
        QueryPerformanceCounter(&nNow);
        *(unsigned __int64*)(pThis + 0x68) = nNow.QuadPart;
        *(int*)(pThis + 8) = 6;
        break;
    }
    case 6:
        XL_cStatistics_CheckWait_8242A7C8(pThis);
        break;
    }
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
extern Fun_Runtime::cString sub_823CC520(int value, int nStringId);
extern float g_StatTimeScale_820722D0;

// retail 82428770 - PROVISIONAL name: formats a statistic value as text by display type (-1..7).
// bFlag selects between the two display tables (decorated vs plain).
Fun_Runtime::cString XL_cStatistics_FormatByType_82428770(unsigned __int64 value, int nType, bool bFlag)
{
    using Fun_Runtime::cString;
    int nId;
    if (bFlag)
    {
        switch (nType)
        {
        case 0: return sub_823CC520((int)value * 1000, 0x415);
        case 1:
        case 2: return sub_823CC520((int)value, 0x415);
        case 3: nId = 0x416; break;
        case 4:
        {
            float f = (float)(double)value * g_StatTimeScale_820722D0;
            return cString::Format(cLocalisedString::GetString(0x41B), (double)f);
        }
        case 5: nId = 0x417; break;
        case 6: nId = 0x418; break;
        default: nId = 0x412; break;
        }
    }
    else
    {
        switch (nType)
        {
        case 0: return sub_823CC520((int)value * 1000, 0x415);
        case 1:
        case 2: return sub_823CC520((int)value, 0x415);
        case 3: nId = 0x41F; break;
        case 4:
        {
            float f = (float)(double)value * g_StatTimeScale_820722D0;
            return cString::Format(cLocalisedString::GetString(0x424), (double)f);
        }
        case 5: nId = 0x420; break;
        case 6: nId = 0x421; break;
        default: nId = 0x412; break;
        }
    }
    return cString::Format(cLocalisedString::GetString(nId), (int)value);
}

// retail 82428948 - PROVISIONAL name: float-valued sibling of FormatByType (switch on nType + 1, i.e. -1..7).
Fun_Runtime::cString XL_cStatistics_FormatFloatByType_82428948(double value, int nType, bool bFlag)
{
    using Fun_Runtime::cString;
    int nId;
    if (!bFlag)
    {
        switch (nType + 1)
        {
        case 0:
        case 8: nId = 0x422; break;
        case 1: return sub_823CC520((int)(value * 1000.0), 0x415);
        case 2:
        case 3: return sub_823CC520((int)value, 0x415);
        case 4: nId = 0x424; break;
        case 5: return cString::Format(cLocalisedString::GetString(0x424), (double)(float)(value * 0.001f));
        case 6: nId = 0x425; break;
        case 7: nId = 0x426; break;
        default: nId = 0x422; break;
        }
    }
    else
    {
        switch (nType + 1)
        {
        case 0:
        case 8: nId = 0x419; break;
        case 1: return sub_823CC520((int)(value * 1000.0), 0x415);
        case 2:
        case 3: return sub_823CC520((int)value, 0x415);
        case 4: nId = 0x41B; break;
        case 5: return cString::Format(cLocalisedString::GetString(0x41B), (double)(float)(value * 0.001f));
        case 6: nId = 0x41C; break;
        case 7: nId = 0x41D; break;
        default: nId = 0x419; break;
        }
    }
    return cString::Format(cLocalisedString::GetString(nId), value);
}
extern sStatText sub_82435770(unsigned value);

// PROVISIONAL names: attribute accessors entered through a secondary base; the value sits just before it
Fun_Runtime::cString XL_cStatistics_FormatValue_82434A88(char* pBase, int nType, bool bFlag)
{
    return XL_cStatistics_FormatByType_82428770((__int64)*(int*)(pBase - 4), nType, bFlag);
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

extern void LinearHelper_8244E108(int* pDeque, int nCount); // retail 8244E108: deque grow map ("deque<T> too long")
extern void* cAllocator_Allocate_8244E3C0(void* pThis, unsigned n); // cAllocatorInstances.cpp
extern void LinearHelper_8244C078(void* pBlock, int nValue); // retail 8244C078: construct element

// retail 82448420 - PROVISIONAL name: deque::push_front. Layout: map at +4, map size at +8, first block at +0xC,
// element count at +0x10.
void XL_cStatistics_DequePushFront_82448420(int* pThis, int nValue)
{
    if ((unsigned)pThis[2] <= (unsigned)(pThis[4] + 1))
        LinearHelper_8244E108(pThis, 1);
    int nBlock = pThis[3];
    if (nBlock == 0)
        nBlock = pThis[2];
    nBlock = nBlock - 1;
    int nOffset = nBlock * 4;
    if (*(int*)(pThis[1] + nOffset) == 0)
        *(void**)(pThis[1] + nOffset) = cAllocator_Allocate_8244E3C0(pThis + 1, 1);
    void* pBlock = *(void**)(pThis[1] + nOffset);
    if (pBlock)
        LinearHelper_8244C078(pBlock, nValue);
    pThis[3] = nBlock;
    pThis[4] = pThis[4] + 1;
}

struct sRefPtr;       // XL_U_cRefPtr.cpp
struct sSharedRefPtr; // XL_U_cRefPtr.cpp
extern void RefPtr_ReleaseWeak_8245B938(sRefPtr* pThis);
extern void SharedRefPtr_Release_8245B890(sSharedRefPtr* pThis);
extern void* const g_vtbl_820ACB50[]; // retail 820ACB50: shared-ref vtable
extern void* const g_vtbl_820ACE50[]; // retail 820ACE50: weak-ref vtable

// retail 824484C0 - PROVISIONAL name: deque::pop_back for the 0x20-byte ref elements; resets the shared ref at +0x14
// and the weak ref at +8 of the last element, then shrinks the count (clearing the first-block index when empty).
void XL_cStatistics_DequePopBack_824484C0(int* pThis)
{
    if (pThis[4] != 0) {
        unsigned int nBlock = (unsigned int)(pThis[3] + pThis[4]) - 1;
        if ((unsigned int)pThis[2] <= nBlock)
            nBlock = nBlock - (unsigned int)pThis[2];
        char* pElem = *(char**)(nBlock * 4 + pThis[1]);
        *(void***)(pElem + 0x14) = (void**)g_vtbl_820ACB50;
        SharedRefPtr_Release_8245B890((sSharedRefPtr*)(pElem + 0x14));
        *(void***)(pElem + 8) = (void**)g_vtbl_820ACE50;
        RefPtr_ReleaseWeak_8245B938((sRefPtr*)(pElem + 8));
        int nCount = pThis[4] - 1;
        pThis[4] = nCount;
        if (nCount == 0)
            pThis[3] = 0;
    }
}

extern void LinearHelper_8244E928(int* pDeque, int nCount); // retail 8244E928: deque grow map ("deque<T> too long")
extern void* cAllocator_Allocate_82454A60(void* pThis, unsigned n); // cAllocatorInstances.cpp

extern void sub_8244AFA8(void* pVector, unsigned nCount);                          // vector::reserve
extern void sub_8244E508(void* pVector, void* pWhere, unsigned nCount, void* pVal); // vector::_Insert_n

// retail 82448928: vector<weak ref> push_back; elements are 8 bytes (vtable 820ACE50 + a target whose weak count at +8 is bumped). pVector[1..3] = begin/end/capacity-end.
void sub_82448928(void* pVector, void* pEntry)
{
    int* pThis = (int*)pVector;
    int nZero = 0;
    unsigned nSize = (pThis[1] == 0) ? 0 : (unsigned)(pThis[2] - pThis[1]) >> 3;
    unsigned nCap = (pThis[1] == 0) ? 0 : (unsigned)(pThis[3] - pThis[1]) >> 3;
    if (nSize == nCap)
    {
        unsigned nGrow = (pThis[1] == 0) ? 0 : (unsigned)(pThis[3] - pThis[1]) >> 3;
        sub_8244AFA8(pVector, (unsigned)(((float)nGrow + 1.0f) * 1.0f));
    }
    nSize = (pThis[1] == 0) ? 0 : (unsigned)(pThis[2] - pThis[1]) >> 3;
    nCap = (pThis[1] == 0) ? 0 : (unsigned)(pThis[3] - pThis[1]) >> 3;
    if (pThis[1] != 0 && nSize < nCap)
    {
        int* pDst = (int*)pThis[2];
        if (pDst)
        {
            pDst[1] = nZero;
            pDst[0] = (int)g_vtbl_820ACE50;
            int pTarget = ((int*)pEntry)[1];
            if (pTarget == 0)
            {
                pDst[1] = nZero;
                pThis[2] = (int)(pDst + 2);
                return;
            }
            pDst[1] = pTarget;
            *(int*)(pTarget + 8) = *(int*)(pTarget + 8) + 1;
        }
        pThis[2] = (int)(pDst + 2);
        return;
    }
    sub_8244E508(pVector, (void*)pThis[2], 1, pEntry);
}

// retail 82448AA0 - PROVISIONAL name: deque::push_front for 0x18-byte elements (16 raw bytes, a weak ref at +0x10 whose
// target at +0x14 gains a weak count).
void XL_cStatistics_DequePushFront_82448AA0(int* pThis, int* pValue)
{
    if ((unsigned)pThis[2] <= (unsigned)(pThis[4] + 1))
        LinearHelper_8244E928(pThis, 1);
    int nBlock = pThis[3];
    if (nBlock == 0)
        nBlock = pThis[2];
    nBlock = nBlock - 1;
    int nOffset = nBlock * 4;
    if (*(int*)(pThis[1] + nOffset) == 0)
        *(void**)(pThis[1] + nOffset) = cAllocator_Allocate_82454A60(pThis + 1, 1);
    int* pElem = *(int**)(pThis[1] + nOffset);
    if (pElem) {
        pElem[0] = pValue[0];
        pElem[1] = pValue[1];
        *(long long*)(pElem + 2) = *(long long*)(pValue + 2);
        pElem[4] = (int)g_vtbl_820ACE50;
        pElem[5] = 0;
        int pTarget = pValue[5];
        if (pTarget == 0) {
            pElem[5] = 0;
        } else {
            pElem[5] = pTarget;
            *(int*)(pTarget + 8) = *(int*)(pTarget + 8) + 1;
        }
    }
    pThis[3] = nBlock;
    pThis[4] = pThis[4] + 1;
}

// retail 82448B88 - PROVISIONAL name: deque::pop_front for the 0x18-byte elements; resets the weak ref at +0x10 of the
// first element, advances the first-block index (wrapping) and shrinks the count.
void XL_cStatistics_DequePopFront_82448B88(int* pThis)
{
    if (pThis[4] != 0) {
        char* pElem = *(char**)(pThis[3] * 4 + pThis[1]);
        *(void***)(pElem + 0x10) = (void**)g_vtbl_820ACE50;
        RefPtr_ReleaseWeak_8245B938((sRefPtr*)(pElem + 0x10));
        unsigned int nNext = (unsigned int)pThis[3] + 1;
        pThis[3] = (int)nNext;
        if ((unsigned int)pThis[2] <= nNext)
            pThis[3] = 0;
        int nCount = pThis[4] - 1;
        pThis[4] = nCount;
        if (nCount == 0)
            pThis[3] = 0;
    }
}

// retail 82448C20 - PROVISIONAL name: deque::push_back for the 0x18-byte elements (see XL_cStatistics_DequePushFront_82448AA0).
void XL_cStatistics_DequePushBack_82448C20(int* pThis, int* pValue)
{
    if ((unsigned)pThis[2] <= (unsigned)(pThis[4] + 1))
        LinearHelper_8244E928(pThis, 1);
    unsigned int nBlock = (unsigned int)(pThis[3] + pThis[4]);
    if ((unsigned int)pThis[2] <= nBlock)
        nBlock = nBlock - (unsigned int)pThis[2];
    int nOffset = (int)(nBlock * 4);
    if (*(int*)(pThis[1] + nOffset) == 0)
        *(void**)(pThis[1] + nOffset) = cAllocator_Allocate_82454A60(pThis + 1, 1);
    int* pElem = *(int**)(pThis[1] + nOffset);
    if (pElem) {
        pElem[0] = pValue[0];
        pElem[1] = pValue[1];
        *(long long*)(pElem + 2) = *(long long*)(pValue + 2);
        pElem[4] = (int)g_vtbl_820ACE50;
        pElem[5] = 0;
        int pTarget = pValue[5];
        if (pTarget == 0) {
            pElem[5] = 0;
        } else {
            pElem[5] = pTarget;
            *(int*)(pTarget + 8) = *(int*)(pTarget + 8) + 1;
        }
    }
    pThis[4] = pThis[4] + 1;
}

// retail 82448D20 - PROVISIONAL name: deque::pop_back for the 0x18-byte elements; resets the weak ref at +0x10.
void XL_cStatistics_DequePopBack_82448D20(int* pThis)
{
    if (pThis[4] != 0) {
        unsigned int nBlock = (unsigned int)(pThis[3] + pThis[4]) - 1;
        if ((unsigned int)pThis[2] <= nBlock)
            nBlock = nBlock - (unsigned int)pThis[2];
        char* pElem = *(char**)(nBlock * 4 + pThis[1]);
        *(void***)(pElem + 0x10) = (void**)g_vtbl_820ACE50;
        RefPtr_ReleaseWeak_8245B938((sRefPtr*)(pElem + 0x10));
        int nCount = pThis[4] - 1;
        pThis[4] = nCount;
        if (nCount == 0)
            pThis[3] = 0;
    }
}

extern int** LinearHelper_8244F1F0(void* pOut, int* pMap, int* pWhere, void* pPair); // retail 8244F1F0: map insert with hint

// retail 82449158 - PROVISIONAL name: map<unsigned, 8-byte value>::operator[]. Nodes: left +0, right +8, key +0x10,
// value +0x18, nil flag byte +0x21; the header node sits at pThis[1].
long long* XL_cStatistics_MapIndex_82449158(int* pThis, unsigned int* pKey)
{
    int* pHead = (int*)pThis[1];
    int* pBound = pHead;
    int* pNode = (int*)pHead[1];
    if (((char*)pNode)[0x21] == 0) {
        do {
            int* pNext;
            if ((unsigned int)pNode[4] < *pKey) {
                pNext = (int*)pNode[2];
            } else {
                pNext = (int*)pNode[0];
                pBound = pNode;
            }
            pNode = pNext;
        } while (((char*)pNode)[0x21] == 0);
    }
    if ((int*)pThis[1] == pBound || *pKey < (unsigned int)pBound[4]) {
        struct { unsigned int m_nKey; long long m_nValue; } pair;
        pair.m_nKey = *pKey;
        pair.m_nValue = 0;
        char aOut[16];
        int** ppResult = LinearHelper_8244F1F0(aOut, pThis, pBound, &pair);
        return (long long*)((char*)*ppResult + 0x18);
    }
    return (long long*)(pBound + 6);
}

extern int** LinearHelper_8244FD38(void* pOut, int* pMap, int* pWhere, void* pPair); // retail 8244FD38: map insert with hint
extern void* const g_vtbl_820ACE24[]; // retail 820ACE24: ref-pointer vtable

// retail 8244A368 - PROVISIONAL name: map<unsigned long long, RefPtr>::operator[]. Nodes: left +0, right +8, key +0x10,
// value +0x18, nil flag byte +0x21; the header node sits at pThis[1].
int* XL_cStatistics_MapIndex_8244A368(int* pThis, unsigned long long* pKey)
{
    int* pBound = (int*)pThis[1];
    int* pNode = (int*)pBound[1];
    if (((char*)pNode)[0x21] == 0) {
        do {
            int* pNext;
            if (*(unsigned long long*)(pNode + 4) < *pKey) {
                pNext = (int*)pNode[2];
            } else {
                pNext = (int*)pNode[0];
                pBound = pNode;
            }
            pNode = pNext;
        } while (((char*)pNode)[0x21] == 0);
    }
    if ((int*)pThis[1] == pBound || *pKey < *(unsigned long long*)(pBound + 4)) {
        struct { void* m_pVTable; void* m_pTarget; } tempRef;
        struct { unsigned long long m_nKey; void* m_pVTable; void* m_pTarget; } pair;
        tempRef.m_pTarget = 0;
        pair.m_pTarget = 0;
        pair.m_nKey = *pKey;
        pair.m_pVTable = (void*)g_vtbl_820ACE24;
        char aOut[16];
        int** ppResult = LinearHelper_8244FD38(aOut, pThis, pBound, &pair);
        pBound = *ppResult;
        pair.m_pVTable = (void*)g_vtbl_820ACE24;
        RefPtr_Release_8245B9B8((sRefPtr*)&pair.m_pVTable);
        tempRef.m_pVTable = (void*)g_vtbl_820ACE24;
        RefPtr_Release_8245B9B8((sRefPtr*)&tempRef);
    }
    return pBound + 6;
}

// Bytewise compare of two 0x24-byte keys (first differing byte decides); returns the signed difference.
static int CompareKey24(const unsigned char* pA, const unsigned char* pB)
{
    int nDiff;
    const unsigned char* pEnd = pA + 0x24;
    do {
        nDiff = (int)*pA - (int)*pB;
        if (nDiff != 0)
            break;
        pA++;
        pB++;
    } while (pA != pEnd);
    return nDiff;
}

// retail 8244AD38 - PROVISIONAL name: map::find for a 0x24-byte bytewise key (key at +0x18 of each node, at +8 of the
// search record). Writes the found node, or the header node when absent; nil flag byte at +0x61.
void XL_cStatistics_MapFind_8244AD38(int** pOut, int* pThis, int pKeyRec)
{
    int* pBound = (int*)pThis[1];
    int* pNode = (int*)pBound[1];
    if (((char*)pNode)[0x61] == 0) {
        do {
            if (CompareKey24((unsigned char*)(pNode + 6), (unsigned char*)(pKeyRec + 8)) < 0) {
                pNode = (int*)pNode[2];
            } else {
                pBound = pNode;
                pNode = (int*)pNode[0];
            }
        } while (((char*)pNode)[0x61] == 0);
    }
    if ((int*)pThis[1] != pBound) {
        if (CompareKey24((unsigned char*)(pKeyRec + 8), (unsigned char*)(pBound + 6)) >= 0) {
            *pOut = pBound;
            return;
        }
    }
    *pOut = (int*)pThis[1];
}

struct XL_StatPair { int first; int second; };
struct XL_StatEntry28 { long long q[5]; };
extern XL_StatPair sub_8245BBB8(int pFirst, int pLast);                              // std::_Unguarded_partition
extern void sub_8245CD18(int pFirst, int pLast, int nZero);                         // std::_Insertion_sort
extern void sub_8245D110(int pFirst, int nHole, int nCount, XL_StatEntry28 val);    // std::_Adjust_heap
extern void sub_8245CC38(int pFirst, int pLast);                                    // std::_Sort_heap

// retail 8245B4A0: std::_Sort (introsort) over the 0x28-byte stat entries.
void sub_8245B4A0(int pBegin, int pEnd, int nIdeal)
{
    int nCount = (pEnd - pBegin) / 0x28;
    while (nCount > 32)
    {
        if (nIdeal <= 0)
        {
            int nLen = (pEnd - pBegin) / 0x28;
            if (nLen > 1)
            {
                int nHole = nLen / 2;
                while (nHole > 0)
                {
                    int pVal = pBegin + nHole * 0x28 - 0x28;
                    --nHole;
                    sub_8245D110(pBegin, nHole, nLen, *(XL_StatEntry28*)pVal);
                }
            }
            sub_8245CC38(pBegin, pEnd);
            return;
        }
        XL_StatPair mid = sub_8245BBB8(pBegin, pEnd);
        nIdeal = nIdeal / 2 + nIdeal / 2 / 2;
        if ((mid.first - pBegin) / 0x28 < (pEnd - mid.second) / 0x28)
        {
            sub_8245B4A0(pBegin, mid.first, nIdeal);
            pBegin = mid.second;
        }
        else
        {
            sub_8245B4A0(mid.second, pEnd, nIdeal);
            pEnd = mid.first;
        }
        nCount = (pEnd - pBegin) / 0x28;
    }
    if (nCount > 1)
        sub_8245CD18(pBegin, pEnd, 0);
}

// retail 82433D08: sorts the 0x28-byte stat entries then assigns ranks
void XL_cStatistics_SortAndRank_82433D08(char* pThis)
{
    int nBytes = *(int*)(pThis + 0x28) - *(int*)(pThis + 0x24);
    int nCount = nBytes / 0x28;
    sub_8245B4A0(*(int*)(pThis + 0x24), *(int*)(pThis + 0x28), nCount);

    int nRank;
    if (*(int*)(pThis + 0x24) == 0) {
        nRank = 0;
    } else {
        nRank = (*(int*)(pThis + 0x28) - *(int*)(pThis + 0x24)) / 0x28;
    }
    int pCur = *(int*)(pThis + 0x28);
    nRank = nRank - 1;
    if (*(int*)(pThis + 0x24) != pCur) {
        do {
            int nSame = 0;
            if (*(int*)(pThis + 0x24) != pCur) {
                int pScan = pCur;
                do {
                    if (*(int*)(pCur - 0xC) != *(int*)(pScan - 0xC))
                        break;
                    *(int*)(pScan - 8) = nRank;
                    pScan = pScan - 0x28;
                    nSame = nSame + 1;
                } while (*(int*)(pThis + 0x24) != pScan);
            }
            if (nRank != 0)
                nRank = nRank - nSame;
            pCur = pCur - 0x28;
        } while (*(int*)(pThis + 0x24) != pCur);
    }
    *(int*)(pThis + 0x30) = 0;
}

// retail 82428450 - PROVISIONAL name: constructor of the Live::cUpdate-derived statistics request (0xE0+ bytes; called by 8242BDA0).
extern void sub_8243C318(void* pThis);                // Live::cUpdate::cUpdate
extern char Vtbl_820ACB64[];                          // retail 820ACB64
extern char Vtbl_820ACB6C[];                          // retail 820ACB6C
extern char Vtbl_820ACE50[];                          // retail 820ACE50
extern char Vtbl_820E5958[];                          // retail 820E5958 (shared with 82459DA8)
extern int g_n82DE2944;                               // retail 82DE2944: staggering counter, +4 per request, wraps after 100
void sub_82428450(int* pThis, int nParam2, int nParam3, int nParam4, unsigned char bParam5)
{
    sub_8243C318(pThis);
    pThis[2] = 0;
    pThis[1] = (int)Vtbl_820E5958;
    pThis[0] = (int)Vtbl_820ACB64;
    pThis[1] = (int)Vtbl_820ACB6C;
    pThis[9] = 0;
    pThis[10] = 0;
    pThis[11] = 0;
    *(unsigned char*)(pThis + 6) = 0;
    pThis[12] = 0;
    XL_cStatistics_MapConstruct_82447B10(pThis + 13);
    XL_cStatistics_MapConstruct_82448200(pThis + 16);
    XL_cStatistics_Construct_82447778(pThis + 19);
    pThis[0x22] = 0;
    long long nStagger = (long long)g_n82DE2944;
    g_n82DE2944 = g_n82DE2944 + 4;
    pThis[0x21] = (int)Vtbl_820ACE50;
    pThis[3] = nParam2;
    bool bWrap = 100 < g_n82DE2944;
    pThis[4] = nParam3;
    pThis[5] = nParam4;
    *(unsigned char*)(pThis + 0x20) = bParam5;
    pThis[0x1B] = 0;
    *(long long*)(pThis + 0x1C) = nStagger;
    *(long long*)(pThis + 0x1E) = nStagger;
    if (bWrap)
        g_n82DE2944 = 0;
}

// retail 824285C0 - PROVISIONAL name: returns the display string of the first type-2 column of the statistics request that has a bound
// formatter (virtual call through the formatter's virtual base, slot 0xC); an empty string when none.
std::wstring sub_824285C0(char* pThis, char* pRow)
{
    int nColumn = *(int*)(pThis + 0x24);
    int nBinding = *(int*)(*(int*)(pRow + 4) + 0xC);
    while (true)
    {
        if (*(int*)(pThis + 0x28) == nColumn)
            return std::wstring(L"");
        if (*(int*)(nColumn + 8) == 2 && *(int*)(nBinding + 4) != 0)
            break;
        nColumn += 0xC;
        nBinding += 8;
    }
    int nFormatter = *(int*)(nBinding + 4);
    char* pBase = (char*)(*(int*)(*(int*)(nFormatter + 4) + 4) + nFormatter + 4);
    typedef void (*tFormat)(void* pResult, void* pBase);
    std::wstring sResult;
    ((tFormat)(*(int**)pBase)[0xC / 4])(&sResult, pBase);
    return sResult;
}

extern char* sub_82458B88();                   // retail 82458B88 (singleton instance, list at +0x48/+0x4C)
extern char* sub_82459078();                   // retail 82459078 (singleton instance)
extern unsigned sub_82744B50(int nUser, void* pXuid); // retail 82744B50 (MapErrorCode / XUserGetXUID)
extern void sub_82299000(...);                 // retail 82299000 SaveGameSpew (stripped stub)
extern char g_aXuidErrStr_820AB1C8[];          // retail 820AB1C8
extern unsigned char g_b82DE2940;              // retail 82DE2940
extern void sub_824294E8(char* pStats);        // retail 824294E8
extern void sub_82429090(void* pResult, char* pStats, unsigned __int64 nXuid); // retail 82429090

// retail 82429748: PROVISIONAL name; per-frame leaderboard refresh (the XL_cStatistics object itself).
void XL_cStatistics_UpdateLeaderboards_82429748(char* pThis)
{
    if (sub_82418938(sub_823C65A0()) != 2)
        return;
    if (*(unsigned __int64*)(pThis + 0x70) == 0)
    {
        *(unsigned __int64*)(pThis + 0x70) = 900;
        sub_824294E8(pThis);
        if (g_b82DE2940 != 0 && *(unsigned*)(pThis + 0x3C) <= 0x10 && *(unsigned*)(sub_82459078() + 0x1C) <= 0x20)
        {
            char* pItem = *(char**)(sub_82458B88() + 0x48);
            if (*(char**)(sub_82458B88() + 0x4C) != pItem)
            {
                do
                {
                    int aRef[2];
                    sub_82429090(aRef, pThis, *(unsigned __int64*)(pItem + 6));
                    aRef[0] = 0x820ACE24;
                    RefPtr_Release_8245B9B8((sRefPtr*)aRef);
                    pItem += 0xD4;
                } while (*(char**)(sub_82458B88() + 0x4C) != pItem);
            }
            unsigned __int64 nXuid;
            unsigned nErr = sub_82744B50(*(int*)(sub_823C65A0() + 0x10), &nXuid);
            if (nErr != 0)
            {
                sub_82299000(g_aXuidErrStr_820AB1C8, nErr);
                nXuid = 0;
            }
            int aRef[2];
            sub_82429090(aRef, pThis, nXuid);
            aRef[0] = 0x820ACE24;
            RefPtr_Release_8245B9B8((sRefPtr*)aRef);
        }
    }
    else
        *(unsigned __int64*)(pThis + 0x70) -= 1;
    if (*(unsigned __int64*)(pThis + 0x78) == 0)
        sub_824298B0(pThis);
    else
        *(unsigned __int64*)(pThis + 0x78) -= 1;
}

extern void XL_cStatistics_DequePushFront_82448AA0(void* pDeque, void* pValue); // retail 82448AA0
extern int sub_82744D40(int hEnum, void* pBuffer, unsigned nSize, int nUnused); // retail 82744D40 (enumerator read)

// retail 8242A580: PROVISIONAL name; starts a top-stats read (enumerate by rank) for the request in pThis.
void XL_cStatistics_StartReadTop_8242A580(char* pThis)
{
    if (*(int*)(pThis + 0x3C) != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)*(int*)(pThis + 0x3C), (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        *(int*)(pThis + 0x3C) = 0;
    }
    int* pSpec = (int*)new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.cpp", 0x4FB) char[0x88];
    *(int**)(pThis + 0x3C) = pSpec;
    char* pColumns = *(char**)(pThis + 0x34);
    pSpec[0] = *(int*)(pColumns + 0xC);
    int nCount;
    if (*(int*)(pColumns + 0x24) == 0)
        nCount = 0;
    else
        nCount = (*(int*)(pColumns + 0x28) - *(int*)(pColumns + 0x24)) / 0xC;
    *(int*)(*(int*)(pThis + 0x3C) + 4) = nCount;
    unsigned short* pId = *(unsigned short**)(*(int*)(pThis + 0x34) + 0x24);
    if (*(unsigned short**)(*(int*)(pThis + 0x34) + 0x28) != pId)
    {
        int nOff = 8;
        do
        {
            unsigned short nValue = *pId;
            pId += 6;
            *(unsigned short*)(nOff + *(int*)(pThis + 0x3C)) = nValue;
            nOff += 2;
        } while (*(unsigned short**)(*(int*)(pThis + 0x34) + 0x28) != pId);
    }
    DWORD r = XUserCreateStatsEnumeratorByRank(0, *(DWORD*)(pThis + 0x24) + 1, 1, 1,
        *(PXUSER_STATS_SPEC*)(pThis + 0x3C), (DWORD*)(pThis + 0x44), (PHANDLE)(pThis + 0x48));
    if (r == 0)
    {
        if (*(int*)(pThis + 0x40) != 0)
        {
            Fun_Runtime::cMemoryBlock block((void*)*(int*)(pThis + 0x40), (Fun_Runtime::eMemCtorType)0);
            block.Deallocate();
            *(int*)(pThis + 0x40) = 0;
        }
        Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(*(unsigned*)(pThis + 0x44), 0x10, (eMemType)0x40, 0x53));
        if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
            block.AllocatePhysical();
        else
            block.Allocate();
        *(int*)(pThis + 0x40) = (int)((char*)block.MemoryUser() + 0x18);
        for (int i = 0; i < 7; ++i)
            *(int*)(pThis + 0x4C + i * 4) = 0;
        int e = sub_82744D40(*(int*)(pThis + 0x48), *(void**)(pThis + 0x40), *(unsigned*)(pThis + 0x44), 0);
        if (e == 0 || e == 0x3E5)
        {
            *(int*)(pThis + 8) = 4;
            return;
        }
    }
    XL_cStatistics_DequePushFront_82448AA0(pThis + 0xC, pThis + 0x20);
    *(int*)(pThis + 8) = 5;
}

// retail 8242A2E8: PROVISIONAL name; starts a single-player stat read (XUserReadStats) for the request in pThis.
void XL_cStatistics_StartReadPlayer_8242A2E8(char* pThis)
{
    if (*(int*)(pThis + 0x38) != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)*(int*)(pThis + 0x38), (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        *(int*)(pThis + 0x38) = 0;
    }
    __int64* pXuid = (__int64*)new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.cpp", 0x49F) char[8];
    *(__int64**)(pThis + 0x38) = pXuid;
    *pXuid = *(__int64*)(pThis + 0x28);
    if (*(int*)(pThis + 0x3C) != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)*(int*)(pThis + 0x3C), (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        *(int*)(pThis + 0x3C) = 0;
    }
    int* pSpec = (int*)new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStatistics.cpp", 0x4A5) char[0x88];
    *(int**)(pThis + 0x3C) = pSpec;
    char* pColumns = *(char**)(pThis + 0x34);
    pSpec[0] = *(int*)(pColumns + 0xC);
    int nCount;
    if (*(int*)(pColumns + 0x24) == 0)
        nCount = 0;
    else
        nCount = (*(int*)(pColumns + 0x28) - *(int*)(pColumns + 0x24)) / 0xC;
    *(int*)(*(int*)(pThis + 0x3C) + 4) = nCount;
    unsigned short* pId = *(unsigned short**)(*(int*)(pThis + 0x34) + 0x24);
    if (*(unsigned short**)(*(int*)(pThis + 0x34) + 0x28) != pId)
    {
        int nOff = 8;
        do
        {
            unsigned short nValue = *pId;
            pId += 6;
            *(unsigned short*)(nOff + *(int*)(pThis + 0x3C)) = nValue;
            nOff += 2;
        } while (*(unsigned short**)(*(int*)(pThis + 0x34) + 0x28) != pId);
    }
    for (int i = 0; i < 7; ++i)
        *(int*)(pThis + 0x4C + i * 4) = 0;
    unsigned* pSize = (unsigned*)(pThis + 0x44);
    *pSize = 8;
    DWORD r;
    for (;;)
    {
        if (*(int*)(pThis + 0x40) != 0)
        {
            Fun_Runtime::cMemoryBlock block((void*)*(int*)(pThis + 0x40), (Fun_Runtime::eMemCtorType)0);
            block.Deallocate();
        }
        Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(*pSize, 0x10, (eMemType)0x40, 0x53));
        if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
            block.AllocatePhysical();
        else
            block.Allocate();
        unsigned nPrev = *pSize;
        *(int*)(pThis + 0x40) = (int)((char*)block.MemoryUser() + 0x18);
        r = XUserReadStats(0, 1, *(const XUID**)(pThis + 0x38), 1, *(PXUSER_STATS_SPEC*)(pThis + 0x3C), (DWORD*)pSize,
            (PXUSER_STATS_READ_RESULTS)((char*)block.MemoryUser() + 0x18), (PXOVERLAPPED)(pThis + 0x4C));
        if (r == 0)
            break;
        if (r != 0x7A)
            break;
        if (*pSize <= nPrev)
            *pSize = *pSize << 1;
    }
    if (r == 0 || r == 0x3E5)
        *(int*)(pThis + 8) = 2;
    else
    {
        XL_cStatistics_DequePushFront_82448AA0(pThis + 0xC, pThis + 0x20);
        *(int*)(pThis + 8) = 5;
    }
}

// retail 8242FCE8 / 8242FA40 (PROVISIONAL names): constructors of the two statistics request objects built by
// retail 8242FF00 (vtables 820ACB90 and 820ACB88): an XUID, a selector, a weak ref and the query values.
extern char Vtbl_820ACB88[];
extern char Vtbl_820ACB90[];

void* XL_cStatistics_RankQuery_Ctor_8242FCE8(char* pThis, unsigned __int64 nXuid, int nKind, const sRefPtr* pRef,
                                             int nArg0, int nArg1, int nArg2)
{
    *(int*)(pThis + 4) = 0;
    *(char**)(pThis + 0xC) = Vtbl_820ACE50;
    *(int*)(pThis + 0x10) = 0;
    *(unsigned __int64*)(pThis + 0x28) = nXuid;
    *(char**)pThis = Vtbl_820ACB90;
    *(int*)(pThis + 0x30) = nKind;
    RefPtr_AssignWeak_82459A38((sRefPtr*)(pThis + 0xC), pRef);
    *(int*)(pThis + 0x14) = nArg0;
    *(int*)(pThis + 0x1C) = nArg1;
    *(int*)(pThis + 0x24) = nArg2;
    pThis[0x18] = 1;
    pThis[0x20] = 1;
    return pThis;
}

void* XL_cStatistics_Query_Ctor_8242FA40(char* pThis, unsigned __int64 nXuid, int nKind, const sRefPtr* pRef,
                                         int nArg0, int nArg1, int nArg2)
{
    *(int*)(pThis + 4) = 0;
    *(char**)(pThis + 0xC) = Vtbl_820ACE50;
    *(int*)(pThis + 0x10) = 0;
    *(unsigned __int64*)(pThis + 0x28) = nXuid;
    *(char**)pThis = Vtbl_820ACB88;
    *(int*)(pThis + 0x30) = nKind;
    RefPtr_AssignWeak_82459A38((sRefPtr*)(pThis + 0xC), pRef);
    *(int*)(pThis + 0x14) = nArg0;
    *(int*)(pThis + 0x18) = nArg1;
    *(int*)(pThis + 0x20) = nArg2;
    pThis[0x1C] = 1;
    pThis[0x1D] = 1;
    return pThis;
}
