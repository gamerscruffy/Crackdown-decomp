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
