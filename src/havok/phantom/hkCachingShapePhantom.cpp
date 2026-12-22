// hkCachingShapePhantom (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "CachngPhantm")
#include "../hkStatisticsCollector.h"

extern void hkPhantom_CalcContentStatistics_8298D028(char* pThis, char* pColl);

// retail 8298F650: phantom statistics, the agent-pair array ("AgentPtr", 8-byte entries) and each entry's agent
void hkCachingShapePhantom_CalcContentStatistics_8298F650(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "CachngPhantm", 2, pThis);
    hkPhantom_CalcContentStatistics_8298D028(pThis, pColl);
    if ((*(unsigned*)(pThis + 0x128) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "AgentPtr", 8, *(int*)(pThis + 0x120), *(int*)(pThis + 0x124) << 3, *(unsigned*)(pThis + 0x128) << 3);
    for (int i = 0; i < *(int*)(pThis + 0x124); ++i)
        hkStatCollector_AddChildObject(pColl, "Agent", 8, *(int*)(i * 8 + *(int*)(pThis + 0x120)));
    hkStatCollector_EndObject(pColl);
}
