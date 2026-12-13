// z:\rtw\depts\prog\libraries\shared\physics\cCarProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CCARPROFILE_H
#define CCARPROFILE_H

#include "rws/classfactory.h"

class cLandVehicleProfile // PROVISIONAL: not modelled yet
{
public:
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824AC390
};

class cCarProfile : public cLandVehicleProfile
{
public:
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824A92C0 (vtable 820B6140 slot 1)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824A90E8
};

#endif // CCARPROFILE_H
