// hkAabbPhantom (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "AabbPhantom")
#include "../hkStatisticsCollector.h"

extern void hkPhantom_CalcContentStatistics_8298D028(char* pThis, char* pColl);

// retail 829885E8: phantom statistics plus the overlapping-collidable array ("OvrlpCollPtr")
void hkAabbPhantom_CalcContentStatistics_829885E8(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "AabbPhantom", 2, pThis);
    hkPhantom_CalcContentStatistics_8298D028(pThis, pColl);
    if ((*(unsigned*)(pThis + 0x98) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "OvrlpCollPtr", 8, *(int*)(pThis + 0x90), *(int*)(pThis + 0x94) << 2, *(unsigned*)(pThis + 0x98) << 2);
    hkStatCollector_EndObject(pColl);
}

class cThreadPool;
extern int sub_8247EC08(void* pThis, void* pEntity);                                   // retail 8247EC08
extern void sub_8294EB50(void* pArray, int nElementSize);                              // retail 8294EB50 (hkArray grow by one element)
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_8298D0D8(void* pThis);                                                 // retail 8298D0D8 (hkPhantom destructor body)

// retail 82988568 (PROVISIONAL name): appends pItem to the "OvrlpCollPtr" array (+0x90) unless sub_8247EC08 already
// reports it present.
void hkAabbPhantom_AddOverlapping_82988568(char* pThis, int* pItem)
{
    if (sub_8247EC08(pThis, pItem) != 0)
        return;
    char* pArray = pThis + 0x90;
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 4);
    *(int**)(*(char**)pArray + *(int*)(pArray + 4) * 4) = pItem;
    *(int*)(pArray + 4) = *(int*)(pArray + 4) + 1;
}

// retail 829886A0 (PROVISIONAL name): destructor body; releases the "OvrlpCollPtr" array (+0x90) when empty, then runs
// the hkPhantom destructor body.
void hkAabbPhantom_DtorBody_829886A0(char* pThis)
{
    if (*(int*)(pThis + 0x94) == 0)
    {
        char* pArray = pThis + 0x90;
        unsigned int nCap = *(unsigned int*)(pArray + 8);
        if ((nCap & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << 2, 0x14);
        nCap = *(unsigned int*)(pArray + 8);
        *(int*)pArray = 0;
        *(int*)(pArray + 4) = 0;
        *(unsigned int*)(pArray + 8) = (nCap & 0x40000000) | 0x80000000;
    }
    sub_8298D0D8(pThis);
}
