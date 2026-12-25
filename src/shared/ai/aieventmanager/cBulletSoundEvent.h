// PROVISIONAL class name (c<Name>Event for AIE_BULLET_SOUND, CD2 convention; no retail string). Vtable 8209B77C.
// Only RetScriptTypeRegistration (+0x04, retail 823581B8) is overridden; no members or ctor are modelled.
#ifndef CBULLETSOUNDEVENT_H
#define CBULLETSOUNDEVENT_H

#include "ai/aieventmanager/cSoundEvent.h"

class cBulletSoundEvent : public cSoundEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // +0x0C retail 82358190: the position stored at +0x60..+0x68 (the shot's start)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const;
    // +0x28 retail 821E7310: like cSoundEvent::CanHearThisSound, but the deafness test only applies when the listener's byte at +0xA04 is set
    virtual bool CanHearThisSound(cCharacterEntityIF* pListener);
    // +0x2C retail 821E72D0: the source (+0x38) or the object stored at +0x50
    virtual bool Concerns(cNonGameBase* pObject);

protected:
    // +0x34 retail 821E72B8: tail-calls 82140ED0 with the position and the two vectors at +0x60 / +0x70 (distance to the shot segment)
    virtual float RetDistance(const Fun_Runtime::Vec3& vecPosition);

public:
    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CBULLETSOUNDEVENT_H
