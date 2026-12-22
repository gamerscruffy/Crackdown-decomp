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
