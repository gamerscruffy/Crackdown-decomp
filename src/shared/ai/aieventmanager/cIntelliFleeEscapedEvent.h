// PROVISIONAL class name (c<Name>Event for AIE_INTELLIFLEE_ESCAPED, CD2 convention; no retail string). Vtable 8207E668, posted from cIntelliFleeAgent.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 8219C830) is overridden; no members are modelled.
#ifndef CINTELLIFLEEESCAPEDEVENT_H
#define CINTELLIFLEEESCAPEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cIntelliFleeEscapedEvent : public cAIEvent
{
public:
    __forceinline cIntelliFleeEscapedEvent(cScriptHost* pSource) : cAIEvent(AIE_INTELLIFLEE_ESCAPED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CINTELLIFLEEESCAPEDEVENT_H
