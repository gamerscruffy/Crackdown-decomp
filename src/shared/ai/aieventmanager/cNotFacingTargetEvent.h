// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_NOT_FACING_TARGET, posted by cAiTargetInfo::UpdateFacingTargetInfo 821EE740 with the target info as source when its owner turned away from the target.
// Size 0x40 (no fields); vtable 82081E04 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CNOTFACINGTARGETEVENT_H
#define CNOTFACINGTARGETEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cNotFacingTargetEvent : public cAIEvent
{
public:
    __forceinline cNotFacingTargetEvent(cScriptHost* pSource) : cAIEvent(AIE_NOT_FACING_TARGET, pSource) {}

    // +0x04 retail 821EBE50 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD77C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CNOTFACINGTARGETEVENT_H
