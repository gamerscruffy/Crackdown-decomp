// PROVISIONAL class name (c<Name>Event for AIE_COLLISION, CD2 convention; no retail string). Vtable 820B8028.
// Only RetScriptTypeRegistration (+0x04, retail 82484728) is overridden; no members or ctor are modelled.
#ifndef CCOLLISIONEVENT_H
#define CCOLLISIONEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCollisionEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCOLLISIONEVENT_H
