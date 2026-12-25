// PROVISIONAL class name (c<Name>Event for AIE_CARRIED_OBJECT_LOST, CD2 convention; no retail string). Vtable 8207C938, posted from cAiPlayer.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 82148F40) is overridden; no members are modelled.
#ifndef CCARRIEDOBJECTLOSTEVENT_H
#define CCARRIEDOBJECTLOSTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCarriedObjectLostEvent : public cAIEvent
{
public:
    __forceinline cCarriedObjectLostEvent(cScriptHost* pSource) : cAIEvent(AIE_CARRIED_OBJECT_LOST, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCARRIEDOBJECTLOSTEVENT_H
