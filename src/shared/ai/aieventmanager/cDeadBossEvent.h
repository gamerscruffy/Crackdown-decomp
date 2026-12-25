// PROVISIONAL class name (c<Name>Event for AIE_DEADBOSS, CD2 convention; no retail string). Vtable 8207C8F0, posted from cAiPlayer.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 82148F20) is overridden; no members are modelled.
#ifndef CDEADBOSSEVENT_H
#define CDEADBOSSEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDeadBossEvent : public cAIEvent
{
public:
    __forceinline cDeadBossEvent(cScriptHost* pSource) : cAIEvent(AIE_DEADBOSS, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CDEADBOSSEVENT_H
