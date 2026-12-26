// PROVISIONAL class name (c<Name>Event): posted by cCharacterEntityIF::OnDamageReceived (retail 82154650), size 0x80.
#ifndef CDAMAGEEVENT_H
#define CDAMAGEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDamageEvent : public cAIEvent
{
public:
    // retail 82148D58, PROVISIONAL signature. The vectors are the report's +0x10 and +0x20, the ints
    // its +0x80, +0x78 and +0x70. nAttacker is really a pointer to the attacker (its cScriptHost lives at +0x20).
    cDamageEvent(cScriptHost* pSource, int nAttacker, float fDamage, const void* pPosition, const void* pDirection,
                 int nUnknown80, int nUnknown78, int nUnknown70);

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; } // retail 82148E60 (vtable 8207C8CC +0x04)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAD330 PROVISIONAL name. Declared only.

    virtual Fun_Runtime::cString RetDebugString(); // retail 821E7D50 (vtable 8207C8CC +0x14)
    float RetAmount() const; // retail 821E75A8 (script name; body folded with other float getters): m_fDamage

    unsigned char Unknown821E75D8() const; // retail 821E75D8 PROVISIONAL name: byte at +0x50 (script getter, precedes eDamageType::Expose)
    unsigned char Unknown821E75E0() const; // retail 821E75E0 PROVISIONAL name: byte at +0x51

    Fun_Runtime::Vec3 RetDirection() const; // retail 821E75B0 PROVISIONAL name: m_vDirection x/y/z (script getter next to RetAmount)

    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pAttacker; // +0x40 (pointer at +0x4C)
    int m_nUnknown50;                                            // +0x50
    int m_nUnknown54;                                            // +0x54
    int m_nUnknown58;                                            // +0x58
    float m_fDamage;                                             // +0x5C
    float m_vPosition[4];                                        // +0x60 (w = 1.0f)
    float m_vDirection[4];                                       // +0x70 (w = 1.0f)
};

#endif // CDAMAGEEVENT_H
