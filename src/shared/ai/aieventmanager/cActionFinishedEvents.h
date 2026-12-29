// PROVISIONAL class names (c<Name>Event for AIE_<NAME>, CD2 convention). AI action-finished events: out-of-line ctor, size 0x48,
// m_nActionState (+0x40) copied from the source character's +0x9D8 object (+0x94), m_bFlag (+0x44). Only RetScriptTypeRegistration (+0x04) is overridden.
#ifndef CACTIONFINISHEDEVENTS_H
#define CACTIONFINISHEDEVENTS_H

#include "ai/aieventmanager/cAIEvent.h"
#include "ai/aieventmanager/cAIEventSubscription.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

// retail 8218A3B0: the source (a sub-object, object = ptr - 0x20) is set and the state at +0x94 of the object's +0x9D8 member equals nState.
inline bool ActionStateStillCurrent(const void* pSource, int nState)
{
    if (pSource != 0)
    {
        const char* pObject = (const char*)pSource - 0x20;
        if (*(int*)(*(char**)(pObject + 0x9D8) + 0x94) == nState)
            return true;
    }
    return false;
}

// AIE_REACHED_DESTINATION, vtable 8207E294.
class cReachedDestinationEvent : public cAIEvent
{
public:
    cReachedDestinationEvent(cScriptHost* pSource, bool bFlag); // retail 82189AD8

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BACA64 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_DODGE_FINISHED, vtable 8207E2B8.
class cDodgeFinishedEvent : public cAIEvent
{
public:
    cDodgeFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 82189B60

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BACA88 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_STORE_ITEM_FINISHED, vtable 8207E390.
class cStoreItemFinishedEvent : public cAIEvent
{
public:
    // inlined at the only post site (PROVISIONAL)
    cStoreItemFinishedEvent(cScriptHost* pSource, bool bFlag) : cAIEvent(AIE_STORE_ITEM_FINISHED, pSource)
    {
        const char* pObject = pSource != 0 ? (const char*)pSource - 0x20 : 0;
        m_nActionState = *(int*)(*(char**)(pObject + 0x9D8) + 0x94);
        m_bFlag = bFlag;
    }

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_EQUIP_ITEM_FINISHED, vtable 8207E36C.
class cEquipItemFinishedEvent : public cAIEvent
{
public:
    cEquipItemFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A318

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BACFD0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_PICKUP_ITEM_FINISHED, vtable 8207E3B4.
class cPickupItemFinishedEvent : public cAIEvent
{
public:
    cPickupItemFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A400

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BAD018 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_PICKUP_FINISHED (ctor retail 8218A488).
class cPickUpFinishedEvent : public cAIEvent
{
public:
    cPickUpFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A488

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_ENTER_VEHICLE_FINISHED, vtable 8207E420.
class cEnterVehicleFinishedEvent : public cAIEvent
{
public:
    cEnterVehicleFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A520

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BAD084 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_THROW_FINISHED, vtable 8207E4B0.
class cThrowFinishedEvent : public cAIEvent
{
public:
    cThrowFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A5D8

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BAD138 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_ANIMATION_FINISHED, vtable 8207E4D4.
class cAnimationFinishedEvent : public cAIEvent
{
public:
    cAnimationFinishedEvent(cScriptHost* pSource, bool bFlag); // retail 8218A660

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BAD15C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_RELOAD_FINISHED, vtable 8207E348.
class cReloadFinishedEvent : public cAIEvent
{
public:
    cReloadFinishedEvent(cScriptHost* pSource); // retail 8218A278

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BACFAC PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_EXIT_VEHICLE_FINISHED, vtable 8207EC9C.
class cExitVehicleFinishedEvent : public cAIEvent
{
public:
    cExitVehicleFinishedEvent(cScriptHost* pSource); // retail 821A9768

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x1C retail 8218A3B0 (one body shared by every action-finished event), PROVISIONAL: true while the source's action state still equals m_nActionState.
    virtual bool HasSource() const { return ActionStateStillCurrent(m_pSource.m_pPtr, m_nActionState); }

    // retail 82BAD0A8 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    int m_nActionState; // +0x40
    bool m_bFlag;       // +0x44
};

// AIE_DIED, vtable 8207C780. Entity (the killer?) in a safe pointer at +0x40, cause/id at +0x50. Size 0x54.
class cDiedEvent : public cAIEvent
{
public:
    cDiedEvent(cScriptHost* pSource, cGameBase* pEntity, int nCause); // retail 82148E70

    // +0x04
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // +0x18 retail 821E7E38 (no .pdata): the subscription's user data selects the match: 0 compares the event's source with
    // the subscription's source filter, 1 matches any event, anything else never matches.
    virtual bool MatchesSubscription(const cAIEventSubscription* pSubscription)
    {
        if (pSubscription->m_nUserData < 1)
            return m_pSource == pSubscription->m_pSourceFilter;
        return pSubscription->m_nUserData == 1;
    }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40
    int m_nCause;                                           // +0x50
};

#endif // CACTIONFINISHEDEVENTS_H
