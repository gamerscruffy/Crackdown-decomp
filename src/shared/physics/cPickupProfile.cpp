// z:\rtw\depts\prog\libraries\shared\physics\cPickupProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cPickupProfile.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"

// retail 824EFB80 (no .pdata)
const char* cPickupProfile::RetName() const
{
    return "cPickupProfile";
}

// retail 82B2C4B8: static initialiser registering the class with the RWS class factory (object 8309E251).
RWS_REGISTERCLASS(cPickupProfile, 0x18);

// retail 82D98F08
int cPickupProfile::ms_aEffectIds[7];

void cPickupProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cPickupProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const RWS::CAttributePacket* pEntry = cursor.m_pEntry;
        switch (pEntry->m_nType)
        {
        case 0:
            ms_aEffectIds[0] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 1:
            ms_aEffectIds[1] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 2:
            ms_aEffectIds[2] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 3:
            ms_aEffectIds[3] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 4:
            ms_aEffectIds[4] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 5:
            ms_aEffectIds[5] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 6:
            ms_aEffectIds[6] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
