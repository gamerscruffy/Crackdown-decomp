// PROVISIONAL class name (c<Name>Event for AIE_CLOSE_ATTACK_FINISHED, CD2 convention; no retail string). Vtable 8207E444.
// Only RetScriptTypeRegistration (+0x04, retail 8218A5A8) is overridden; no members or ctor are modelled.
#ifndef CCLOSEATTACKFINISHEDEVENT_H
#define CCLOSEATTACKFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCloseAttackFinishedEvent : public cAIEvent
{
public:
    // Inlined at retail 8218C300; same member shape as the action-finished events.
    cCloseAttackFinishedEvent(cScriptHost* pSource, char bSuccess)
        : cAIEvent(AIE_CLOSE_ATTACK_FINISHED, pSource)
    {
        char* pCharacter = pSource ? (char*)pSource - 0x20 : (char*)0;
        m_nActionState = *(int*)(*(char**)(pCharacter + 0x9d8) + 0x94);
        m_bSuccess = bSuccess;
    }

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    char m_bSuccess;    // +0x44
};

#endif // CCLOSEATTACKFINISHEDEVENT_H
