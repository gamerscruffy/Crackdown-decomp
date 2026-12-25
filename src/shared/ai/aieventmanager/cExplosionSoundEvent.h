// PROVISIONAL class name (c<Name>Event for AIE_EXPLOSION_SOUND, CD2 convention; no retail string). Vtable 8209E024.
// Only RetScriptTypeRegistration (+0x04, retail 82371AF0) is overridden; no members or ctor are modelled.
#ifndef CEXPLOSIONSOUNDEVENT_H
#define CEXPLOSIONSOUNDEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"

class cExplosionSoundEvent : public cSoundEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual unsigned int RetMaxQueuedEvents() const { return 800; } // +0x20 retail 82148F90 (no .pdata; identical bodies folded)

protected:
    // +0x30 retail 82371B00 (no .pdata): explosions are heard through a higher deafness level than the default 5
    virtual int RetDeafnessLODLevel() { return 6; }

public:
    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CEXPLOSIONSOUNDEVENT_H
