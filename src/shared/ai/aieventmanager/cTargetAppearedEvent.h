// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_APPEARED, posted by cAiTargetCharacterInfo::UpdateTargetVisibilityInfo 821F51B0 with the target info as source
// when its target came into view. Size 0x40 (no fields); vtable 82081CE4 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETAPPEAREDEVENT_H
#define CTARGETAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetAppearedEvent : public cAIEvent
{
public:
    __forceinline cTargetAppearedEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_APPEARED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // PROVISIONAL name, declared only
};

#endif // CTARGETAPPEAREDEVENT_H
