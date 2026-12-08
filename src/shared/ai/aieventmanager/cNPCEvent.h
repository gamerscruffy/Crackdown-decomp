// PROVISIONAL class names and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for them).
// AIE_FRIENDLY_FIRE .. AIE_ENEMY_DETECTED (131..134), posted next to the OnNPC* script calls (e.g. 82170190
// "OnNPCInFriendlyFire") with the NPC as source, the other character as entity and a position. Size 0x60.
// Their vtables 8207C23C .. 8207C2A8 (0x24 apart) match cTeamEntityEvent's except RetScriptTypeRegistration (+0x04)
// and RetScriptPosition (+0x0C, shared 82149170), so they derive from one class. Their constructors are out of line.
#ifndef CNPCEVENT_H
#define CNPCEVENT_H

#include "ai/aieventmanager/cTeamEntityEvent.h"
#include "fundamental/Vector.h"

class cNPCEvent : public cTeamEntityEvent
{
public:
    __forceinline cNPCEvent(int nType, cScriptHost* pSource, cGameBase* pEntity) : cTeamEntityEvent(nType, pSource, pEntity) {}

    // +0x0C retail 82149170 (no .pdata)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return m_vecPosition; }

    Fun_Runtime::Vec3 m_vecPosition; // +0x50
};

// AIE_FRIENDLY_FIRE, vtable 8207C23C.
class cFriendlyFireEvent : public cNPCEvent
{
public:
    cFriendlyFireEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140388

    // +0x04 retail 82140448 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BACE9C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

// AIE_HEARD_SUSPICIOUS_SOUND, vtable 8207C260.
class cHeardSuspiciousSoundEvent : public cNPCEvent
{
public:
    cHeardSuspiciousSoundEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140498

    // +0x04 retail 82140558 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BACEC0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

// AIE_ATTACKED, vtable 8207C284.
class cAttackedEvent : public cNPCEvent
{
public:
    cAttackedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140568

    // +0x04 retail 82140628 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BACEE4 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

// AIE_ENEMY_DETECTED, vtable 8207C2A8.
class cEnemyDetectedEvent : public cNPCEvent
{
public:
    cEnemyDetectedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140638

    // +0x04 retail 821406F8 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BACF08 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CNPCEVENT_H
