// hkSimpleShapePhantom (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "SimplePhantm")
#include "../hkStatisticsCollector.h"

extern void hkPhantom_CalcContentStatistics_8298D028(char* pThis, char* pColl);

// retail 829878A8: phantom statistics plus the overlapping-pair array ("OverlapPtr")
void hkSimpleShapePhantom_CalcContentStatistics_829878A8(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "SimplePhantm", 2, pThis);
    hkPhantom_CalcContentStatistics_8298D028(pThis, pColl);
    if ((*(unsigned*)(pThis + 0x128) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "OverlapPtr", 8, *(int*)(pThis + 0x120), *(int*)(pThis + 0x124) << 2, *(unsigned*)(pThis + 0x128) << 2);
    hkStatCollector_EndObject(pColl);
}

class cThreadPool;
extern int sub_8247EC08(void* pThis, void* pEntity);                                   // retail 8247EC08
extern void sub_8294EB50(void* pArray, int nElementSize);                              // retail 8294EB50 (hkArray grow by one element)
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_82986BF8(void* pThis);                                                 // retail 82986BF8 (shape phantom base destructor body)

// retail 82987820 (PROVISIONAL name): appends pItem to the "OverlapPtr" array (+0x120) unless it is null-headed or
// sub_8247EC08 already reports it present.
void hkSimpleShapePhantom_AddOverlapping_82987820(char* pThis, int* pItem)
{
    if (*pItem == 0)
        return;
    if (sub_8247EC08(pThis, pItem) != 0)
        return;
    char* pArray = pThis + 0x120;
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 4);
    int nSize = *(int*)(pArray + 4);
    *(int**)(*(char**)pArray + nSize * 4) = pItem;
    *(int*)(pArray + 4) = nSize + 1;
}

// retail 82987960 (PROVISIONAL name): destructor body; releases the "OverlapPtr" array (+0x120) when empty, then runs the
// base destructor body.
void hkSimpleShapePhantom_DtorBody_82987960(char* pThis)
{
    if (*(int*)(pThis + 0x124) == 0)
    {
        char* pArray = pThis + 0x120;
        unsigned int nCap = *(unsigned int*)(pArray + 8);
        if ((nCap & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << 2, 0x14);
        nCap = *(unsigned int*)(pArray + 8);
        *(int*)pArray = 0;
        *(int*)(pArray + 4) = 0;
        *(unsigned int*)(pArray + 8) = (nCap & 0x40000000) | 0x80000000;
    }
    sub_82986BF8(pThis);
}
