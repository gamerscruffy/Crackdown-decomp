// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_CUSTOM, posted by cScriptHost::NotifyCustomEvent (8255D1F8, script "NotifyCustomEvent") with the host as source.
// Size 0x44; vtable 820C90DC overrides RetScriptTypeRegistration (+0x04) and MatchesSubscription (+0x18).
#ifndef CCUSTOMEVENT_H
#define CCUSTOMEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "ai/aieventmanager/cAIEventSubscription.h"

class cCustomEvent : public cAIEvent
{
public:
    __forceinline cCustomEvent(cScriptHost* pSource, unsigned int nCustomID) : cAIEvent(AIE_CUSTOM, pSource)
    {
        m_nCustomID = nCustomID;
    }

    // +0x04 retail 8255CA88 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x18 retail 821E55D0 (no .pdata): the subscription's user data is the custom event ID.
    virtual bool MatchesSubscription(const cAIEventSubscription* pSubscription)
    {
        return static_cast<cScriptHost*>(pSubscription->m_pSourceFilter) == static_cast<cScriptHost*>(m_pSource) &&
               pSubscription->m_nUserData == m_nCustomID;
    }

    // retail 82BACBCC PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    unsigned int m_nCustomID; // +0x40 PROVISIONAL name
};

#endif // CCUSTOMEVENT_H
