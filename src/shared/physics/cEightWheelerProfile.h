// z:\rtw\depts\prog\libraries\shared\physics\cEightWheelerProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CEIGHTWHEELERPROFILE_H
#define CEIGHTWHEELERPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"

class cEightWheelerProfile
{
public:
    const char* RetName() const; // retail 824A9430 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824A9370
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824A9590 (non-virtual here: the base chain is unmodelled)
};

#endif // CEIGHTWHEELERPROFILE_H
