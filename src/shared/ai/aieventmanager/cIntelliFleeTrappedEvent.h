// PROVISIONAL class name (c<Name>Event for AIE_INTELLIFLEE_TRAPPED, CD2 convention; no retail string). Vtable 8207E644, posted from cIntelliFleeAgent.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 8219C820) is overridden; no members are modelled.
#ifndef CINTELLIFLEETRAPPEDEVENT_H
#define CINTELLIFLEETRAPPEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cIntelliFleeTrappedEvent : public cAIEvent
{
public:
    __forceinline cIntelliFleeTrappedEvent(cScriptHost* pSource) : cAIEvent(AIE_INTELLIFLEE_TRAPPED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CINTELLIFLEETRAPPEDEVENT_H
