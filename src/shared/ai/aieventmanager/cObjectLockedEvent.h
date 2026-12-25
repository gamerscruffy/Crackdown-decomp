// PROVISIONAL class name (c<Name>Event for AIE_OBJECT_LOCKED, CD2 convention; no retail string). Vtable 820B7F84.
// Only RetScriptTypeRegistration (+0x04, retail 82484638) is overridden; no members or ctor are modelled.
#ifndef COBJECTLOCKEDEVENT_H
#define COBJECTLOCKEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cObjectLockedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // COBJECTLOCKEDEVENT_H
