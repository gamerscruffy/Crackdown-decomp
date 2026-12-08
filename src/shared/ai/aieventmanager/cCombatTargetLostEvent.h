// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_COMBAT_TARGET_LOST, posted by cAiTargetInfo::UpdateCombatTargetInfo 821EE860 with the target info as source when its owner can no longer close-attack the target.
// Size 0x40 (no fields); vtable 82081F00 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CCOMBATTARGETLOSTEVENT_H
#define CCOMBATTARGETLOSTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCombatTargetLostEvent : public cAIEvent
{
public:
    __forceinline cCombatTargetLostEvent(cScriptHost* pSource) : cAIEvent(AIE_COMBAT_TARGET_LOST, pSource) {}

    // +0x04 retail 821EC010 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD878 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCOMBATTARGETLOSTEVENT_H
