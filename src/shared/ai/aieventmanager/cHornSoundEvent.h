// PROVISIONAL class name (c<Name>Event for AIE_HORN_SOUND, CD2 convention; no retail string). Vtable 820B7FF0.
// Only RetScriptTypeRegistration (+0x04, retail 82484718) is overridden; no members or ctor are modelled.
#ifndef CHORNSOUNDEVENT_H
#define CHORNSOUNDEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"

class cHornSoundEvent : public cSoundEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CHORNSOUNDEVENT_H
