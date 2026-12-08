// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_OBJECT_TARGET_LOST, posted by cAiTargetInfo::UpdateObjectTargetInfo 821EE988 with the target info as source when its owner can no longer pick the target up.
// Size 0x40 (no fields); vtable 82081EB8 overrides only RetScriptTypeRegistration (+0x04).
#ifndef COBJECTTARGETLOSTEVENT_H
#define COBJECTTARGETLOSTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cObjectTargetLostEvent : public cAIEvent
{
public:
    __forceinline cObjectTargetLostEvent(cScriptHost* pSource) : cAIEvent(AIE_OBJECT_TARGET_LOST, pSource) {}

    // +0x04 retail 821EBFF0 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD830 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // COBJECTTARGETLOSTEVENT_H
