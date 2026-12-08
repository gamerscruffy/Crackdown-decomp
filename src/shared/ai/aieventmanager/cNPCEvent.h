// PROVISIONAL class names and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for them).
// AIE_FRIENDLY_FIRE .. AIE_ENEMY_DETECTED (131..134), posted next to the OnNPC* script calls (e.g. 82170190
// "OnNPCInFriendlyFire") with the NPC as source, the other character as entity and a position. Size 0x60.
// Their vtables 8207C23C .. 8207C2A8 (0x24 apart) match cTeamEntityEvent's except RetScriptTypeRegistration (+0x04)
// and RetScriptPosition (+0x0C, shared 82149170). Their constructors are out of line and store the final vtables before
// linking m_pEntity, so m_pEntity and m_vecPosition are members of each concrete class (not of a common base): the
// shared HasSource 82140458 / RetScriptPosition 82149170 are identical bodies folded by the linker.
#ifndef CNPCEVENT_H
#define CNPCEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/Vector.h"

// AIE_FRIENDLY_FIRE, vtable 8207C23C.
class cFriendlyFireEvent : public cAIEvent
{
public:
    cFriendlyFireEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140388

    // +0x04 retail 82140448 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 82149170 (no .pdata, shared)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return m_vecPosition; }
    // +0x1C retail 82140458 (no .pdata, shared with cTeamEntityEvent)
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // retail 82BACE9C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
    Fun_Runtime::Vec3 m_vecPosition;                        // +0x50
};

// AIE_HEARD_SUSPICIOUS_SOUND, vtable 8207C260.
class cHeardSuspiciousSoundEvent : public cAIEvent
{
public:
    cHeardSuspiciousSoundEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140498

    // +0x04 retail 82140558 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 82149170 (no .pdata, shared)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return m_vecPosition; }
    // +0x1C retail 82140458 (no .pdata, shared with cTeamEntityEvent)
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // retail 82BACEC0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
    Fun_Runtime::Vec3 m_vecPosition;                        // +0x50
};

// AIE_ATTACKED, vtable 8207C284.
class cAttackedEvent : public cAIEvent
{
public:
    cAttackedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140568

    // +0x04 retail 82140628 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 82149170 (no .pdata, shared)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return m_vecPosition; }
    // +0x1C retail 82140458 (no .pdata, shared with cTeamEntityEvent)
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // retail 82BACEE4 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
    Fun_Runtime::Vec3 m_vecPosition;                        // +0x50
};

// AIE_ENEMY_DETECTED, vtable 8207C2A8.
class cEnemyDetectedEvent : public cAIEvent
{
public:
    cEnemyDetectedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition); // retail 82140638

    // +0x04 retail 821406F8 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 82149170 (no .pdata, shared)
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return m_vecPosition; }
    // +0x1C retail 82140458 (no .pdata, shared with cTeamEntityEvent)
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pEntity != 0; }

    // retail 82BACF08 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40 (its pointer is at +0x4C)
    Fun_Runtime::Vec3 m_vecPosition;                        // +0x50
};

#endif // CNPCEVENT_H
