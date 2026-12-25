// PROVISIONAL class name (c<Name>Event for AIE_HIJACKING_VEHICLE, CD2 convention; no retail string). Vtable 8207EC6C.
// Only RetScriptTypeRegistration (+0x04, retail 821A1940) is overridden; no members or ctor are modelled.
#ifndef CHIJACKINGVEHICLEEVENT_H
#define CHIJACKINGVEHICLEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cHijackingVehicleEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CHIJACKINGVEHICLEEVENT_H
