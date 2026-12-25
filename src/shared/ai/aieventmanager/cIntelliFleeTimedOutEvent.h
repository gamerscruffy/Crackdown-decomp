// PROVISIONAL class name (c<Name>Event for AIE_INTELLIFLEE_TIMED_OUT, CD2 convention; no retail string). Vtable 8207E620, posted from cIntelliFleeAgent.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 8219C810) is overridden; no members are modelled.
#ifndef CINTELLIFLEETIMEDOUTEVENT_H
#define CINTELLIFLEETIMEDOUTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cIntelliFleeTimedOutEvent : public cAIEvent
{
public:
    __forceinline cIntelliFleeTimedOutEvent(cScriptHost* pSource) : cAIEvent(AIE_INTELLIFLEE_TIMED_OUT, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CINTELLIFLEETIMEDOUTEVENT_H
