// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_AREA_VEHICLE_CAN_BE_USED, posted by cAiTargetInfo::UpdateAreaVehicleInfo 821EF9D0 with the target info as source when a new item was found.
// Size 0x40 (no fields); vtable 82082044 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CAREAVEHICLECANBEUSEDEVENT_H
#define CAREAVEHICLECANBEUSEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cAreaVehicleCanBeUsedEvent : public cAIEvent
{
public:
    __forceinline cAreaVehicleCanBeUsedEvent(cScriptHost* pSource) : cAIEvent(AIE_AREA_VEHICLE_CAN_BE_USED, pSource) {}

    // +0x04 retail 821EC0A0 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD9BC PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CAREAVEHICLECANBEUSEDEVENT_H
