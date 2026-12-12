// z:\rtw\depts\prog\libraries\shared\animation\ccommonanimprofile.h (part)
// The cProfileData* attribute parsers of the animation profiles (file placement by address range).
#ifndef CCOMMONANIMPROFILE_H
#define CCOMMONANIMPROFILE_H

#include "cAnimationProfile.h"

// Parsers with a two-slot vtable: +0x00 unmodelled (retail 82248318 for Transformation), +0x04 reads one packet.
class cProfileDataTransformation
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82248388
};

class cProfileDataEquipmentPickUp
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82241D50
};

class cProfileDataSwimLaunch
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82248188
};

class cProfileDataPropDrop
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223B6B0
};

class cProfileDataPropPickUp
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223B9F8
};

class cProfileDataEquipmentThrow
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822433E0
};

class cProfileDataHand2HandUpper
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82245F08
};

class cProfileDataLedgeLaunch
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822322A8
};

class cProfileDataPropPickUpFull
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223BEE0
};

class cProfileDataPropThrow
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223C5C8
};

class cProfileDataJumpLaunch
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822279B8
};

class cProfileDataEquipmentSwap
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82242F00
};

class cProfileDataStandTurn
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822459D0
};

class cProfileDataJumpLand
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82226A98
};

class cProfileDataJump
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82225AB0
};

class cProfileDataPropCarry
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223AC08
};

class cProfileDataEquipmentCarry
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822411D8
};

class cProfileDataSwim
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82247E80

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataCrouch
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82246EA8

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataStand
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82244A50

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataJumpLandFast
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822273A8

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
    float m_fUnknown10;
};

class cProfileDataSprint
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82247768

    float m_fUnknown04;
    float m_fUnknown08;
};

class cProfileDataRunWalk
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822281B0

    bool m_bUnknown04;
    char m_Unknown05[0x8 - 0x5];
    float m_fUnknown08;
    float m_fUnknown0C;
    float m_fUnknown10;
    float m_fUnknown14;
    float m_fUnknown18;
    float m_fUnknown1C;
};

class cProfileDataEquipmentAimAndFire
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223D3B8
};

class cLandVehicleProfileData
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822380C8
};

class cLedgeProfileData
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82234A48
};

class cDamageProfileData
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82229590
};

class cDeathProfileData
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8222BC80
};

class cStunnedProfileData
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8222FBB8
};

#endif // CCOMMONANIMPROFILE_H

class cProfileDataEquipmentReload
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822426E8
};

class cProfileDataHand2HandFull
{
public:
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822464B0
};
