// z:\rtw\depts\prog\libraries\shared\rpg\cSkillPickupProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cSkillPickupProfile.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"

// retail 82547478 (no .pdata)
const char* cSkillPickupProfile::RetName() const
{
    return "cSkillPickupProfile";
}

// retail 82B36040: static initialiser registering the class with the RWS class factory (object 830B8BDB).
RWS_REGISTERCLASS(cSkillPickupProfile, 0x80);

// retail 82548CA8
void cSkillPickupProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cSkillPickupProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            m_fUnknown1C = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 1:
            m_fRadiusSquared = SwapFloat(cursor.m_pEntry->m_Data) * SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 2:
            m_fUnknown20 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 3:
            m_fUnknown24 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 4:
            m_fUnknown28 = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 5:
            m_nUnknown58 = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 6:
            m_nUnknown60 = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 7:
            m_nUnknown68 = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 8:
            m_nUnknown70 = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 9:
            m_nUnknown78 = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 10:
            m_nEffectId5C = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 11:
            m_nEffectId64 = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 12:
            m_nEffectId6C = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 13:
            m_nEffectId74 = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 14:
            m_nEffectId7C = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 15:
            m_nEffectId50 = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        case 16:
            m_nEffectId54 = VFX::cParticleEffectManager::ms_pInstance->RetEffectId(reinterpret_cast<const char*>(cursor.m_pEntry->m_Data));
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    sAlignedVector4 v;
    v.x = 0.0f;
    v.y = m_fUnknown28 * -4.905f; // half of gravity
    v.z = 0.0f;
    m_vUnknown30 = v;
    m_fInverseUnknown28 = 1.0f / m_fUnknown28;
}
