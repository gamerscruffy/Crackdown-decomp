// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.h (part). The three light attribute handlers; retail defines their
// MakeNew here (the allocations name this header); ours are in cLightData.cpp so the build compares them.
#ifndef CLIGHTDATA_H
#define CLIGHTDATA_H

#include "fundamental/cString.h"
#include "fundamental/Memory.h"
#include "rws/classfactory.h"
#include "rws/attributes.h"

class cLightData : public RWS::CAttributeHandler
{
public:
    cLightData(const RWS::CAttributePacket& attr); // retail 825BBE68 declared only

    // retail 8259F2E8
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    unsigned char m_Unknown18[0x140 - 0x18];
};

class cBillboardLightData : public RWS::CAttributeHandler
{
public:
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
    cAfterLightData(const RWS::CAttributePacket& attr); // retail 825BCFB0 declared only

    // retail 8259F5C0
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    unsigned char m_Unknown18[0x110 - 0x18];
};

#endif // CLIGHTDATA_H
