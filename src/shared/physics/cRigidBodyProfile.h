// z:\rtw\depts\prog\libraries\shared\physics\cRigidBodyProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CRIGIDBODYPROFILE_H
#define CRIGIDBODYPROFILE_H

#include "rws/classfactory.h"

class cRigidBodyProfile
{
public:
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824B0A50 (base chain unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82480190
};

#endif // CRIGIDBODYPROFILE_H
