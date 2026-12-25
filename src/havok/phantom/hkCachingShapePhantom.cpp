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

class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_82986BF8(void* pThis);                                                 // retail 82986BF8 (shape phantom base destructor body)

// retail 8298F740 (PROVISIONAL name): destructor body; releases the "AgentPtr" array (+0x120, 8-byte entries) when
// empty, then runs the base destructor body.
void hkCachingShapePhantom_DtorBody_8298F740(char* pThis)
{
    if (*(int*)(pThis + 0x124) == 0)
    {
        char* pArray = pThis + 0x120;
        unsigned int nCap = *(unsigned int*)(pArray + 8);
        if ((nCap & 0x80000000) == 0)
            sub_8294E7F0(t_pThreadPool, *(void**)pArray, nCap << 3, 0x14);
        nCap = *(unsigned int*)(pArray + 8);
        *(int*)pArray = 0;
        *(int*)(pArray + 4) = 0;
        *(unsigned int*)(pArray + 8) = (nCap & 0x40000000) | 0x80000000;
    }
    sub_82986BF8(pThis);
}
