// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_ENEMY_STATUS_CHANGED, posted by cEnemyInfo 8216AD88/8216B380 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B6C8 overrides only RetScriptTypeRegistration (+0x04) beyond cTeamEntityEvent.
#ifndef CTEAMENEMYSTATUSCHANGEDEVENT_H
#define CTEAMENEMYSTATUSCHANGEDEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"

class cTeamEnemyStatusChangedEvent : public cTeamEntityEvent
{
public:
    __forceinline cTeamEnemyStatusChangedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cTeamEntityEvent(AIE_TEAM_ENEMY_STATUS_CHANGED, pTeam, pEntity) {}

    // +0x04 retail 8216A978 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB208 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMENEMYSTATUSCHANGEDEVENT_H
