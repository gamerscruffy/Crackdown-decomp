// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.cpp (part)
#include "cAIEvent.h"
#include "physics/vehiclepartnames.h"
#include "cEjectedFromVehicleEvent.h"
#include "cInterestingObjectEvent.h"
#include "cObjectApproachingEvent.h"
#include "cNPCEvent.h"
#include "cSoundEvent.h"
#include "cPainVocalEvent.h"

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

// retail 821407C8
cPainVocalEvent::cPainVocalEvent(cScriptHost* pSource, cGameBase* pAttacker, float fVolume)
    : cSoundEvent(AIE_PAIN_VOCAL, pSource, fVolume),
      m_pAttacker(pAttacker)
{
}
