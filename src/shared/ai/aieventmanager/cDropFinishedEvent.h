// PROVISIONAL class name (c<Name>Event for AIE_DROP_FINISHED, CD2 convention; no retail string). Vtable 8207E3FC, posted from cMoveAgent.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 8218A510) is overridden; no members are modelled.
#ifndef CDROPFINISHEDEVENT_H
#define CDROPFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDropFinishedEvent : public cAIEvent
{
public:
    __forceinline cDropFinishedEvent(cScriptHost* pSource) : cAIEvent(AIE_DROP_FINISHED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CDROPFINISHEDEVENT_H
