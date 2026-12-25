// PROVISIONAL class name (c<Name>Event for AIE_SECONDARY_FIRE_FINISHED, CD2 convention; no retail string). Vtable 8207E48C.
// Only RetScriptTypeRegistration (+0x04, retail 8218A5C8) is overridden; no members or ctor are modelled.
#ifndef CSECONDARYFIREFINISHEDEVENT_H
#define CSECONDARYFIREFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cSecondaryFireFinishedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CSECONDARYFIREFINISHEDEVENT_H
