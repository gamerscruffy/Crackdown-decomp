// PROVISIONAL class name (c<Name>Event for AIE_ZONE_VEHICLE, CD2 convention; no retail string). Vtable 820E805C.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF50) is overridden; no members or ctor are modelled.
#ifndef CZONEVEHICLEEVENT_H
#define CZONEVEHICLEEVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZoneVehicleEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEVEHICLEEVENT_H
