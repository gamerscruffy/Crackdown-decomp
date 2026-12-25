// PROVISIONAL class name (c<Name>Event for AIE_FINALE_MISSION_COMPLETED, CD2 convention; no retail string). Vtable 820A5240, posted from cGangInfo.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 823C7F98) is overridden; no members are modelled.
#ifndef CFINALEMISSIONCOMPLETEDEVENT_H
#define CFINALEMISSIONCOMPLETEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cFinaleMissionCompletedEvent : public cAIEvent
{
public:
    __forceinline cFinaleMissionCompletedEvent(cScriptHost* pSource) : cAIEvent(AIE_FINALE_MISSION_COMPLETED, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CFINALEMISSIONCOMPLETEDEVENT_H
