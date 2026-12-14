// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_INVENTORY_WEAPON_CAN_BE_USED, posted by cAiTargetInfo::UpdateInventoryWeaponInfo 821EF778 with the target info as source when a new item was found.
// Size 0x40 (no fields); vtable 82081FFC overrides only RetScriptTypeRegistration (+0x04).
#ifndef CINVENTORYWEAPONCANBEUSEDEVENT_H
#define CINVENTORYWEAPONCANBEUSEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cInventoryWeaponCanBeUsedEvent : public cAIEvent
{
public:
    __forceinline cInventoryWeaponCanBeUsedEvent(cScriptHost* pSource) : cAIEvent(AIE_INVENTORY_WEAPON_CAN_BE_USED, pSource) {}

    // +0x04 retail 821EC080 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD974 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CINVENTORYWEAPONCANBEUSEDEVENT_H
