// PROVISIONAL class name (c<Name>Event for AIE_DRIVETOAGENT_ARRIVED, CD2 convention; no retail string). Vtable 8207EC00.
// Only RetScriptTypeRegistration (+0x04, retail 821A1910) is overridden; no members or ctor are modelled.
#ifndef CDRIVETOAGENTARRIVEDEVENT_H
#define CDRIVETOAGENTARRIVEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDriveToAgentArrivedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CDRIVETOAGENTARRIVEDEVENT_H
