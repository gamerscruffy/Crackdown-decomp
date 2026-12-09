// PROVISIONAL class name and file (AIE_PAIN_VOCAL; CD2 stand-in cPainVocalEvent derives from cSoundEvent and keeps an
// attacker safe pointer). Vtable 8207C3A0, size 0x54. Pointee type PROVISIONAL: CD2 says cCharacterEntityIF, reached
// at +0x20 like cGameBase (cCharacterEntityIF's bases are not modelled here).
#ifndef CPAINVOCALEVENT_H
#define CPAINVOCALEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cPainVocalEvent : public cSoundEvent
{
public:
    cPainVocalEvent(cScriptHost* pSource, cGameBase* pAttacker, float fVolume); // retail 821407C8
    // Deleting destructor 821408A0: implicit.

    // +0x04 retail 82140878 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x20 retail 82140888 (no .pdata)
    virtual unsigned int RetMaxQueuedEvents() const { return 600; }
    // +0x2C retail 821E7458 (not decompiled)
    virtual bool Concerns(cNonGameBase* pObject);

    // retail 82BAD2C4 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pAttacker; // +0x44
};

#endif // CPAINVOCALEVENT_H
