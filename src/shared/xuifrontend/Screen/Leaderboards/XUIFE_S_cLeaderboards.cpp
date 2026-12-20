// leaderboards screen helpers (raw-offset pass; owner class name unknown, evidence: "leaderboards"/"timeTrial" strings in caller 8265C1F0)
#include "fundamental/cString.h"

extern void* sub_823C4580(void* pArg);
extern void* Glob_82DE27E4;

// retail 8265C178: PROVISIONAL name; display name of the current local player, or a placeholder
Fun_Runtime::cString XUIFE_S_Leaderboards_PlayerName_8265C178()
{
    char* pObj = (char*)sub_823C4580(Glob_82DE27E4);
    if (pObj == 0)
        return Fun_Runtime::cString(L"<unknown player>");
    void* pSub = pObj + 0x20;
    const char* pName = ((const char* (*)(void*))(*(void***)pSub)[4])(pSub);
    return Fun_Runtime::cString(pName);
}
