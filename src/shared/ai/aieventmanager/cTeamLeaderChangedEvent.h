// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_LEADER_CHANGED, posted by cTeam::SetLeader 8216E910 with the team as source. Size 0x40 (no fields);
// vtable 8207B710 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTEAMLEADERCHANGEDEVENT_H
#define CTEAMLEADERCHANGEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTeamLeaderChangedEvent : public cAIEvent
{
public:
    __forceinline cTeamLeaderChangedEvent(cScriptHost* pTeam) : cAIEvent(AIE_TEAM_LEADER_CHANGED, pTeam) {}

    // +0x04 retail 8216A998 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB250 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMLEADERCHANGEDEVENT_H
