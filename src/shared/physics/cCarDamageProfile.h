// z:\rtw\depts\prog\libraries\shared\physics\cCarDamageProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CCARDAMAGEPROFILE_H
#define CCARDAMAGEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Vector.h"
#include "fundamental/cString.h"

// retail 82710430 PROVISIONAL name: stores the named message's event in pEvent and links it to the handler.
extern void RegisterAndLinkMsg(void* pLinks, void* pEvent, const char* pName, const char* pType);

class cCarDamageProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 824B1810 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824B17A8
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824B1AD0

    // PROVISIONAL offset-based names.
    char m_Unknown18[0x20 - 0x18];
    int m_nUnknown20;
    char m_Unknown24[0x28 - 0x24];
    bool m_bUnknown28;
    char m_Unknown29[0x30 - 0x29];
    float m_fUnknown30;
    float m_fUnknown34;
    char m_Unknown38[0x40 - 0x38];
    Fun_Runtime::Vec3 m_vUnknown40;
    Fun_Runtime::Vec3 m_vUnknown50;
    float m_fUnknown60;
    float m_fUnknown64;
    float m_fUnknown68;
    char m_Unknown6C[0x70 - 0x6C];
    float m_fUnknown70;
    char m_Unknown74[0x80 - 0x74];
    float m_fUnknown80;
    float m_fUnknown84;
    char m_Unknown88[0x90 - 0x88];
    Fun_Runtime::Vec3 m_vUnknown90;
    Fun_Runtime::Vec3 m_vUnknownA0;
    float m_fUnknownB0;
    float m_fUnknownB4;
    float m_fUnknownB8;
    char m_UnknownBC[0xC0 - 0xBC];
    float m_fUnknownC0;
    char m_UnknownC4[0xD0 - 0xC4];
    float m_fUnknownD0;
    float m_fUnknownD4;
    char m_UnknownD8[0xE0 - 0xD8];
    Fun_Runtime::Vec3 m_vUnknownE0;
    Fun_Runtime::Vec3 m_vUnknownF0;
    float m_fUnknown100;
    float m_fUnknown104;
    float m_fUnknown108;
    char m_Unknown10C[0x110 - 0x10C];
    float m_fUnknown110;
    char m_Unknown114[0x120 - 0x114];
    float m_fUnknown120;
    float m_fUnknown124;
    char m_Unknown128[0x130 - 0x128];
    Fun_Runtime::Vec3 m_vUnknown130;
    Fun_Runtime::Vec3 m_vUnknown140;
    float m_fUnknown150;
    float m_fUnknown154;
    float m_fUnknown158;
    char m_Unknown15C[0x160 - 0x15C];
    float m_fUnknown160;
    char m_Unknown164[0x170 - 0x164];
    float m_fUnknown170;
    float m_fUnknown174;
    char m_Unknown178[0x180 - 0x178];
    Fun_Runtime::Vec3 m_vUnknown180;
    Fun_Runtime::Vec3 m_vUnknown190;
    float m_fUnknown1A0;
    float m_fUnknown1A4;
    float m_fUnknown1A8;
    char m_Unknown1AC[0x1B0 - 0x1AC];
    float m_fUnknown1B0;
    float m_fUnknown1B4;
    char m_Unknown1B8[0x1C0 - 0x1B8];
    Fun_Runtime::Vec3 m_vUnknown1C0;
    Fun_Runtime::Vec3 m_vUnknown1D0;
    float m_fUnknown1E0;
    float m_fUnknown1E4;
    float m_fUnknown1E8;
    char m_Unknown1EC[0x1F0 - 0x1EC];
    float m_fUnknown1F0;
    float m_fUnknown1F4;
    float m_fUnknown1F8;
    float m_fUnknown1FC;
    float m_fUnknown200;
    float m_fUnknown204;
};

#endif // CCARDAMAGEPROFILE_H
