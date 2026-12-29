// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.cpp (part)
#include "cAIEvent.h"
#include <math.h>
#include "physics/vehiclepartnames.h"
#include "cEjectedFromVehicleEvent.h"
#include "cInterestingObjectEvent.h"
#include "cObjectApproachingEvent.h"
#include "cNPCEvent.h"
#include "cSoundEvent.h"
#include "ai/cAiPlayer.h"
#include "character/cCharacterInterface.h"
#include "cPainVocalEvent.h"
#include "cActionFinishedEvents.h"
#include "cFireEvents.h"
#include "cZoneEvent.h"
#include "ai/targeting/cAiTargetInfo.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "cAIEventSubscription.h"

// cScriptHost is embedded at +0x20 of the AI character; null stays null (ORIGINAL BUG: the +0x9D8 load then faults).
static inline char* SourceCharacter(cScriptHost* pSource)
{
    return pSource ? (char*)pSource - 0x20 : 0;
}

cAIEvent::cAIEvent(int nType, cScriptHost* pSource)
    : m_nType(nType),
      m_pSource(pSource),
      m_pUnknown3C(0)
{
}

cAIEvent::~cAIEvent()
{
}

// retail 8213FFB0
cObjectApproachingEvent::cObjectApproachingEvent(cScriptHost* pSource, cGameBase* pInstigator, cNonGameBase* pObject)
    : cAIEvent(AIE_OBJECT_APPROACHING, pSource),
      m_pObject(pObject),
      m_pInstigator(pInstigator)
{
}

// retail 821401A8
cEjectedFromVehicleEvent::cEjectedFromVehicleEvent(cScriptHost* pSource, cGameBase* pEjector)
    : cAIEvent(AIE_EJECTED_FROM_VEHICLE, pSource),
      m_pEjector(pEjector)
{
}

// retail 82140298
cInterestingObjectEvent::cInterestingObjectEvent(int nType, cScriptHost* pSource, Fun_Runtime::cSafeDeletablePointer<cNonGameBase> pObject)
    : cAIEvent(nType, pSource),
      m_pObject(pObject)
{
}

// retail 82140388
cFriendlyFireEvent::cFriendlyFireEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cAIEvent(AIE_FRIENDLY_FIRE, pSource),
      m_pEntity(pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140498
cHeardSuspiciousSoundEvent::cHeardSuspiciousSoundEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cAIEvent(AIE_HEARD_SUSPICIOUS_SOUND, pSource),
      m_pEntity(pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140568
cAttackedEvent::cAttackedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cAIEvent(AIE_ATTACKED, pSource),
      m_pEntity(pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140638
cEnemyDetectedEvent::cEnemyDetectedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cAIEvent(AIE_ENEMY_DETECTED, pSource),
      m_pEntity(pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140718
cSoundEvent::cSoundEvent(int nType, cScriptHost* pSource, float fVolume)
    : cAIEvent(nType, pSource),
      m_fVolume(fVolume)
{
}

// retail 821E37A8 (script "RetVolume")
float cSoundEvent::RetVolume() const
{
    return m_fVolume;
}

// The event source's raw pointer (cAIEvent +0x38) addresses its +0x20 sub-object; slot +0x0C of that sub-object's table
// returns a position. PROVISIONAL stand-in interface.
struct cEventSourceSubObject
{
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual Fun_Runtime::Vec3 RetPosition();
};

// Object whose +4 slot tests a class (PROVISIONAL stand-in: the +0x14 sub-object of a cCharacterEntityIF).
struct cEventClassQuery
{
    virtual void Slot00();
    virtual bool IsA(const Fun_Runtime::cClass* pClass);
};

// retail 821E6F78 (no .pdata). The subscription's word at +0x30 selects whose hearing is tested: 0 = the source filter,
// 1 = the subscriber (only if the filter is this event's concern), 2 = anyone, else nobody.
bool cSoundEvent::MatchesSubscription(const cAIEventSubscription* pSubscription)
{
    unsigned int nMode = pSubscription->m_nUserData;
    if (nMode < 1)
    {
        char* pFilter = reinterpret_cast<char*>(pSubscription->m_pSourceFilter.m_pPtr);
        if (pFilter != 0 && reinterpret_cast<cEventClassQuery*>(pFilter + 0x14)->IsA(g_pClass_cCharacterEntityIF)
            && reinterpret_cast<cCharacterEntityIF*>(pFilter - 0x20) != 0)
        {
            return CanHearThisSound(reinterpret_cast<cCharacterEntityIF*>(pFilter - 0x20));
        }
        return false;
    }
    if (nMode == 1)
    {
        if (pSubscription->m_pSourceFilter.m_pPtr != 0
            && Concerns(reinterpret_cast<cNonGameBase*>(pSubscription->m_pSourceFilter.m_pPtr)))
        {
            char* pSubscriber = reinterpret_cast<char*>(pSubscription->m_pSubscriber.m_pPtr);
            if (pSubscriber != 0 && reinterpret_cast<cEventClassQuery*>(pSubscriber + 0x14)->IsA(g_pClass_cCharacterEntityIF)
                && reinterpret_cast<cCharacterEntityIF*>(pSubscriber - 0x20) != 0)
            {
                return CanHearThisSound(reinterpret_cast<cCharacterEntityIF*>(pSubscriber - 0x20));
            }
        }
        return false;
    }
    if (nMode < 3)
    {
        return true;
    }
    return false;
}

// retail 821E70B0 (no .pdata): whether pListener (a cAiPlayer) hears this sound. Its deafness byte (+0x234B of the host
// object behind +0x124) must be below RetDeafnessLODLevel, the listener must be flagged (bit 0 of +0xBB) and not be the
// source, the source must not be an entity cAiPlayer::Unknown82155980 relates to it, and the volume-scaled distance to
// the listener's view point must not exceed the float at +0xF4 of that view point's object.
bool cSoundEvent::CanHearThisSound(cCharacterEntityIF* pListener)
{
    char* pListenerChar = reinterpret_cast<char*>(pListener);
    char* pHost = *reinterpret_cast<char**>(pListenerChar + 0x124);
    char* pHostObject = (pHost != 0) ? pHost - 0x20 : 0;
    // ORIGINAL BUG: a null host at +0x124 is not checked; the byte is read from address 0x234B.
    int nDeafness = *reinterpret_cast<unsigned char*>(pHostObject + 0x234B);
    if (!(nDeafness < RetDeafnessLODLevel()))
    {
        return false;
    }
    char* pListenerSub = (pListener != 0) ? pListenerChar + 0x20 : 0;
    if (((*reinterpret_cast<unsigned char*>(pListenerChar + 0xBB) & 1) == 0) || pListenerSub == reinterpret_cast<char*>(m_pSource.m_pPtr))
    {
        return false;
    }
    char* pSource = reinterpret_cast<char*>(m_pSource.m_pPtr);
    if (pSource != 0 && reinterpret_cast<cEventClassQuery*>(pSource + 0x14)->IsA(g_pClass_cCharacterEntityIF)
        && reinterpret_cast<cCharacterEntityIF*>(pSource - 0x20) != 0)
    {
        if (static_cast<cAiPlayer*>(pListener)->Unknown82155980(reinterpret_cast<cCharacterInterface*>(pSource - 0x20)))
        {
            return false;
        }
    }
    char* pViewPoint = *reinterpret_cast<char**>(pListenerChar + 0x9D4);
    float fRange = *reinterpret_cast<float*>(pViewPoint + 0xF4);
    float fDistance = RetDistance(*reinterpret_cast<const Fun_Runtime::Vec3*>(pViewPoint + 0x110));
    if (fDistance / m_fVolume > fRange)
    {
        return false;
    }
    return true;
}

// retail 821E7200 (no .pdata): the source's object (its +0x20 sub-object pointer minus 0x20), or 0.
cCharacterEntityIF* cSoundEvent::RetInstigator()
{
    char* pSource = reinterpret_cast<char*>(m_pSource.m_pPtr);
    if (pSource != 0)
    {
        return reinterpret_cast<cCharacterEntityIF*>(pSource - 0x20);
    }
    return 0;
}

// retail 821E7218 (no .pdata): the source sub-object's position
Fun_Runtime::Vec3 cSoundEvent::RetScriptPosition() const
{
    return reinterpret_cast<cEventSourceSubObject*>(m_pSource.m_pPtr)->RetPosition();
}

// retail 821E71E8 (no .pdata): only the event's own source
bool cSoundEvent::Concerns(cNonGameBase* pObject)
{
    return reinterpret_cast<void*>(m_pSource.m_pPtr) == reinterpret_cast<void*>(pObject);
}

// retail 821E7258 (no .pdata): distance from the source's position to vecPosition
float cSoundEvent::RetDistance(const Fun_Runtime::Vec3& vecPosition)
{
    Fun_Runtime::Vec3 vSource = RetScriptPosition();
    Fun_Runtime::Vec3 vDelta = vecPosition - vSource;
    return sqrtf(vDelta.X() * vDelta.X() + vDelta.Y() * vDelta.Y() + vDelta.Z() * vDelta.Z());
}

// retail 821E7458 (no .pdata): the source or the attacker
bool cPainVocalEvent::Concerns(cNonGameBase* pObject)
{
    return cSoundEvent::Concerns(pObject) || reinterpret_cast<void*>(m_pAttacker.m_pPtr) == reinterpret_cast<void*>(pObject);
}

// retail 821407C8
cPainVocalEvent::cPainVocalEvent(cScriptHost* pSource, cGameBase* pAttacker, float fVolume)
    : cSoundEvent(AIE_PAIN_VOCAL, pSource, fVolume),
      m_pAttacker(pAttacker)
{
}

// retail 82189AD8
cReachedDestinationEvent::cReachedDestinationEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_REACHED_DESTINATION, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 82189B60
cDodgeFinishedEvent::cDodgeFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_DODGE_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A318
cEquipItemFinishedEvent::cEquipItemFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_EQUIP_ITEM_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A400
cPickupItemFinishedEvent::cPickupItemFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_PICKUP_ITEM_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A488
cPickUpFinishedEvent::cPickUpFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_PICKUP_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A520
cEnterVehicleFinishedEvent::cEnterVehicleFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_ENTER_VEHICLE_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A5D8
cThrowFinishedEvent::cThrowFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_THROW_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A660
cAnimationFinishedEvent::cAnimationFinishedEvent(cScriptHost* pSource, bool bFlag)
    : cAIEvent(AIE_ANIMATION_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = bFlag;
}

// retail 8218A278
cReloadFinishedEvent::cReloadFinishedEvent(cScriptHost* pSource)
    : cAIEvent(AIE_RELOAD_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = true;
}

// retail 821A9768
cExitVehicleFinishedEvent::cExitVehicleFinishedEvent(cScriptHost* pSource)
    : cAIEvent(AIE_EXIT_VEHICLE_FINISHED, pSource)
{
    m_nActionState = *(int*)(*(char**)((char*)SourceCharacter(pSource) + 0x9d8) + 0x94);
    m_bFlag = true;
}

// retail 82148E70
cDiedEvent::cDiedEvent(cScriptHost* pSource, cGameBase* pEntity, int nCause)
    : cAIEvent(AIE_DIED, pSource),
      m_pEntity(pEntity),
      m_nCause(nCause)
{
}

// retail 8269EE58
cZoneEvent::cZoneEvent(eAIEventType nType, cScriptHost* pSource, cGameBase* pEntity, bool bEntered)
    : cAIEvent(nType, pSource),
      m_pEntity(pEntity),
      m_bEntered(bEntered)
{
}

// retail 8269EF00 (PROVISIONAL name)
const char* cZoneEvent::Unknown8269EF00()
{
    return "eZoneEventSubscriptionType";
}

// retail 821E5610
Fun_Runtime::cString cAIEvent::RetDebugString()
{
    Fun_Runtime::cString sResult;
    cScriptHost* pSource = RetSource();
    if (pSource)
    {
        if (pSource->IsA(*g_pClass_cNonGameBase))
        {
            sResult += Fun_Runtime::cString(pSource->RetName());
            sResult += L": ";
        }
        else if (pSource->IsA(*g_pClass_cAiTargetInfo))
        {
            // the first word of the target stack is the target entity; its cScriptHost base is at +0x20
            char* pEntity = *reinterpret_cast<char**>(static_cast<cAiTargetInfo*>(RetSource())->m_pTargetStack);
            sResult += Fun_Runtime::cString(reinterpret_cast<cScriptHost*>(pEntity + 0x20)->RetName());
            sResult += L": ";
        }
    }
    sResult += L": ";
    sResult += Fun_Runtime::cString(RetName());
    return sResult;
}

// retail 821E55B0 (PROVISIONAL name): true when the subscription's source filter is this event's source.
bool cAIEvent::MatchesSubscription(const cAIEventSubscription* pSubscription)
{
    return static_cast<cScriptHost*>(m_pSource) == static_cast<cScriptHost*>(pSubscription->m_pSourceFilter);
}

// ---- adjustor thunks in the secondary vtables of the event classes (PROVISIONAL names): this -= 0x1C, tail-call the deleting destructor ----
extern void* sub_821400C0(void* pThis, unsigned nFlags); // cObjectApproachingEvent::`scalar deleting destructor'
extern void* sub_821408A0(void* pThis, unsigned nFlags); // cPainVocalEvent::`scalar deleting destructor'

// retail 82184820
void* cPainVocalEvent_DtorThunk_82184820(char* pThis, unsigned nFlags)
{
    return sub_821408A0(pThis - 0x1C, nFlags);
}

// retail 82184838
void* cObjectApproachingEvent_DtorThunk_82184838(char* pThis, unsigned nFlags)
{
    return sub_821400C0(pThis - 0x1C, nFlags);
}
