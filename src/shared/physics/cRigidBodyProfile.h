// z:\rtw\depts\prog\libraries\shared\physics\cRigidBodyProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CRIGIDBODYPROFILE_H
#define CRIGIDBODYPROFILE_H

#include "rws/classfactory.h"

class cRigidBodyProfile
{
public:
    void Unknown82480188(unsigned char nValue); // retail 82480188 PROVISIONAL name: stores the byte at +0x11DC
    const char* RetName() const; // retail 824801F8 (non-virtual here: the base chain is unmodelled)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824B0A50 (base chain unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82480190
};

#endif // CRIGIDBODYPROFILE_H
