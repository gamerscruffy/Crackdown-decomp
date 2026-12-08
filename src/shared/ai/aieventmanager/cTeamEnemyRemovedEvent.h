// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_ENEMY_REMOVED, posted by cTeam::RemoveEnemy 8216EEE0 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B65C overrides only RetScriptTypeRegistration (+0x04) beyond cTeamEntityEvent.
#ifndef CTEAMENEMYREMOVEDEVENT_H
#define CTEAMENEMYREMOVEDEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"

class cTeamEnemyRemovedEvent : public cTeamEntityEvent
{
public:
    __forceinline cTeamEnemyRemovedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cTeamEntityEvent(AIE_TEAM_ENEMY_REMOVED, pTeam, pEntity) {}

    // +0x04 retail 8216A948 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB19C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMENEMYREMOVEDEVENT_H
