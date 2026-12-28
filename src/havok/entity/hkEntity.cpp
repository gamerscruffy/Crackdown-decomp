// hkEntity (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "Entity")
#include "../hkStatisticsCollector.h"

extern void hkWorldObject_CalcContentStatistics_82987CB0(char* pThis, char* pColl);

static void hkEntity_AddListenerArray(char* pThis, char* pColl, const char* pName, int off)
{
    if ((*(unsigned*)(pThis + off + 8) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, pName, 4, *(int*)(pThis + off), *(int*)(pThis + off + 4) << 2, *(unsigned*)(pThis + off + 8) << 2);
}

// retail 8298B390: world-object statistics, motion (+0x50), deactivator (+0x64) and three listener arrays
void hkEntity_CalcContentStatistics_8298B390(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "Entity", 2, pThis);
    hkWorldObject_CalcContentStatistics_82987CB0(pThis, pColl);
    hkStatCollector_AddChildObject(pColl, "Motion", 4, *(int*)(pThis + 0x50));
    hkStatCollector_AddChildObject(pColl, "Deactivator", 4, *(int*)(pThis + 0x64));
    hkEntity_AddListenerArray(pThis, pColl, "CollisionListnr", 0x94);
    hkEntity_AddListenerArray(pThis, pColl, "ActLstnrPtrs", 0xA0);
    hkEntity_AddListenerArray(pThis, pColl, "ListenerPtrs.", 0xAC);
    hkStatCollector_EndObject(pColl);
}

// retail 8298B300 (PROVISIONAL name; the array at +0xA0/+0xA4 is the "ActLstnrPtrs" listener array of the statistics above): finds pListener in the array and nulls its slot (the slot is not removed)
// ORIGINAL BUG: when pListener is not in the array the index is -1 and the store goes to element [-1] of the array
void sub_8298B300(char* pThis, void* pListener)
{
    int nIdx = 0;
    while (nIdx < *(int*)(pThis + 0xA4))
    {
        if (*(void**)(*(char**)(pThis + 0xA0) + nIdx * 4) == pListener)
            goto found;
        nIdx++;
    }
    nIdx = -1;
found:
    *(void**)(*(char**)(pThis + 0xA0) + nIdx * 4) = 0;
}

// retail 8298B348 (PROVISIONAL name; the array at +0x94/+0x98 is the "CollisionListnr" listener array of the statistics above): finds pListener in the array and nulls its slot (the slot is not removed)
// ORIGINAL BUG: when pListener is not in the array the index is -1 and the store goes to element [-1] of the array
void sub_8298B348(char* pThis, void* pListener)
{
    int nIdx = 0;
    while (nIdx < *(int*)(pThis + 0x98))
    {
        if (*(void**)(*(char**)(pThis + 0x94) + nIdx * 4) == pListener)
            goto found;
        nIdx++;
    }
    nIdx = -1;
found:
    *(void**)(*(char**)(pThis + 0x94) + nIdx * 4) = 0;
}

extern void sub_8294EB50(void* pArray, int nElementSize); // retail 8294EB50 (hkArray grow by one element)

// retail 8298B508 (PROVISIONAL name): adds a listener to the listener-pointer array (+0xAC, "ListenerPtrs."): reuses the
// first null slot if there is one, otherwise appends.
void hkEntity_AddListener_8298B508(char* pThis, void* pListener)
{
    char* pArray = pThis + 0xAC;
    int nSize = *(int*)(pArray + 4);
    int iFree = 0;
    while (iFree < nSize)
    {
        if ((*(void***)pArray)[iFree] == 0)
            goto found;
        iFree++;
    }
    iFree = -1;
found:
    if (iFree >= 0)
    {
        (*(void***)pArray)[iFree] = pListener;
        return;
    }
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 4);
    (*(void***)pArray)[*(int*)(pArray + 4)] = pListener;
    *(int*)(pArray + 4) = *(int*)(pArray + 4) + 1;
}

// retail 8298B5C8 (PROVISIONAL name): same as 8298B508 for the listener array at +0xA0.
void hkEntity_AddListener_8298B5C8(char* pThis, void* pListener)
{
    char* pArray = pThis + 0xA0;
    int nSize = *(int*)(pArray + 4);
    int iFree = 0;
    while (iFree < nSize)
    {
        if ((*(void***)pArray)[iFree] == 0)
            goto found;
        iFree++;
    }
    iFree = -1;
found:
    if (iFree >= 0)
    {
        (*(void***)pArray)[iFree] = pListener;
        return;
    }
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 4);
    (*(void***)pArray)[*(int*)(pArray + 4)] = pListener;
    *(int*)(pArray + 4) = *(int*)(pArray + 4) + 1;
}

// retail 8298B688 (PROVISIONAL name): same as 8298B508 for the collision-listener array at +0x94.
void hkEntity_AddCollisionListener_8298B688(char* pThis, void* pListener)
{
    char* pArray = pThis + 0x94;
    int nSize = *(int*)(pArray + 4);
    int iFree = 0;
    while (iFree < nSize)
    {
        if ((*(void***)pArray)[iFree] == 0)
            goto found;
        iFree++;
    }
    iFree = -1;
found:
    if (iFree >= 0)
    {
        (*(void***)pArray)[iFree] = pListener;
        return;
    }
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 4);
    (*(void***)pArray)[*(int*)(pArray + 4)] = pListener;
    *(int*)(pArray + 4) = *(int*)(pArray + 4) + 1;
}
