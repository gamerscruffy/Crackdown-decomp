// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_THROW; CD1 has no string for it).
// AIE_THROW, posted by cAiTargetInfo when one of the matching checks changes. Size 0x44.
#ifndef CTHROWEVENT_H
#define CTHROWEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cThrowEvent : public cAIEvent
{
public:
    // retail 821EBF60
    __declspec(noinline) cThrowEvent(cScriptHost* pSource, int nChange) : cAIEvent(AIE_THROW, pSource), m_nChange(nChange) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // declared only

    int m_nChange; // +0x40 PROVISIONAL name: which check changed, one bit for on and the next for off
};

#endif // CTHROWEVENT_H
