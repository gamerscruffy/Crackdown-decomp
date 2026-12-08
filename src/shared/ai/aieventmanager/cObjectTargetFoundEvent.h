// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_OBJECT_TARGET_FOUND, posted by cAiTargetInfo::UpdateObjectTargetInfo 821EE988 with the target info as source when its owner became able to pick the target up.
// Size 0x40 (no fields); vtable 82081E94 overrides only RetScriptTypeRegistration (+0x04).
#ifndef COBJECTTARGETFOUNDEVENT_H
#define COBJECTTARGETFOUNDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cObjectTargetFoundEvent : public cAIEvent
{
public:
    __forceinline cObjectTargetFoundEvent(cScriptHost* pSource) : cAIEvent(AIE_OBJECT_TARGET_FOUND, pSource) {}

    // +0x04 retail 821EBFE0 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD80C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // COBJECTTARGETFOUNDEVENT_H
