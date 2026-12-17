// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_PRIMARY_FIRE; CD1 has no string for it).
// AIE_PRIMARY_FIRE, posted by cAiTargetInfo when one of the matching checks changes. Size 0x44.
#ifndef CPRIMARYFIREEVENT_H
#define CPRIMARYFIREEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cPrimaryFireEvent : public cAIEvent
{
public:
    // retail 821EBE60
    __declspec(noinline) cPrimaryFireEvent(cScriptHost* pSource, int nChange) : cAIEvent(AIE_PRIMARY_FIRE, pSource), m_nChange(nChange) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // declared only

    int m_nChange; // +0x40 PROVISIONAL name: which check changed, one bit for on and the next for off
};

#endif // CPRIMARYFIREEVENT_H
