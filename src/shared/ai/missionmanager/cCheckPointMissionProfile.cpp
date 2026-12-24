// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cCheckPointMissionProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cCheckPointMissionProfile.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"

int cCheckPointMissionProfile::ms_aEffectIds[4]; // retail 82D333A4

// retail 82B0E310: static initialiser registering the class with the RWS class factory (object 82E07350).
RWS_REGISTERCLASS(cCheckPointMissionProfile, 0x18);

void cCheckPointMissionProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cCheckPointMissionProfile";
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
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 8220DBB8 (no .pdata), +0x2C; returns "cCheckPointMissionProfile" (82082FD4).
const char* cCheckPointMissionProfile::RetClassName() const { return "cCheckPointMissionProfile"; }
