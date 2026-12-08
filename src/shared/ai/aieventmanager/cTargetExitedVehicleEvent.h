// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_EXITED_VEHICLE, posted by cAiTargetInfo::UpdateLastKnownTargetInfo 821EE1A0 with the target info as source when its target left a vehicle. Size 0x40
// (no fields); vtable 82081F90 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETEXITEDVEHICLEEVENT_H
#define CTARGETEXITEDVEHICLEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetExitedVehicleEvent : public cAIEvent
{
public:
    __forceinline cTargetExitedVehicleEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_EXITED_VEHICLE, pSource) {}

    // +0x04 retail 821EC050 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD908 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETEXITEDVEHICLEEVENT_H
