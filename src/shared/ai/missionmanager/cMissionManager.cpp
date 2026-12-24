// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cMissionManager.cpp (part; PROVISIONAL raw layout)
#include "fundamental/cClass.h"
#include "ai/missionmanager/cBaseMission.h"
#include <string.h>

extern const char g_sMissionInfoName_8207CAA8[]; // PROVISIONAL
extern char Vtbl_82084150[]; // PROVISIONAL: cMissionManager sub-interface at +0x80
extern char Vtbl_820840FC[]; // PROVISIONAL: cMissionManager primary vtable
extern char Vtbl_82083DFC[]; // PROVISIONAL: cRegisteredClass interface at +0x14
extern char Vtbl_82084134[]; // PROVISIONAL: interface at +0x1C
extern char Vtbl_82083E20[]; // cMissionSaveIF default vtable at +0x24
extern char* sub_8220D210(char* pThis); // retail 8220D210 (constructs the 0x4C10-byte mission table)

// Concrete stand-in so the base constructor can run on raw storage.
struct sMissionMgrBase : public cBaseMission
{
    sMissionMgrBase() : cBaseMission(0, g_sMissionInfoName_8207CAA8) {}
    virtual void IF2Slot4() {}
    virtual void IF2Slot5() {}
};

struct sMissionMgrPair { int nId; int nValue; }; // layout of the stack pair passed to 821399A0
extern void sub_821399A0(void* pResult, void* pMap, const sMissionMgrPair* pPair); // retail 821399A0 (see XUIFE)

extern char* g_pMissionManager_82DE23C8;
extern char* g_p82DE3FB4;
extern float g_fMissionDefault_82BADDD8;
extern char g_aMissionTable_82D33620[0x68];
extern int g_aMissionCounts_82D33614[3];
extern int g_aMissionState_82D33600[5];

// retail 822024E8: cMissionManager constructor (class name from the source path).
char* AI_cMissionManager_Ctor_822024E8(char* pThis)
{
    new(pThis) sMissionMgrBase();
    char* pSub80 = pThis + 0x80;
    *(char**)pSub80 = Vtbl_82084150;
    *(char**)pThis = Vtbl_820840FC;
    *(char**)(pThis + 0x14) = Vtbl_82083DFC;
    *(char**)(pThis + 0x1C) = Vtbl_82084134;
    *(char**)(pThis + 0x24) = Vtbl_82083E20;
    *(int*)(pThis + 0x88) = 0;
    *(int*)(pThis + 0x8C) = 0;
    g_pMissionManager_82DE23C8 = pThis;
    *(int*)(pThis + 0x90) = 0;
    char* pTable = (char*)new((eMemType)0x26, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\missionmanager\\cMissionManager.cpp", 0x5C) char[0x4C10];
    *(char**)(pThis + 0x164) = pTable ? sub_8220D210(pTable) : 0;
    float* pF = (float*)(pThis + 0x94);
    for (int i = 0; i < 0x1A; i++)
    {
        pF[0] = g_fMissionDefault_82BADDD8;
        pF[1] = g_fMissionDefault_82BADDD8;
        pF += 2;
    }
    memset(g_aMissionTable_82D33620, 0, 0x68);
    g_aMissionCounts_82D33614[0] = 0;
    g_aMissionCounts_82D33614[1] = 0;
    g_aMissionCounts_82D33614[2] = 0;
    char aResult[8];
    sMissionMgrPair pair;
    pair.nId = 8;
    pair.nValue = (int)(pThis + 0x24);
    sub_821399A0(aResult, g_p82DE3FB4 + 0xC, &pair);
    pair.nId = 9;
    pair.nValue = (int)pSub80;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x18, &pair);
    pair.nId = 9;
    pair.nValue = (int)pSub80;
    sub_821399A0(aResult, g_p82DE3FB4 + 0x24, &pair);
    for (int i = 0; i < 5; i++)
        g_aMissionState_82D33600[i] = 0;
    if (*(int*)(pThis + 0x1C + 4) != 1)
    {
        char* pIF = pThis + 0x1C;
        if (*(int*)(pIF + 4) != 0)
            ((void(*)(char*))(*(void***)pIF)[3])(pIF);
        *(int*)(pIF + 4) = 1;
        ((void(*)(char*))(*(void***)pIF)[2])(pIF);
    }
    return pThis;
}

// retail 822029B0 (PROVISIONAL name): removes pMission from the manager's mission list (+0x88 begin / +0x8C end) if present.
void AI_cMissionManager_Unknown822029B0(cBaseMission* pMission)
{
    char* pMgr = g_pMissionManager_82DE23C8;
    cBaseMission** pIt = *(cBaseMission***)(pMgr + 0x88);
    while (*(cBaseMission***)(pMgr + 0x8C) != pIt && *pIt != pMission)
        ++pIt;
    if (*(cBaseMission***)(pMgr + 0x8C) != pIt)
    {
        int nCount = (*(int*)(pMgr + 0x8C) - (int)(pIt + 1)) >> 2;
        if (nCount > 0)
            memmove_s(pIt, nCount * 4, pIt + 1, nCount * 4);
        *(int*)(pMgr + 0x8C) -= 4;
    }
}
