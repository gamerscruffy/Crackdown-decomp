// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.cpp (part)
#include "cAIEvent.h"
#include "physics/vehiclepartnames.h"
#include "cEjectedFromVehicleEvent.h"
#include "cInterestingObjectEvent.h"
#include "cObjectApproachingEvent.h"
#include "cNPCEvent.h"
#include "cSoundEvent.h"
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
