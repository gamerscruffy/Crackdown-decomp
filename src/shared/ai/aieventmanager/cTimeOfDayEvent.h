// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_TIME_OF_DAY (90), posted by the time-of-day update 825668D8 (cTimeOfDay owner, evidenced by its cTimeOfDay::SetPhase call)
// once per crossed time-of-day entry; +0x40 is copied from the map node's value (+0x30).
// Vtable 820C9904 overrides RetScriptTypeRegistration (+0x04) only.
#ifndef CTIMEOFDAYEVENT_H
#define CTIMEOFDAYEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTimeOfDayEvent : public cAIEvent
{
public:
    __forceinline cTimeOfDayEvent(cScriptHost* pSource, unsigned int nValue) : cAIEvent(AIE_TIME_OF_DAY, pSource)
    {
        m_nValue = nValue;
    }

    // +0x04 retail 82565278 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82C639A0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    unsigned int m_nValue; // +0x40
};

#endif // CTIMEOFDAYEVENT_H
