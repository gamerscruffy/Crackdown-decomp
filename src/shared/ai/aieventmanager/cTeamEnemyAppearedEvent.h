// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_ENEMY_APPEARED, posted by cEnemyInfo 8216B518 with the team as source and the entity in m_pEntity. Size 0x50; vtable 8207B680
// overrides RetScriptTypeRegistration (+0x04) and HasSource (+0x1C, shared body 82140458). Only the vtable address is evidenced.
#ifndef CTEAMENEMYAPPEAREDEVENT_H
#define CTEAMENEMYAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cTeamEnemyAppearedEvent : public cAIEvent
{
public:
    __forceinline cTeamEnemyAppearedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cAIEvent(AIE_TEAM_ENEMY_APPEARED, pTeam), m_pEntity(pEntity) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
};

#endif // CTEAMENEMYAPPEAREDEVENT_H
