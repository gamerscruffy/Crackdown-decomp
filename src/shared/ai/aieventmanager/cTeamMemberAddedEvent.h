// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TEAM_MEMBER_ADDED, posted by cTeam::AddEntity 8216D2E8 with the team as source and the entity in m_pEntity. Size 0x50;
// vtable 8207B5E8 overrides only RetScriptTypeRegistration (+0x04) beyond cTeamEntityEvent.
#ifndef CTEAMMEMBERADDEDEVENT_H
#define CTEAMMEMBERADDEDEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"

class cTeamMemberAddedEvent : public cTeamEntityEvent
{
public:
    __forceinline cTeamMemberAddedEvent(cScriptHost* pTeam, cGameBase* pEntity) : cTeamEntityEvent(AIE_TEAM_MEMBER_ADDED, pTeam, pEntity) {}

    // +0x04 retail 8216A918 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB130 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTEAMMEMBERADDEDEVENT_H
