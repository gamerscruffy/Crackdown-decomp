// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_MEMBER_REMOVED, posted by cTeam::RemoveEntity 8216D500 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B60C overrides RetScriptTypeRegistration (+0x04) and HasSource (+0x1C).
// m_pEntity is a member of this class, not of a common base: retail stores the final vtable before linking it
// (deleting destructor 82484658 and HasSource 82140458 are identical bodies shared by all the team entity events).
#ifndef CTEAMMEMBERREMOVEDEVENT_H
#define CTEAMMEMBERREMOVEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cTeamMemberRemovedEvent : public cAIEvent
{
public:
    __forceinline cTeamMemberRemovedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cAIEvent(AIE_TEAM_MEMBER_REMOVED, pTeam), m_pEntity(pEntity) {}

    // +0x04 retail 8216A928 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 82140458 (no .pdata, shared): needs the entity as well as the source.
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // retail 82BAB154 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
};

#endif // CTEAMMEMBERREMOVEDEVENT_H
