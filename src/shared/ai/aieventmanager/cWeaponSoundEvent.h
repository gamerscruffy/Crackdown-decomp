// PROVISIONAL class name (c<Name>Event for AIE_WEAPON_SOUND, CD2 convention; no retail string). Vtable 8209B744.
// Only RetScriptTypeRegistration (+0x04, retail 82358180) is overridden; no members or ctor are modelled.
#ifndef CWEAPONSOUNDEVENT_H
#define CWEAPONSOUNDEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"

class cWeaponSoundEvent : public cSoundEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CWEAPONSOUNDEVENT_H
