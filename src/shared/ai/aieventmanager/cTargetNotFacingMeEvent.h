// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_NOT_FACING_ME, posted by cAiTargetInfo::UpdateTargetFacingMeInfo 821EE618 with the target info as source when its target turned away from its owner.
// Size 0x40 (no fields); vtable 82081D50 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETNOTFACINGMEEVENT_H
#define CTARGETNOTFACINGMEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetNotFacingMeEvent : public cAIEvent
{
public:
    __forceinline cTargetNotFacingMeEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_NOT_FACING_ME, pSource) {}

    // +0x04 retail 821EBE00 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD6C8 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETNOTFACINGMEEVENT_H
