// hkWorldObject (Havok 4.x): content statistics (PROVISIONAL name from behaviour: strings "Shape"/"CollAgtPtr"/"Properties")
#include "../hkStatisticsCollector.h"

// retail 82987CB0: the collidable's shape (+0x14), collision-agent array and property array
void hkWorldObject_CalcContentStatistics_82987CB0(char* pThis, char* pColl)
{
    hkStatCollector_AddChildObject(pColl, "Shape", 1, *(int*)(pThis + 0x14));
    if ((*(unsigned*)(pThis + 0x40) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "CollAgtPtr", 8, *(int*)(pThis + 0x38), *(int*)(pThis + 0x3C) << 3, *(unsigned*)(pThis + 0x40) << 3);
    if ((*(unsigned*)(pThis + 0x4C) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "Properties", 4, *(int*)(pThis + 0x44), *(int*)(pThis + 0x48) << 4, *(unsigned*)(pThis + 0x4C) << 4);
}
