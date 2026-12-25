// hkBvTreeAgent (Havok 4.x): content statistics (PROVISIONAL name from behaviour: string "BvTreeAgt3")
#include "../hkStatisticsCollector.h"

extern void sub_829AE2F0(char* pSectorArray, char* pColl);   // walks the agent-sector stream ("Sector")

// retail 82967BA8
void hkBvTreeAgent_CalcContentStatistics_82967BA8(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "BvTreeAgt3", 8, pThis);
    if ((*(unsigned*)(pThis + 0x38) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "SectorPtrs", 8, *(int*)(pThis + 0x30), *(int*)(pThis + 0x34) << 2, *(unsigned*)(pThis + 0x38) << 2);
    sub_829AE2F0(pThis + 0x30, pColl);
}

// retail 82963C70 (string "BvTreeAgt"): array of 12-byte entries whose +8 member is a child agent.
// ORIGINAL BUG: no endObject call after beginObject (as retail).
void hkBvTreeAgent_CalcContentStatistics_82963C70(char* pThis, char* pColl)
{
    hkStatCollector_BeginObject(pColl, "BvTreeAgt", 8, pThis);
    if ((*(unsigned*)(pThis + 0x14) & 0x80000000) == 0)
        hkStatCollector_AddArray(pColl, "AgentPtrs", 8, *(int*)(pThis + 0xC), *(unsigned*)(pThis + 0x10) * 0xC, (*(unsigned*)(pThis + 0x14) & 0x3fffffff) * 0xC);
    char* pEntry = *(char**)(pThis + 0xC);
    char* pEnd = pEntry + *(int*)(pThis + 0x10) * 0xC;
    for (; pEntry != pEnd; pEntry += 0xC)
    {
        if (*(int*)(pEntry + 8) != 0)
            hkStatCollector_AddChildObject(pColl, "Agent", 8, *(int*)(pEntry + 8));
    }
}

class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern char Vtbl_820492E4[]; // "BvTreeAgt3" agent vtable (PROVISIONAL)
extern char Vtbl_820E5958[]; // base vtable

// retail 82967C50 (PROVISIONAL name; class of 82967BA8, "BvTreeAgt3"): destructor body; installs the vtable, frees the
// "SectorPtrs" array (+0x30) if owned (without checking its size), then resets the vtable to the base.
void hkBvTreeAgent_DtorBody_82967C50(char* pThis)
{
    *(char**)pThis = Vtbl_820492E4;
    unsigned int nCap = *(unsigned int*)(pThis + 0x38);
    if ((nCap & 0x80000000) == 0)
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCap << 2, 0x14);
    *(char**)pThis = Vtbl_820E5958;
}
