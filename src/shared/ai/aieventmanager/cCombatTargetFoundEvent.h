// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_COMBAT_TARGET_FOUND, posted by cAiTargetInfo::UpdateCombatTargetInfo 821EE860 with the target info as source when its owner became able to close-attack the target.
// Size 0x40 (no fields); vtable 82081EDC overrides only RetScriptTypeRegistration (+0x04).
#ifndef CCOMBATTARGETFOUNDEVENT_H
#define CCOMBATTARGETFOUNDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCombatTargetFoundEvent : public cAIEvent
{
public:
    __forceinline cCombatTargetFoundEvent(cScriptHost* pSource) : cAIEvent(AIE_COMBAT_TARGET_FOUND, pSource) {}

    // +0x04 retail 821EC000 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD854 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCOMBATTARGETFOUNDEVENT_H
