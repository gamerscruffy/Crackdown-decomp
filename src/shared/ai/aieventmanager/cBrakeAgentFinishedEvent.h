// PROVISIONAL class name (c<Name>Event for AIE_BRAKEAGENT_FINISHED, CD2 convention; no retail string). Vtable 8207EC24.
// Only RetScriptTypeRegistration (+0x04, retail 821A1920) is overridden; no members or ctor are modelled.
#ifndef CBRAKEAGENTFINISHEDEVENT_H
#define CBRAKEAGENTFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cBrakeAgentFinishedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CBRAKEAGENTFINISHEDEVENT_H
