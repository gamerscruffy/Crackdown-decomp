// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_ENEMY_ADDED, posted by cTeam::AddEnemyWithPosition 8216EA30 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B638 overrides only RetScriptTypeRegistration (+0x04) beyond cTeamEntityEvent.
#ifndef CTEAMENEMYADDEDEVENT_H
#define CTEAMENEMYADDEDEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"

class cTeamEnemyAddedEvent : public cTeamEntityEvent
{
public:
    __forceinline cTeamEnemyAddedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cTeamEntityEvent(AIE_TEAM_ENEMY_ADDED, pTeam, pEntity) {}

    // +0x04 retail 8216A938 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB178 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMENEMYADDEDEVENT_H
