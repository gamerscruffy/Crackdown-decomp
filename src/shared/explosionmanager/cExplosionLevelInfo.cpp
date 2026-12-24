// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionLevelInfo.cpp (part: only MakeNew so far)
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "rws/attributes.h"

#include "cExplosionLevelInfo.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"

extern char Vtbl_8209DE70[]; // retail 8209DE70
extern float g_af820722DC[]; // retail 820722DC: [-4] 1.0f, [-1644] 5.0f, [364] 10.0f, [0] 0.0f
extern float g_af82C3E364[]; // retail 82C3E364: [0] read as int (0), [4] 0.0f
// Retail vtable 8209DE70; the class's own virtuals are not decompiled here, so one stands in to give it a vtable.
struct sHandler_82371B08 : public RWS::CAttributeHandler
{
    int m_n18;
    float m_f1c, m_f20, m_f24, m_f28, m_f2c, m_f30, m_f34, m_f38;
    int m_n3c;
    float m_f40, m_f44, m_f48, m_f4c, m_f50;
    int m_n54;
    char m_Pad58[8];
    virtual void Virtual_08() {}
    __forceinline sHandler_82371B08()
    {
        float one = g_af820722DC[-4];
        float five = g_af820722DC[-1644];
        float ten = g_af820722DC[364];
        float zero = g_af820722DC[0];
        m_n18 = 0;
        m_f1c = one;
        m_f20 = one;
        m_f24 = five;
        m_f28 = g_af82C3E364[4];
        m_f2c = g_af82C3E364[4];
        m_f30 = g_af82C3E364[4];
        m_f34 = ten;
        m_f38 = five;
        m_n3c = *(int*)&g_af82C3E364[0];
        m_f40 = zero;
        m_f44 = zero;
        m_f48 = zero;
        m_f50 = g_af82C3E364[4];
        m_n54 = -1;
    }
};
RWS::CAttributeHandler* ExplosionManager::cExplosionLevelInfo::MakeNew(const RWS::CAttributePacket& attr) // retail 82371B08
{
    return new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\explosionmanager\\cExplosionLevelInfo.h", 0x44) sHandler_82371B08;
}

// Attribute values are stored little-endian in the packet.
static unsigned int ReadLittleEndianInt(unsigned int nRaw)
{
    return (nRaw >> 24) | ((nRaw >> 8) & 0xFF00) | ((nRaw & 0xFF00) << 8) | (nRaw << 24);
}

static float ReadLittleEndianFloat(float fRaw)
{
    unsigned int nSwapped = ReadLittleEndianInt(*reinterpret_cast<unsigned int*>(&fRaw));
    return *reinterpret_cast<float*>(&nSwapped);
}

namespace ExplosionManager
{

// retail 823733A0
void cExplosionLevelInfo::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cExplosionLevelInfo";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const RWS::CAttributePacket* pEntry = cursor.m_pEntry;
        switch (pEntry->m_nType)
        {
        case 0:
            m_nLevel = ReadLittleEndianInt(pEntry->m_Data[0]);
            break;
        case 1:
            m_fExplosionTime = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 9:
            m_fVFXScale = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 5:
            m_fAccumulationRadius = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 6:
            m_fDamageRadius = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 11:
            m_fDecalRadius = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 2:
            m_fMaxDamage = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 3:
            m_fMinDamage = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 4:
            m_fMaxForce = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        case 8:
            m_nExplosionEffectLevel = ReadLittleEndianInt(pEntry->m_Data[0]);
            break;
        case 7:
            m_vDirectionOffset = RWS::ReadEntryVector(*pEntry);
            break;
        case 10:
            m_nWaterExplosionVFXID = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)pEntry->m_Data);
            break;
        case 12:
            m_fExplosionSoundVolume = ReadLittleEndianFloat(*(const float*)pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }

    if (attr.m_nNextOffset == 0 && attr.m_nType == 0x20000000 && g_ppExplosionLevelTable)
        g_ppExplosionLevelTable[m_nLevel + 0x48] = this;
}

// retail 82371BF0 (no .pdata)
const char* cExplosionLevelInfo::RetName() const
{
    return "cExplosionLevelInfo";
}

} // namespace ExplosionManager
