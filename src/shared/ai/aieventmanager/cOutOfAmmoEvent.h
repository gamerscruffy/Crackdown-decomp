// PROVISIONAL class name (c<Name>Event for AIE_OUT_OF_AMMO, CD2 convention; no retail string). Vtable 8209B6FC.
// Only RetScriptTypeRegistration (+0x04, retail 82358160) is overridden; no members or ctor are modelled.
#ifndef COUTOFAMMOEVENT_H
#define COUTOFAMMOEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cOutOfAmmoEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // COUTOFAMMOEVENT_H
