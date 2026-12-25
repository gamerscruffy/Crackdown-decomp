// z:\rtw\depts\prog\libraries\shared\character\cGlobalControlsProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CGLOBALCONTROLSPROFILE_H
#define CGLOBALCONTROLSPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"

class cGlobalControlsProfile : public RWS::CAttributeHandler
{
public:
    cGlobalControlsProfile(); // retail 822C5EC8 (also stores this in the singleton pointer 82DE258C)
    const char* RetName() const; // retail 822B7998 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 822B7930
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 822C6050

    bool m_bUnknown18;              // +0x18
    float m_fUnknown1C;             // +0x1C
    float m_fUnknown20;             // +0x20
    float m_fUnknown24;             // +0x24
    float m_fUnknown28;             // +0x28
    unsigned int m_nUnknown2C[4];   // +0x2C (milliseconds from seconds)
    float m_fUnknown3C;             // +0x3C
    float m_fUnknown40;             // +0x40
    float m_fUnknown44;             // +0x44
    float m_fUnknown48;             // +0x48
    unsigned int m_nUnknown4C;      // +0x4C
    float m_fUnknown50;             // +0x50
    float m_fUnknown54;             // +0x54
    float m_fUnknown58;             // +0x58
    float m_fUnknown5C;             // +0x5C
    float m_fUnknown60;             // +0x60
    float m_fUnknown64;             // +0x64
    float m_fUnknown68;             // +0x68
    float m_fUnknown6C;             // +0x6C
    float m_fUnknown70;             // +0x70
    float m_fUnknown74;             // +0x74
};

#endif // CGLOBALCONTROLSPROFILE_H
