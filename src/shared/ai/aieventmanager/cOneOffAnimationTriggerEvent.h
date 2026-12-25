// PROVISIONAL class name (c<Name>Event for AIE_ONEOFF_ANIMATION_TRIGGER, CD2 convention; no retail string). Vtable 8207E324.
// Only RetScriptTypeRegistration (+0x04, retail 82189C08) is overridden; no members or ctor are modelled.
#ifndef CONEOFFANIMATIONTRIGGEREVENT_H
#define CONEOFFANIMATIONTRIGGEREVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cOneOffAnimationTriggerEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CONEOFFANIMATIONTRIGGEREVENT_H
