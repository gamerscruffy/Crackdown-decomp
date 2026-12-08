// PROVISIONAL class name and file. Common base of the eight team events that carry an entity
// (AIE_TEAM_MEMBER_ADDED .. AIE_TEAM_ENEMY_DIED, vtables 8207B5E8 .. 8207B6EC, 0x24 apart). Every one of those
// vtables shares the deleting destructor 82484658 and the HasSource override 82140458, so they derive from one
// class. Size 0x50.
#ifndef CTEAMENTITYEVENT_H
#define CTEAMENTITYEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "gameobjectmanager/cGameBase.h"

class cTeamEntityEvent : public cAIEvent
{
public:
    __forceinline cTeamEntityEvent(int nType, cScriptHost* pTeam, cGameBase* pEntity) : cAIEvent(nType, pTeam), m_pEntity(pEntity) {}

    // +0x1C retail 82140458 (no .pdata): needs the entity as well as the source.
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
};

#endif // CTEAMENTITYEVENT_H
