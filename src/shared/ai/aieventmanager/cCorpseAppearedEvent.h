// PROVISIONAL class name (c<Name>Event for AIE_CORPSE_APPEARED, CD2 convention; no retail string). Vtable 8207CA44.
// Only RetScriptTypeRegistration (+0x04, retail 82148FB8) is overridden; no members or ctor are modelled.
#ifndef CCORPSEAPPEAREDEVENT_H
#define CCORPSEAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCorpseAppearedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCORPSEAPPEAREDEVENT_H
