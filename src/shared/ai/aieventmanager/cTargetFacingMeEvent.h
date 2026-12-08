// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_FACING_ME, posted by cAiTargetInfo::UpdateTargetFacingMeInfo 821EE618 with the target info as source when its target turned to face its owner.
// Size 0x40 (no fields); vtable 82081D2C overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETFACINGMEEVENT_H
#define CTARGETFACINGMEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetFacingMeEvent : public cAIEvent
{
public:
    __forceinline cTargetFacingMeEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_FACING_ME, pSource) {}

    // +0x04 retail 821EBDF0 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD6A4 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETFACINGMEEVENT_H
