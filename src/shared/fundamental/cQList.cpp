// z:\rtw\depts\prog\libraries\shared\fundamental\cQList.h inlines (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_820A1900[];
extern char Glob_820ADE98[];

// retail 8246D828: PROVISIONAL name; constructor allocating a 1000-node pool block with a free-pointer table
int* cQList_Ctor_8246D828(int* pThis)
{
    pThis[3] = 0;
    pThis[0] = (int)Glob_820A1900;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
    int* pBlock = (int*)new ((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\fundamental\\cQList.h", 0x84) char[0x3EA0];
    int* pResult = 0;
    if (pBlock != 0)
    {
        pBlock[2] = 0;
        pBlock[3] = 0;
        pBlock[4] = 0;
        pBlock[7] = 0;
        pBlock[5] = (int)(pBlock + 8);
        pBlock[0] = (int)Glob_820ADE98;
        pBlock[6] = (int)((char*)pBlock + 0xFC0);
        pBlock[1] = 0x3E8;
        int* pTable = pBlock + 8;
        char* pNode = (char*)pBlock + 0xFC0;
        int n = 0x3E8;
        do
        {
            *pTable = (int)pNode;
            --n;
            pNode += 0xC;
            ++pTable;
        } while (n != 0);
        pResult = pBlock;
    }
    pThis[1] = (int)pResult;
    pResult[7] = (int)pThis; // ORIGINAL BUG: no null check on a failed allocation
    return pThis;
}

// cQList constructor with its node pool (NodeSize x Count nodes behind a free-pointer table).
#define CQLIST_CTOR(NAME, TYPE, BYTES, VTBL, NODESOFFSET, COUNT, NODESIZE)                                     \
    extern char Glob_##VTBL[];                                                                                  \
    int* NAME(int* pThis)                                                                                       \
    {                                                                                                           \
        pThis[3] = 0;                                                                                           \
        pThis[0] = (int)Glob_820A1900;                                                                          \
        pThis[2] = 0;                                                                                           \
        pThis[4] = 0;                                                                                           \
        pThis[1] = 0;                                                                                           \
        int* pBlock = (int*)new ((eMemType)TYPE, "z:\\rtw\\depts\\prog\\libraries\\shared\\fundamental\\cQList.h", 0x84) char[BYTES]; \
        int* pResult = 0;                                                                                       \
        if (pBlock != 0)                                                                                        \
        {                                                                                                       \
            pBlock[2] = 0;                                                                                      \
            pBlock[3] = 0;                                                                                      \
            pBlock[4] = 0;                                                                                      \
            pBlock[7] = 0;                                                                                      \
            pBlock[5] = (int)(pBlock + 8);                                                                      \
            pBlock[0] = (int)Glob_##VTBL;                                                                       \
            pBlock[6] = (int)((char*)pBlock + NODESOFFSET);                                                     \
            pBlock[1] = COUNT;                                                                                  \
            int* pTable = pBlock + 8;                                                                           \
            char* pNode = (char*)pBlock + NODESOFFSET;                                                          \
            int n = COUNT;                                                                                      \
            do                                                                                                  \
            {                                                                                                   \
                *pTable = (int)pNode;                                                                           \
                --n;                                                                                            \
                pNode += NODESIZE;                                                                              \
                ++pTable;                                                                                       \
            } while (n != 0);                                                                                   \
            pResult = pBlock;                                                                                   \
        }                                                                                                       \
        pThis[1] = (int)pResult;                                                                                \
        pResult[7] = (int)pThis; /* ORIGINAL BUG: no null check on a failed allocation */                       \
        return pThis;                                                                                           \
    }

// PROVISIONAL names (element types unidentified).
CQLIST_CTOR(cQList_Ctor_82549EB0, 0, 0x5F0, 820C7438, 0x120, 0x3D, 0x14)      // retail 82549EB0
CQLIST_CTOR(cQList_Ctor_82370218, 0, 0x154C0, 8209DD18, 0x340, 0xC8, 0x1B0)   // retail 82370218

extern void sub_8236BF88(void* pThis); // retail 8236BF88

// retail 82370D08 - PROVISIONAL name: returns a node to the pool's free ring (ring index at +0x10, table at +0x14, capacity at +0x4, free count at +0x8).
void cQListPool_Free_82370D08(int* pPool, int* pNode)
{
    sub_8236BF88(pNode + 4);
    ((int*)pPool[5])[pPool[4]] = (int)pNode;
    int nIndex = pPool[4] + 1;
    int nCount = pPool[2] - 1;
    pPool[4] = nIndex;
    pPool[2] = nCount;
    if ((unsigned)nIndex >= (unsigned)pPool[1])
        pPool[4] = 0;
}

// retail 823702F0 - PROVISIONAL name: pooled-list destructor (vtable 820A1900) like PooledList_Dtor_8246D8F8, returning nodes through 82370D08 and deleting the owned pool.
void cQList_DtorOwned_823702F0(int* pThis)
{
    pThis[0] = (int)Glob_820A1900;
    if (pThis[1] != 0)
    {
        int* pNode = (int*)pThis[2];
        while (pNode != 0)
        {
            int* pNext = (int*)pNode[1];
            cQListPool_Free_82370D08((int*)pThis[1], pNode);
            pNode = pNext;
        }
        pThis[4] = 0;
        pThis[3] = 0;
        pThis[2] = 0;
        *(int*)(pThis[1] + 0x1C) = 0;
    }
    int* pPool = (int*)pThis[1];
    if (pPool != 0)
    {
        ((void(*)(int*, int))((int*)*pPool)[0])(pPool, 1);
        pThis[1] = 0;
    }
    pThis[3] = 0;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
}

extern void sub_8236BC38(void* pThis); // retail 8236BC38

// retail 82370390 - PROVISIONAL name: takes a node from the pool's free ring, constructs its payload (node + 0x10), links it at the list head (head +8, tail +0xC, count +0x10;
// node +0 = prev, +4 = next) and returns the payload, or 0 when the pool is exhausted.
int* cQList_PushFront_82370390(int* pThis)
{
    int* pPool = (int*)pThis[1];
    int* pNode = 0;
    if (pPool[2] < pPool[1])
    {
        int* pTake = (int*)((int*)pPool[5])[pPool[3]];
        if (pTake != 0)
        {
            sub_8236BC38(pTake + 4);
            pNode = pTake;
        }
        ((int*)pPool[5])[pPool[3]] = 0;
        int nIndex = pPool[3] + 1;
        pPool[3] = nIndex;
        if ((unsigned)nIndex >= (unsigned)pPool[1])
            pPool[3] = 0;
        pPool[2] = pPool[2] + 1;
    }
    if (pNode == 0)
        return 0;
    if (pThis[2] == 0)
    {
        pThis[2] = (int)pNode;
        pNode[0] = 0;
        ((int*)pThis[2])[1] = 0;
        pThis[3] = pThis[2];
    }
    else
    {
        pNode[0] = 0;
        pNode[1] = pThis[2];
        *(int**)pThis[2] = pNode;
        pThis[2] = (int)pNode;
    }
    pThis[4] = pThis[4] + 1;
    return pNode + 4;
}

extern void sub_8236AE88(void* pList); // retail 8236AE88

// retail 82248F30 - PROVISIONAL name: cQList destructor body (vtable 820A1900): frees the pool block via 8236AE88, clears the pool's back-pointer and resets the list members
void cQList_Dtor_82248F30(int* pThis)
{
    pThis[0] = (int)Glob_820A1900;
    if (pThis[1] != 0)
    {
        sub_8236AE88(pThis);
        *(int*)(pThis[1] + 0x1C) = 0;
    }
    pThis[3] = 0;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
}
