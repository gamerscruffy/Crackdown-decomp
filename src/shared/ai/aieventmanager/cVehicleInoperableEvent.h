// PROVISIONAL class name (c<Name>Event for AIE_VEHICLE_INOPERABLE, CD2 convention; no retail string). Vtable 8207EC48.
// Only RetScriptTypeRegistration (+0x04, retail 821A1930) is overridden; no members or ctor are modelled.
#ifndef CVEHICLEINOPERABLEEVENT_H
#define CVEHICLEINOPERABLEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cVehicleInoperableEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVEHICLEINOPERABLEEVENT_H
