// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_DISAPPEARED, posted by cAiTargetCharacterInfo::UpdateTargetVisibilityInfo 821F51B0 with the target info as source
// when its target went out of view. Size 0x40 (no fields); vtable 82081D08 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETDISAPPEAREDEVENT_H
#define CTARGETDISAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetDisappearedEvent : public cAIEvent
{
public:
    __forceinline cTargetDisappearedEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_DISAPPEARED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // PROVISIONAL name, declared only
};

#endif // CTARGETDISAPPEAREDEVENT_H
