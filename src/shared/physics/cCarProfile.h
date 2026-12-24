// z:\rtw\depts\prog\libraries\shared\physics\cCarProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CCARPROFILE_H
#define CCARPROFILE_H

#include "rws/classfactory.h"
#include "rws/message.h"
#include "gameobjectmanager/cNonGameBase.h"

class cLandVehicleProfile : public cNonGameBase // PROVISIONAL: members not modelled yet
{
public:
    virtual ~cLandVehicleProfile(); // retail 824AC2D8
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824AC390

    unsigned char m_Unknown100[0x930 - 0x100];
};

class cCarProfile : public cLandVehicleProfile
{
public:
    const char* RetName() const; // retail 824A91A0 (non-virtual here: the base chain is unmodelled)
    virtual ~cCarProfile(); // retail 824A91B0 (deleting)
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824A92C0 (vtable 820B6140 slot 1)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 824A90E8

    RWS::CEventId m_PublishEvent; // +0x930 PROVISIONAL name
};

#endif // CCARPROFILE_H
