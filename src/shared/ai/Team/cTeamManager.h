// z:\rtw\depts\prog\libraries\shared\ai\Team\cTeamManager.h (part; path from the retail assert string)
// cTeamManager: owns every cTeam. Bases from the constructor 82171058: cScriptHost at +0x00 (vtables 8207C580 /
// 8207C2F0) and Network::cNetRoleObject at +0x20 (vtable 8207C598). cAiManager (821459B8) creates the one instance,
// which the constructor stores in ms_pInstance. Its script library (exposure 82170E10: CreateTeam, DestroyTeam,
// DeleteTeams, RetTeamWithName, IsEntityMemberOfAnyTeam, RetNumTeams) is static functions on that instance.
#ifndef AI_CTEAMMANAGER_H
#define AI_CTEAMMANAGER_H

#include "script/cScriptHost.h"
#include "network/cNetRoleObject.h"
#include "fundamental/Memory.h"
#include <list>

class cTeam;
class cGameBase;

class cTeamManager : public cScriptHost, public Network::cNetRoleObject
{
public:
    typedef std::list<cTeam*, Fun_Runtime::cAllocator<cTeam*, eMem_AI> > cTeamList;

    cTeamManager();          // retail 82171058
    virtual ~cTeamManager(); // inlined into the deleting destructor 82171130

    // +0x04 retail 821426E8 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // cNetRoleObject +0x0C retail 82171698 (no .pdata): bumps the net counter at +0x4A and adds the team count to
    // the double at +0x38. The slot's name comes from Burn's order and may not fit CD1.
    virtual void OnEnterNetRoleSimulated(Network::etNetRole ePrevNetRole);

    // retail 82171288, script "CreateTeam": new team, appended to the list.
    static cTeam* CreateTeam(const char* pName, int nTeamSide, bool bDestroyWhenEmpty, int nSideIndex);
    // retail 821711F0, script "DeleteTeams": deletes every team and empties the list.
    static void DeleteTeams();
    // retail 82171310, script "DestroyTeam": deletes pTeam and drops it from the list (nothing when not listed).
    static void DestroyTeam(cTeam* pTeam);
    // retail 82171410, script "RetTeamWithName": first listed team whose name matches, else 0.
    static cTeam* RetTeamWithName(const char* pName);
    // retail 821714D0, PROVISIONAL name: tail-calls vtable slot 0x1C8 of this.
    void Unknown821714D0();
    // retail 821714E0, PROVISIONAL name: RemoveEnemy(pEntity) on every team that lists it as an enemy
    // (callers 821544E8 and the AgencyCharacter interesting-object type 824F5010).
    static void RemoveEnemyFromAllTeams(cGameBase* pEntity);
    // retail 82171570, PROVISIONAL name: per-frame step from the AI manager update 821472F8. Deletes and unlists
    // teams flagged by Destroy(); for every other team updates each enemy info and clears cTeam::m_bUnknownBE.
    static void Update();
    // retail 821426F8 (no .pdata), script "RetNumTeams".
    static int RetNumTeams() { return ms_pInstance->m_Teams.size(); }

    // retail 82BAB274 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
    static cTeamManager* ms_pInstance; // retail 82DE238C

    cTeamList m_Teams; // +0x78 PROVISIONAL name
};

#endif // AI_CTEAMMANAGER_H
