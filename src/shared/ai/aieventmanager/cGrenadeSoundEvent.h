// PROVISIONAL class name (c<Name>Event for AIE_GRENADE_SOUND, CD2 convention; no retail string). Vtable 8209B7B4.
// RetScriptTypeRegistration (+0x04, retail 82358278) and RetInstigator (+0x24, retail 82358288) are overridden.
// Size 0x54: the grenade (a cGameBase, reached at +0x20) is held in a safe pointer at +0x44 (pointer at +0x50).
#ifndef CGRENADESOUNDEVENT_H
#define CGRENADESOUNDEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cGrenadeSoundEvent : public cSoundEvent
{
public:
    cGrenadeSoundEvent(cScriptHost* pSource, cGameBase* pGrenade, float fVolume); // retail 823581C8

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual unsigned int RetMaxQueuedEvents() const { return 800; } // +0x20 retail 82148F90 (no .pdata; identical bodies folded)
    // +0x24 retail 82358288: the grenade object (safe pointer minus 0x20), or 0.
    virtual cCharacterEntityIF* RetInstigator();

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pGrenade; // +0x44
};

#endif // CGRENADESOUNDEVENT_H
