// PROVISIONAL class name (c<Name>Event for AIE_GANG_ENFORCER_LEVEL_CHANGED, CD2 convention; no retail string). Vtable 820A521C, posted from cGangInfo.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 823C7F88) is overridden; no members are modelled.
#ifndef CGANGENFORCERLEVELCHANGEDEVENT_H
#define CGANGENFORCERLEVELCHANGEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cGangEnforcerLevelChangedEvent : public cAIEvent
{
public:
    __forceinline cGangEnforcerLevelChangedEvent(cScriptHost* pSource) : cAIEvent(AIE_GANG_ENFORCER_LEVEL_CHANGED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CGANGENFORCERLEVELCHANGEDEVENT_H
