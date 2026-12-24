// z:\rtw\depts\prog\libraries\shared\physics\cSixWheelerProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CSIXWHEELERPROFILE_H
#define CSIXWHEELERPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"

class cSixWheelerProfile
{
public:
    const char* RetName() const; // retail 824B1360 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824B12A0
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824B14C0 (non-virtual here: the base chain is unmodelled)
};

#endif // CSIXWHEELERPROFILE_H
