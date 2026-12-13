// z:\rtw\depts\prog\libraries\shared\physics\cLandVehicleProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CLANDVEHICLEPROFILE_H
#define CLANDVEHICLEPROFILE_H

#include "rws/classfactory.h"

class cLandVehicleProfile
{
public:
    cLandVehicleProfile(const RWS::CAttributePacket& attr); // retail 824ABFE8 (base chain unmodelled: raw stores)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82480440
};

#endif // CLANDVEHICLEPROFILE_H
