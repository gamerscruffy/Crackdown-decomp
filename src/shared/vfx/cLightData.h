// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CLIGHTDATA_H
#define CLIGHTDATA_H

#include "rws/classfactory.h"

class cLightData
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8259F2E8
};

class cBillboardLightData
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8259F420
};

class cAfterLightData
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8259F5C0
};

#endif // CLIGHTDATA_H
