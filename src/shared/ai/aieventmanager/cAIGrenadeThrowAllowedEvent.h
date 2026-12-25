// PROVISIONAL class name (c<Name>Event for AIE_AI_GRENADE_THROW_ALLOWED, CD2 convention; no retail string). Vtable 8207C1D0, posted from cAiManager.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 82140288) is overridden; no members are modelled.
#ifndef CAIGRENADETHROWALLOWEDEVENT_H
#define CAIGRENADETHROWALLOWEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cAIGrenadeThrowAllowedEvent : public cAIEvent
{
public:
    __forceinline cAIGrenadeThrowAllowedEvent(cScriptHost* pSource) : cAIEvent(AIE_AI_GRENADE_THROW_ALLOWED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CAIGRENADETHROWALLOWEDEVENT_H
