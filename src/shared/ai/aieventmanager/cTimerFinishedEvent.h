// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TIMER_FINISHED, posted by the timer update 82171E78 with the timer's owner as source when a timer runs out.
// Size 0x44; vtable 8207C75C overrides RetScriptTypeRegistration (+0x04) and MatchesSubscription (+0x18).
#ifndef CTIMERFINISHEDEVENT_H
#define CTIMERFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "ai/aieventmanager/cAIEventSubscription.h"
#include "ai/Timer/cAiTimerManager.h"

class cTimerFinishedEvent : public cAIEvent
{
public:
    __forceinline cTimerFinishedEvent(cScriptHost* pOwner, unsigned int nTimerID) : cAIEvent(AIE_TIMER_FINISHED, pOwner)
    {
        m_nTimerID = nTimerID;
    }

    // +0x04 retail 82171D60 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x18 retail 82172BE8 (no .pdata): the subscription's user data is the timer ID.
    virtual bool MatchesSubscription(const cAIEventSubscription* pSubscription)
    {
        return pSubscription->m_nUserData == m_nTimerID &&
               static_cast<cScriptHost*>(pSubscription->m_pSourceFilter) == static_cast<cScriptHost*>(m_pSource);
    }

    // retail 82171D70 (no .pdata), script "RetTimerID".
    sScriptID RetTimerID() const { return sScriptID(m_nTimerID); }
    // retail 82565288 (no .pdata; an identical body elsewhere folds onto it), script "HasTimerID".
    bool HasTimerID(unsigned int nID) const { return m_nTimerID == nID; }

    // retail 82BAB2BC PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    unsigned int m_nTimerID; // +0x40 the sAiTimer handle
};

#endif // CTIMERFINISHEDEVENT_H
