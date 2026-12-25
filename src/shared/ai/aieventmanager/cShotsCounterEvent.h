// PROVISIONAL class name (c<Name>Event for AIE_SHOTS_COUNTER, CD2 convention; no retail string). Vtable 8207C1AC, posted from cAiPlayer.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 82140278) is overridden; no members are modelled.
#ifndef CSHOTSCOUNTEREVENT_H
#define CSHOTSCOUNTEREVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cShotsCounterEvent : public cAIEvent
{
public:
    __forceinline cShotsCounterEvent(cScriptHost* pSource) : cAIEvent(AIE_SHOTS_COUNTER, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CSHOTSCOUNTEREVENT_H
