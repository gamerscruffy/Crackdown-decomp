// z:\rtw\depts\prog\libraries\shared\physics\cLandVehicleProfile.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CLANDVEHICLEPROFILE_H
#define CLANDVEHICLEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"

class cLandVehicleProfile
{
public:
    const char* RetName() const; // retail 824804A8 (non-virtual here: the base chain is unmodelled)
    cLandVehicleProfile(const RWS::CAttributePacket& attr); // retail 824ABFE8 (base chain unmodelled: raw stores)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82480440
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 824AC390
    // PROVISIONAL name: fills the transmission data (type, gear ratios as an hkArray, shift settings).
    void HandleTransmissionAttributes(int nType, RWS::CAttributeCursor& cursor); // retail 824ACF10
    // PROVISIONAL name: purpose unknown; the group is tallied in +0x824.
    void HandleCountedAttributes(int nType, RWS::CAttributeCursor& cursor); // retail 824AF728
    // PROVISIONAL name: the engine data it fills has the layout of Havok's default brake (per wheel: torque, pedal
    // input to block, handbrake flag).
    void HandleDriveAttributes(int nType, RWS::CAttributeCursor& cursor); // PROVISIONAL name, retail 824ADC80
    void HandleMiscAttributes(int nType, RWS::CAttributeCursor& cursor); // PROVISIONAL name, retail 824AFC00
    void HandleWheelAttributes(int nType, RWS::CAttributeCursor& cursor); // PROVISIONAL name, retail 824AEC08
    void HandleAttributeGroup22(int nType, RWS::CAttributeCursor& cursor); // PROVISIONAL name, retail 824AD428 (types 22-26)
    void HandleBrakeAttributes(int nType, RWS::CAttributeCursor& cursor); // retail 824AD920
    float Unknown824804B8() const; // PROVISIONAL name, retail 824804B8
    void Unknown824B0798(); // PROVISIONAL name, retail 824B0798: clears the bytes at +0x79C/+0x79D
};

#endif // CLANDVEHICLEPROFILE_H
