// PROVISIONAL class name (c<Name>Event for AIE_PRIMARY_FIRE_FINISHED, CD2 convention; no retail string). Vtable 8207E468, posted from cMoveAgent.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 8218A5B8) is overridden; no members are modelled.
#ifndef CPRIMARYFIREFINISHEDEVENT_H
#define CPRIMARYFIREFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cPrimaryFireFinishedEvent : public cAIEvent
{
public:
    __forceinline cPrimaryFireFinishedEvent(cScriptHost* pSource) : cAIEvent(AIE_PRIMARY_FIRE_FINISHED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CPRIMARYFIREFINISHEDEVENT_H
