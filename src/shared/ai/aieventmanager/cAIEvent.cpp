// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEvent.cpp (part)
#include "cAIEvent.h"
#include "cNPCEvent.h"

cAIEvent::cAIEvent(int nType, cScriptHost* pSource)
    : m_nType(nType),
      m_pSource(pSource),
      m_pUnknown3C(0)
{
}

cAIEvent::~cAIEvent()
{
}

// retail 82140388
cFriendlyFireEvent::cFriendlyFireEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cNPCEvent(AIE_FRIENDLY_FIRE, pSource, pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140498
cHeardSuspiciousSoundEvent::cHeardSuspiciousSoundEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cNPCEvent(AIE_HEARD_SUSPICIOUS_SOUND, pSource, pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140568
cAttackedEvent::cAttackedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cNPCEvent(AIE_ATTACKED, pSource, pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}

// retail 82140638
cEnemyDetectedEvent::cEnemyDetectedEvent(cScriptHost* pSource, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition)
    : cNPCEvent(AIE_ENEMY_DETECTED, pSource, pEntity)
{
    m_vecPosition.m_Vector.x = vecPosition.m_Vector.x;
    m_vecPosition.m_Vector.y = vecPosition.m_Vector.y;
    m_vecPosition.m_Vector.z = vecPosition.m_Vector.z;
    m_vecPosition.m_Vector.w = 1.0f;
}
