// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_DELETED, posted by cAiTargetInfo::UpdateLastKnownTargetInfo 821EE1A0 with the target info as source when its target was deleted. Size 0x40
// (no fields); vtable 82081D98 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETDELETEDEVENT_H
#define CTARGETDELETEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetDeletedEvent : public cAIEvent
{
public:
    __forceinline cTargetDeletedEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_DELETED, pSource) {}

    // +0x04 retail 821EBE20 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD710 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETDELETEDEVENT_H
