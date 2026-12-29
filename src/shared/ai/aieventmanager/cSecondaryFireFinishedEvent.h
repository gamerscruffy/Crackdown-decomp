// PROVISIONAL class name (c<Name>Event for AIE_SECONDARY_FIRE_FINISHED, CD2 convention; no retail string). Vtable 8207E48C.
// Only RetScriptTypeRegistration (+0x04, retail 8218A5C8) is overridden; the ctor is inline.
#ifndef CSECONDARYFIREFINISHEDEVENT_H
#define CSECONDARYFIREFINISHEDEVENT_H

#include "ai/aieventmanager/cActionFinishedEvents.h"

class cSecondaryFireFinishedEvent : public cAIEvent
{
public:
    // inlined at the only post site (PROVISIONAL)
    cSecondaryFireFinishedEvent(cScriptHost* pSource, bool bFlag) : cAIEvent(AIE_SECONDARY_FIRE_FINISHED, pSource)
    {
        const char* pObject = pSource != 0 ? (const char*)pSource - 0x20 : 0;
        m_nActionState = *(int*)(*(char**)(pObject + 0x9D8) + 0x94);
        m_bFlag = bFlag;
    }
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

#endif // CSECONDARYFIREFINISHEDEVENT_H
