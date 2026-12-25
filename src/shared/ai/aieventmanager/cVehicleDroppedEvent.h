// PROVISIONAL class name (c<Name>Event for AIE_VEHICLE_DROPPED, CD2 convention; no retail string). Vtable 820B7FCC.
// Only RetScriptTypeRegistration (+0x04, retail 82484708) is overridden; no members or ctor are modelled.
#ifndef CVEHICLEDROPPEDEVENT_H
#define CVEHICLEDROPPEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cVehicleDroppedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVEHICLEDROPPEDEVENT_H
