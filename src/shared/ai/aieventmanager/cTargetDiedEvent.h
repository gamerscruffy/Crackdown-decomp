// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_DIED, posted by cAiTargetInfo::UpdateLastKnownTargetInfo 821EE1A0 with the target info as source when its target died. Size 0x40
// (no fields); vtable 82081D74 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETDIEDEVENT_H
#define CTARGETDIEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetDiedEvent : public cAIEvent
{
public:
    __forceinline cTargetDiedEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_DIED, pSource) {}

    // +0x04 retail 821EBE10 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD6EC PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETDIEDEVENT_H
