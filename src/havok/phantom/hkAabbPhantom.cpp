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
