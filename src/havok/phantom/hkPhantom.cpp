// hkPhantom (Havok 4.x): content statistics (PROVISIONAL names from behaviour: strings "OvrlapLisPtr"/"PhantmLisPtr")
#include "../hkStatisticsCollector.h"

extern void sub_82987CB0(char* pThis, char* pColl);   // hkWorldObject::calcContentStatistics (Shape/CollAgtPtr/Properties)

// retail 8298D028: base statistics plus the overlap-listener and phantom-listener arrays
void hkPhantom_CalcContentStatistics_8298D028(char* pThis, char* pColl)
{
    sub_82987CB0(pThis, pColl);
    if ((*(unsigned*)(pThis + 0x58) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "OvrlapLisPtr", 4, *(int*)(pThis + 0x50), *(int*)(pThis + 0x54) << 2, *(unsigned*)(pThis + 0x58) << 2);
    if ((*(unsigned*)(pThis + 0x64) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "PhantmLisPtr", 4, *(int*)(pThis + 0x5C), *(int*)(pThis + 0x60) << 2, *(unsigned*)(pThis + 0x64) << 2);
}

class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)

// retail 8298D0D8 (PROVISIONAL name): destructor body; releases the overlap-listener array (+0x50) and the phantom-listener
// array (+0x5C) when they are empty.
void hkPhantom_DtorBody_8298D0D8(char* pThis)
{
    if (*(int*)(pThis + 0x54) == 0)
    {
        char* pArray = pThis + 0x50;
        unsigned int nCap = *(unsigned int*)(pArray + 8);
        if ((nCap & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << 2, 0x14);
        nCap = *(unsigned int*)(pArray + 8);
        *(int*)pArray = 0;
        *(unsigned int*)(pArray + 8) = (nCap & 0x40000000) | 0x80000000;
        *(int*)(pArray + 4) = 0;
    }
    if (*(int*)(pThis + 0x60) == 0)
    {
        char* pArray = pThis + 0x5C;
        unsigned int nCap = *(unsigned int*)(pArray + 8);
        if ((nCap & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << 2, 0x14);
        nCap = *(unsigned int*)(pArray + 8);
        *(int*)pArray = 0;
        *(unsigned int*)(pArray + 8) = (nCap & 0x40000000) | 0x80000000;
        *(int*)(pArray + 4) = 0;
    }
}
