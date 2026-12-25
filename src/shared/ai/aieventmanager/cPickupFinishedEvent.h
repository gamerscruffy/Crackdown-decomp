// PROVISIONAL class name (c<Name>Event for AIE_PICKUP_FINISHED, CD2 convention; no retail string). Vtable 8207E3D8.
// Only RetScriptTypeRegistration (+0x04, retail 8218A500) is overridden; no members or ctor are modelled.
#ifndef CPICKUPFINISHEDEVENT_H
#define CPICKUPFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cPickupFinishedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CPICKUPFINISHEDEVENT_H
