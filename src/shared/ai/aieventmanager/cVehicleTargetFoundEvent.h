// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_VEHICLE_TARGET_FOUND, posted by cAiTargetInfo::UpdateVehicleTargetInfo 821EEAB0 with the target info as source when its owner became able to enter the target vehicle.
// Size 0x40 (no fields); vtable 82081F24 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CVEHICLETARGETFOUNDEVENT_H
#define CVEHICLETARGETFOUNDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cVehicleTargetFoundEvent : public cAIEvent
{
public:
    __forceinline cVehicleTargetFoundEvent(cScriptHost* pSource) : cAIEvent(AIE_VEHICLE_TARGET_FOUND, pSource) {}

    // +0x04 retail 821EC020 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD89C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVEHICLETARGETFOUNDEVENT_H
