// PROVISIONAL class name (c<Name>Event for AIE_VEHICLE_PICKED_UP, CD2 convention; no retail string). Vtable 820B7FA8.
// Only RetScriptTypeRegistration (+0x04, retail 82484648) is overridden; no members or ctor are modelled.
#ifndef CVEHICLEPICKEDUPEVENT_H
#define CVEHICLEPICKEDUPEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cVehiclePickedUpEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVEHICLEPICKEDUPEVENT_H
