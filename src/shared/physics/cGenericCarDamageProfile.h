// z:\rtw\depts\prog\libraries\shared\physics\cGenericCarDamageProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CGENERICCARDAMAGEPROFILE_H
#define CGENERICCARDAMAGEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/cString.h"

namespace GOM { class cObjectPrototype; }

class cGenericCarDamageProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 824B2528 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824B2460
    virtual void HandleAttributes(const RWS::CAttributePacket& attr);          // retail 824B25D8

    GOM::cObjectPrototype* m_pPrototype18; // +0x18 PROVISIONAL names: looked up from m_Name20 / m_Name3C
    GOM::cObjectPrototype* m_pPrototype1C; // +0x1C
    Fun_Runtime::cStringc m_Name20;        // +0x20
    Fun_Runtime::cStringc m_Name3C;        // +0x3C
    float m_f58;                           // +0x58 (the packet's value times 0.01)
};

#endif // CGENERICCARDAMAGEPROFILE_H
