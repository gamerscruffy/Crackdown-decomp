// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_FACING_TARGET, posted by cAiTargetInfo::UpdateFacingTargetInfo 821EE740 with the target info as source when its owner turned to face the target.
// Size 0x40 (no fields); vtable 82081DE0 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CFACINGTARGETEVENT_H
#define CFACINGTARGETEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cFacingTargetEvent : public cAIEvent
{
public:
    __forceinline cFacingTargetEvent(cScriptHost* pSource) : cAIEvent(AIE_FACING_TARGET, pSource) {}

    // +0x04 retail 821EBE40 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD758 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CFACINGTARGETEVENT_H
