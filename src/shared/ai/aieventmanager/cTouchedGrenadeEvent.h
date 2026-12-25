// PROVISIONAL class name (c<Name>Event for AIE_TOUCHED_GRENADE, CD2 convention; no retail string). Vtable 8207C9C8.
// Only RetScriptTypeRegistration (+0x04, retail 82148F80) is overridden; no members or ctor are modelled.
#ifndef CTOUCHEDGRENADEEVENT_H
#define CTOUCHEDGRENADEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTouchedGrenadeEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual unsigned int RetMaxQueuedEvents() const { return 800; } // +0x20 retail 82148F90 (no .pdata; identical bodies folded)

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTOUCHEDGRENADEEVENT_H
