// PROVISIONAL class name (c<Name>Event for AIE_PEDESTRIAN_CROSSING_RED, CD2 convention; no retail string). Vtable 8207E2DC.
// Only RetScriptTypeRegistration is modelled as overridden; no members.
#ifndef CPEDESTRIANCROSSINGREDEVENT_H
#define CPEDESTRIANCROSSINGREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cPedestrianCrossingRedEvent : public cAIEvent
{
public:
    // Inlined at retail 82197170.
    cPedestrianCrossingRedEvent(cScriptHost* pSource)
        : cAIEvent(AIE_PEDESTRIAN_CROSSING_RED, pSource)
    {
    }

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CPEDESTRIANCROSSINGREDEVENT_H
