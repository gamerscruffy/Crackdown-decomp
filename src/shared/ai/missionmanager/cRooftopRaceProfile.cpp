// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRooftopRaceProfile.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"

int cRooftopRaceProfile::ms_aEffectIds[10]; // retail 82D335D8
float cRooftopRaceProfile::ms_fUnknown;      // retail 82D333D4

// retail 82207DB8 (no .pdata)
const char* cRooftopRaceProfile::RetName() const
{
    return "cRooftopRaceProfile";
}

// retail 82B0DFB0: static initialiser registering the class with the RWS class factory (object 82E07341).
RWS_REGISTERCLASS(cRooftopRaceProfile, 0x18);

// Attribute values are stored little-endian in the packet; the float is rebuilt from the swapped bytes.
static float ReadLittleEndianFloat(float fRaw)
{
    unsigned int nRaw = *reinterpret_cast<unsigned int*>(&fRaw);
    unsigned int nSwapped = (nRaw >> 24) | ((nRaw >> 8) & 0xFF00) | ((nRaw & 0xFF00) << 8) | (nRaw << 24);
    return *reinterpret_cast<float*>(&nSwapped);
}

void cRooftopRaceProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cRooftopRaceProfile";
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
            ms_aEffectIds[8] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 5:
            ms_aEffectIds[4] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 6:
            ms_aEffectIds[5] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 7:
            ms_aEffectIds[6] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 8:
            ms_aEffectIds[7] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 9:
            ms_aEffectIds[9] = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 10:
            ms_fUnknown = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
