// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_SECONDARY_FIRE; CD1 has no string for it).
// AIE_SECONDARY_FIRE, posted by cAiTargetInfo when one of the matching checks changes. Size 0x44.
#ifndef CSECONDARYFIREEVENT_H
#define CSECONDARYFIREEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cSecondaryFireEvent : public cAIEvent
{
public:
    // retail 821EBEE0
    __declspec(noinline) cSecondaryFireEvent(cScriptHost* pSource, int nChange) : cAIEvent(AIE_SECONDARY_FIRE, pSource), m_nChange(nChange) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // declared only

    int m_nChange; // +0x40 PROVISIONAL name: which check changed, one bit for on and the next for off
};

#endif // CSECONDARYFIREEVENT_H
