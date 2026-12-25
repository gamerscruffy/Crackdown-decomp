// PROVISIONAL class name (c<Name>Event for AIE_VOCAL, CD2 convention; no retail string). Vtable 8207C368.
// Only RetScriptTypeRegistration (+0x04, retail 821407B8) is overridden; no members or ctor are modelled.
#ifndef CVOCALEVENT_H
#define CVOCALEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"

class cVocalEvent : public cSoundEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CVOCALEVENT_H
