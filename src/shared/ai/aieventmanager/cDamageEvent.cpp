// PROVISIONAL owner file: no retail path evidence (source_paths.txt has no damage-event .cpp); chosen by address only (821E75xx,
// the vtables around 821E74A8-821E7778 sit in the AI event range). Part: exposed damage enums only so far.
#include "script/cExposeObject.h"
#include "ai/aieventmanager/cDamageEvent.h"
#include "fundamental/cString.h"

// PROVISIONAL class names: exposed enums (one cExposeObject subclass per enum).
class cExposedEnum_eDamageType : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821E7578 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821E75E8
};

class cExposedEnum_eDamageImpactType : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821E7588 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821E7720
};

class cExposedEnum_eDamageSpecialEffect : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821E7598 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821E7778
};

const char* cExposedEnum_eDamageType::RetName() const { return "eDamageType"; }

void cExposedEnum_eDamageType::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nDefault", 8, 0.0f);
    ExposeSetTableNumber(this, L, "nWater", 6, 1.0f);
    ExposeSetTableNumber(this, L, "nFall", 5, 2.0f);
    ExposeSetTableNumber(this, L, "nCollision", 10, 3.0f);
    ExposeSetTableNumber(this, L, "nAgencyVehicleCollision", 23, 4.0f);
    ExposeSetTableNumber(this, L, "nTransformationBlast", 20, 5.0f);
    ExposeSetTableNumber(this, L, "nFire", 5, 6.0f);
    ExposeSetTableNumber(this, L, "nExplosion", 10, 7.0f);
    ExposeSetTableNumber(this, L, "nFighting", 9, 8.0f);
    ExposeSetTableNumber(this, L, "nFirearms", 9, 9.0f);
}

const char* cExposedEnum_eDamageImpactType::RetName() const { return "eDamageImpactType"; }

void cExposedEnum_eDamageImpactType::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nNormal", 7, 0.0f);
    ExposeSetTableNumber(this, L, "nHighImpact", 11, 2.0f);
}

const char* cExposedEnum_eDamageSpecialEffect::RetName() const { return "eDamageSpecialEffect"; }

void cExposedEnum_eDamageSpecialEffect::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nNone", 5, 0.0f);
    ExposeSetTableNumber(this, L, "nHeadShot", 9, 1.0f);
    ExposeSetTableNumber(this, L, "nArmShot", 8, 2.0f);
    ExposeSetTableNumber(this, L, "nLegShot", 8, 3.0f);
    ExposeSetTableNumber(this, L, "nPetrolCapShot", 14, 4.0f);
    ExposeSetTableNumber(this, L, "nTyreShot", 9, 5.0f);
    ExposeSetTableNumber(this, L, "nVehiclePassengerShot", 21, 6.0f);
    ExposeSetTableNumber(this, L, "nVehicleFirearm", 15, 7.0f);
}

extern float g_f820722CC; // retail 820722CC (1.0f)

// retail 82148D58 (PROVISIONAL signature, see the header)
cDamageEvent::cDamageEvent(cScriptHost* pSource, int nAttacker, float fDamage, const void* pPosition, const void* pDirection,
                           int nUnknown80, int nUnknown78, int nUnknown70)
    : cAIEvent(8, pSource),
      m_pAttacker(nAttacker ? reinterpret_cast<cScriptHost*>(nAttacker + 0x20) : 0)
{
    m_nUnknown50 = nUnknown80;
    m_nUnknown54 = nUnknown78;
    m_fDamage = fDamage;
    m_nUnknown58 = nUnknown70;
    const float* pPos = static_cast<const float*>(pPosition);
    m_vPosition[0] = pPos[0];
    m_vPosition[1] = pPos[1];
    m_vPosition[2] = pPos[2];
    m_vPosition[3] = g_f820722CC;
    const float* pDir = static_cast<const float*>(pDirection);
    m_vDirection[0] = pDir[0];
    m_vDirection[1] = pDir[1];
    m_vDirection[2] = pDir[2];
    m_vDirection[3] = g_f820722CC;
}

extern void sub_821E8A98(Fun_Runtime::cString* pOut, const wchar_t* pFormat, int nValue); // cString::Printf

// retail 821E7D50: cAIEvent's string plus the amount (+0x5C) and type (+0x50)
Fun_Runtime::cString cDamageEvent::RetDebugString()
{
    Fun_Runtime::cString sResult = cAIEvent::RetDebugString();
    sResult += L" Amount: ";
    sResult += Fun_Runtime::cString(*reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x5C));
    sResult += L" Type: ";
    Fun_Runtime::cString sType;
    sub_821E8A98(&sType, L"%i", *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x50));
    sResult += sType;
    return sResult;
}

// retail 821E75A8 (script "RetAmount")
float cDamageEvent::RetAmount() const
{
    return m_fDamage;
}

// retail 821E75B0 (PROVISIONAL name): the direction vector at +0x70 (w comes from a constant)
Fun_Runtime::Vec3 cDamageEvent::RetDirection() const
{
    return Fun_Runtime::Vec3(m_vDirection[0], m_vDirection[1], m_vDirection[2]);
}

// retail 821E75D8 (PROVISIONAL name): byte at +0x50
unsigned char cDamageEvent::Unknown821E75D8() const
{
    return *(reinterpret_cast<const unsigned char*>(this) + 0x50);
}

// retail 821E75E0 (PROVISIONAL name): byte at +0x51
unsigned char cDamageEvent::Unknown821E75E0() const
{
    return *(reinterpret_cast<const unsigned char*>(this) + 0x51);
}
