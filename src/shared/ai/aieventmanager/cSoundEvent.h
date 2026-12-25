// PROVISIONAL class name and file (CD2 stand-in cSoundEvent: ctor takes the type, source and volume; registers under
// AIE_SOUND). Vtable 8207C2F8, size 0x44; shares cAIEvent's deleting destructor 82516C80. Slots +0x24..+0x34 are new
// virtuals in CD2's order. Constructed by retail 82140718 (called by cPainVocalEvent's ctor and 8 others).
#ifndef CSOUNDEVENT_H
#define CSOUNDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cNonGameBase;
class cCharacterEntityIF;

class cSoundEvent : public cAIEvent
{
public:
    // Out of line in retail (cPainVocalEvent and 8 more callers call it).
    __declspec(noinline) cSoundEvent(int nType, cScriptHost* pSource, float fVolume); // retail 82140718

    float RetVolume() const; // retail 821E37A8 (script name; body folded with other float getters): m_fVolume

    // +0x04 retail 82140780 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 821E7218 (not decompiled)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const;
    // +0x18 retail 821E6F78 (not decompiled)
    virtual bool MatchesSubscription(const cAIEventSubscription* pSubscription);
    // +0x24 retail 821E7200 (not decompiled): the source's object at its +0x38 pointer minus 0x20.
    virtual cCharacterEntityIF* RetInstigator();
    // +0x28 retail 821E70B0 (not decompiled)
    virtual bool CanHearThisSound(cCharacterEntityIF* pListener);
    // +0x2C retail 821E71E8 (not decompiled)
    virtual bool Concerns(cNonGameBase* pObject);

protected:
    // +0x30 retail 82140790 (no .pdata)
    virtual int RetDeafnessLODLevel() { return 5; }
    // +0x34 retail 821E7258 (not decompiled)
    virtual float RetDistance(const Fun_Runtime::Vec3& vecPosition);

public:
    // retail 82BAD180 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    float m_fVolume; // +0x40 (CD2 getter RetVolume)
};

#endif // CSOUNDEVENT_H
