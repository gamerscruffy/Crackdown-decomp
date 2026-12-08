// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_VEHICLE_TARGET_LOST, posted by cAiTargetInfo::UpdateVehicleTargetInfo 821EEAB0 with the target info as source when its owner can no longer enter the target vehicle.
// Size 0x40 (no fields); vtable 82081F48 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CVEHICLETARGETLOSTEVENT_H
#define CVEHICLETARGETLOSTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cVehicleTargetLostEvent : public cAIEvent
{
public:
    __forceinline cVehicleTargetLostEvent(cScriptHost* pSource) : cAIEvent(AIE_VEHICLE_TARGET_LOST, pSource) {}

    // +0x04 retail 821EC030 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD8C0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVEHICLETARGETLOSTEVENT_H
