// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_MEMBER_REMOVED, posted by cTeam::RemoveEntity 8216D500 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B60C overrides only RetScriptTypeRegistration (+0x04) beyond cTeamEntityEvent.
#ifndef CTEAMMEMBERREMOVEDEVENT_H
#define CTEAMMEMBERREMOVEDEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"

class cTeamMemberRemovedEvent : public cTeamEntityEvent
{
public:
    __forceinline cTeamMemberRemovedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cTeamEntityEvent(AIE_TEAM_MEMBER_REMOVED, pTeam, pEntity) {}

    // +0x04 retail 8216A928 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB154 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMMEMBERREMOVEDEVENT_H
