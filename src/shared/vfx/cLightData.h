// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.h (part). The three light attribute handlers; retail defines their
// MakeNew here (the allocations name this header); ours are in cLightData.cpp so the build compares them.
#ifndef CLIGHTDATA_H
#define CLIGHTDATA_H

#include "fundamental/cString.h"
#include "fundamental/Memory.h"
#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Matrix.h"

class cLightData : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 8259F350 (non-virtual here: the base chain is unmodelled)
    cLightData(const RWS::CAttributePacket& attr); // retail 825BBE68

    // retail 8259F2E8
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    // retail 825BBFA0
    virtual void HandleAttributes(const RWS::CAttributePacket& attr);

    unsigned char m_Unknown18[0x140 - 0x18];
};

class cBillboardLightData : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 8259F4F0 (non-virtual here: the base chain is unmodelled)
    __forceinline cBillboardLightData() : m_bUnknown34(false), m_bUnknown68(false)
    {
        for (int i = 0; i < 12; ++i)
        {
            m_fUnknown38[i] = 0.0f;
        }
    }

    // retail 8259F420
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 825BCB00

    Fun_Runtime::cString m_strUnknown18; // +0x18
    bool m_bUnknown34;          // +0x34
    float m_fUnknown38[12];     // +0x38
    bool m_bUnknown68;          // +0x68
};

class cAfterLightData : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 8259F628 (non-virtual here)
    cAfterLightData(const RWS::CAttributePacket& attr); // retail 825BCFB0

    // retail 8259F5C0
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    // retail 825BD0B8
    virtual void HandleAttributes(const RWS::CAttributePacket& attr);

    // member names PROVISIONAL
    Fun_Runtime::cString m_strName;   // +0x18
    bool m_bUnknown34;                // +0x34
    Fun_Runtime::Mtx m_mtx;           // +0x40
    Fun_Runtime::Vec3 m_vUnknown80;   // +0x80
    Fun_Runtime::Vec3 m_vUnknown90;   // +0x90
    Fun_Runtime::Vec3 m_vUnknownA0;   // +0xA0
    float m_fUnknownB0;               // +0xB0
    float m_fUnknownB4;               // +0xB4
    float m_fUnknownB8;               // +0xB8
    float m_fUnknownBC[3];            // +0xBC
    unsigned char m_UnknownC8[4];     // +0xC8
    float m_fUnknownCC[3];            // +0xCC
    unsigned char m_nUnknownDC;       // +0xDC
    Fun_Runtime::Vec3 m_vPosition;    // +0xE0
    Fun_Runtime::Vec3 m_vScale;       // +0xF0
    Fun_Runtime::Vec3 m_vRotation;    // +0x100
};

#endif // CLIGHTDATA_H
