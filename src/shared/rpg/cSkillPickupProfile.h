// z:\rtw\depts\prog\libraries\shared\rpg\cSkillPickupProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CSKILLPICKUPPROFILE_H
#define CSKILLPICKUPPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"

__declspec(align(16)) struct sAlignedVector4
{
    float x, y, z, w;
};

class cSkillPickupProfile : public RWS::CAttributeHandler
{
public:
    cSkillPickupProfile(); // retail 82548B58 (inlined into MakeNew 82547410 as a separate call)
    virtual ~cSkillPickupProfile(); // retail 82548C28 (deleting)
    // retail 82DE3FA0 PROVISIONAL name. Declared only: the constructor stores this, the destructor clears it.
    static cSkillPickupProfile* ms_pInstance;
    const char* RetName() const; // retail 82547478 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82547410
    virtual void HandleAttributes(const RWS::CAttributePacket& attr);          // retail 82548CA8

    // Member names PROVISIONAL.
    float m_fRadiusSquared;      // +0x18
    float m_fUnknown1C;          // +0x1C
    float m_fUnknown20;          // +0x20
    float m_fUnknown24;          // +0x24
    float m_fUnknown28;          // +0x28
    float m_fInverseUnknown28;   // +0x2C
    sAlignedVector4 m_vUnknown30; // +0x30
    unsigned char m_Unknown40[0x50 - 0x40];
    int m_nEffectId50;           // +0x50
    int m_nEffectId54;           // +0x54
    unsigned int m_nUnknown58;   // +0x58
    int m_nEffectId5C;           // +0x5C
    unsigned int m_nUnknown60;   // +0x60
    int m_nEffectId64;           // +0x64
    unsigned int m_nUnknown68;   // +0x68
    int m_nEffectId6C;           // +0x6C
    unsigned int m_nUnknown70;   // +0x70
    int m_nEffectId74;           // +0x74
    unsigned int m_nUnknown78;   // +0x78
    int m_nEffectId7C;           // +0x7C
};

#endif // CSKILLPICKUPPROFILE_H
