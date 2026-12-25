// PROVISIONAL class name (c<Name>Event for AIE_CLOSE_ATTACK_FINISHED, CD2 convention; no retail string). Vtable 8207E444.
// Only RetScriptTypeRegistration (+0x04, retail 8218A5A8) is overridden; no members or ctor are modelled.
#ifndef CCLOSEATTACKFINISHEDEVENT_H
#define CCLOSEATTACKFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCloseAttackFinishedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCLOSEATTACKFINISHEDEVENT_H
