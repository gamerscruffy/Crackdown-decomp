// hkBvTreeShape (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "BvTreeShape")
#include "../hkStatisticsCollector.h"

// retail 82979960: reports the child shape collection at +0x0C
void hkBvTreeShape_CalcContentStatistics_82979960(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "BvTreeShape", 1, pThis);
    hkStatCollector_AddChildObject(pColl, "Collection", 1, *(int*)(pThis + 0xC));
    hkStatCollector_EndObject(pColl);
}
