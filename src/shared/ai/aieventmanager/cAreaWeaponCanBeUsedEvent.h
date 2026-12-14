// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_AREA_WEAPON_CAN_BE_USED, posted by cAiTargetInfo::UpdateAreaWeaponInfo 821EF8A0 with the target info as source when a new item was found.
// Size 0x40 (no fields); vtable 82082020 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CAREAWEAPONCANBEUSEDEVENT_H
#define CAREAWEAPONCANBEUSEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cAreaWeaponCanBeUsedEvent : public cAIEvent
{
public:
    __forceinline cAreaWeaponCanBeUsedEvent(cScriptHost* pSource) : cAIEvent(AIE_AREA_WEAPON_CAN_BE_USED, pSource) {}

    // +0x04 retail 821EC090 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD998 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CAREAWEAPONCANBEUSEDEVENT_H
