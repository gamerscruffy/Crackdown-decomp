// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TARGET_ENTERED_VEHICLE, posted by cAiTargetInfo::UpdateLastKnownTargetInfo 821EE1A0 with the target info as source when its target got into a vehicle. Size 0x40
// (no fields); vtable 82081F6C overrides only RetScriptTypeRegistration (+0x04).
#ifndef CTARGETENTEREDVEHICLEEVENT_H
#define CTARGETENTEREDVEHICLEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTargetEnteredVehicleEvent : public cAIEvent
{
public:
    __forceinline cTargetEnteredVehicleEvent(cScriptHost* pSource) : cAIEvent(AIE_TARGET_ENTERED_VEHICLE, pSource) {}

    // +0x04 retail 821EC040 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD8E4 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTARGETENTEREDVEHICLEEVENT_H
