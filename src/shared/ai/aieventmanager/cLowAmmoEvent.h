// PROVISIONAL class name (c<Name>Event for AIE_LOW_AMMO, CD2 convention; no retail string). Vtable 8209B720.
// Only RetScriptTypeRegistration (+0x04, retail 82358170) is overridden; no members or ctor are modelled.
#ifndef CLOWAMMOEVENT_H
#define CLOWAMMOEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cLowAmmoEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CLOWAMMOEVENT_H
