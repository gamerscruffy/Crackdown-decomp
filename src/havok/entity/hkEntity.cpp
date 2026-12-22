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
