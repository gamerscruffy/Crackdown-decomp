// PROVISIONAL class name (c<Name>Event for AIE_<NAME>, CD2 convention). Posted by cVirtualCamera (retail 82295858).
// Only RetScriptTypeRegistration (+0x04) is overridden. Vtable 82089074, size 0x40.
#ifndef CCAMANIMEVENT_H
#define CCAMANIMEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cCamAnimEvent : public cAIEvent
{
public:
    __forceinline cCamAnimEvent(cScriptHost* pSource) : cAIEvent(AIE_CAMANIM, pSource) {} // retail inline in 82295858

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CCAMANIMEVENT_H
