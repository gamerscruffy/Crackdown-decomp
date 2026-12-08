// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_CHANGED_WEAPON, posted by cAiTargetInfo::UpdateLastKnownTargetInfo 821EE1A0 with the target info as source when its target gained or lost a weapon. Size 0x40
// (no fields); vtable 82081DBC overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETCHANGEDWEAPONEVENT_H
#define CTARGETCHANGEDWEAPONEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetChangedWeaponEvent : public cAIEvent
{
public:
    __forceinline cTargetChangedWeaponEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_CHANGED_WEAPON, pSource) {}

    // +0x04 retail 821EBE30 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD734 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETCHANGEDWEAPONEVENT_H
