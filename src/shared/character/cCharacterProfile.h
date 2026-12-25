// z:\rtw\depts\prog\libraries\shared\character\cCharacterProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CCHARACTERPROFILE_H
#define CCHARACTERPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Vector.h"
#include "fundamental/cString.h"

// retail 82710430 PROVISIONAL name: stores the named message's event in pEvent and links it to the handler.
extern void RegisterAndLinkMsg(void* pLinks, void* pEvent, const char* pName, const char* pType);

class cCharacterProfile : public RWS::CAttributeHandler
{
public:
    cCharacterProfile(const RWS::CAttributePacket& attr); // retail 822C1690
    const char* RetName() const; // retail 822980F8 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82298090
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 822C1AC0

    // PROVISIONAL offset-based names.
    char m_Unknown18[0x100 - 0x18];
    float m_fUnknown100;
    float m_fUnknown104;
    float m_fUnknown108;
    float m_fUnknown10C;
    float m_fUnknown110;
    float m_fUnknown114;
    float m_fUnknown118;
    float m_fUnknown11C;
    float m_fUnknown120;
    float m_fUnknown124;
    float m_fUnknown128;
    float m_fUnknown12C;
    float m_fUnknown130;
    float m_fUnknown134;
    float m_fUnknown138;
    float m_fUnknown13C;
    float m_fUnknown140;
    char m_Unknown144[0x148 - 0x144];
    float m_fUnknown148;
    float m_fUnknown14C;
    float m_fUnknown150;
    float m_fUnknown154;
    float m_fUnknown158;
    float m_fUnknown15C;
    float m_fUnknown160;
    float m_fUnknown164;
    float m_fUnknown168;
    float m_fUnknown16C;
    float m_fUnknown170;
    float m_fUnknown174;
    float m_fUnknown178;
    float m_fUnknown17C;
    float m_fUnknown180;
    float m_fUnknown184;
    float m_fUnknown188;
    float m_fUnknown18C;
    float m_fUnknown190;
    float m_fUnknown194;
    float m_fUnknown198;
    float m_fUnknown19C;
    float m_fUnknown1A0;
    float m_fUnknown1A4;
    float m_fUnknown1A8;
    float m_fUnknown1AC;
    float m_fUnknown1B0;
    float m_fUnknown1B4;
    float m_fUnknown1B8;
    float m_fUnknown1BC;
    float m_fUnknown1C0;
    float m_fUnknown1C4;
    float m_fUnknown1C8;
    float m_fUnknown1CC;
    float m_fUnknown1D0;
    float m_fUnknown1D4;
    float m_fUnknown1D8;
    char m_Unknown1DC[0x1E0 - 0x1DC];
    float m_fUnknown1E0;
    float m_fUnknown1E4;
    float m_fUnknown1E8;
    float m_fUnknown1EC;
    float m_fUnknown1F0;
    float m_fUnknown1F4;
    float m_fUnknown1F8;
    float m_fUnknown1FC;
    float m_fUnknown200;
    char m_Unknown204[0x208 - 0x204];
    float m_fUnknown208;
    float m_fUnknown20C;
    float m_fUnknown210;
    float m_fUnknown214;
    float m_fUnknown218;
    float m_fUnknown21C;
    float m_fUnknown220;
    float m_fUnknown224;
    float m_fUnknown228;
    float m_fUnknown22C;
    int m_nUnknown230;
    float m_fUnknown234;
    float m_fUnknown238;
    float m_fUnknown23C;
    float m_fUnknown240;
    int m_nUnknown244;
    int m_nUnknown248;
    float m_fUnknown24C;
    float m_fUnknown250;
    float m_fUnknown254;
    int m_nUnknown258;
    float m_fUnknown25C;
    Fun_Runtime::Vec3 m_vUnknown260;
    Fun_Runtime::cString m_sUnknown270;
    int m_nUnknown28C;
};

#endif // CCHARACTERPROFILE_H
