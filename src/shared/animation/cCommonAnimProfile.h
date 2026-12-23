// z:\rtw\depts\prog\libraries\shared\animation\ccommonanimprofile.h (part)
// The cProfileData* attribute parsers of the animation profiles (file placement by address range).
#ifndef CCOMMONANIMPROFILE_H
#define CCOMMONANIMPROFILE_H

#include "cAnimationProfile.h"

// Parsers with a two-slot vtable: +0x00 unmodelled (retail 82248318 for Transformation), +0x04 reads one packet.
class cProfileDataTransformation : public cProfileData
{
public:
    cProfileDataTransformation(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82248388
};

class cProfileDataEquipmentPickUp : public cProfileData
{
public:
    cProfileDataEquipmentPickUp(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82241D50
};

class cProfileDataSwimLaunch : public cProfileData
{
public:
    cProfileDataSwimLaunch(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82248188
};

class cProfileDataPropDrop : public cProfileData
{
public:
    cProfileDataPropDrop(cAnimationProfile& profile); // retail 8223B5D0
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223B6B0
};

class cProfileDataPropPickUp : public cProfileData
{
public:
    cProfileDataPropPickUp(cAnimationProfile& profile); // retail 8223B920
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223B9F8
};

class cProfileDataEquipmentThrow : public cProfileData
{
public:
    cProfileDataEquipmentThrow(cAnimationProfile& profile); // retail 822432F8
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822433E0
};

class cProfileDataHand2HandUpper : public cProfileData
{
public:
    cProfileDataHand2HandUpper(cAnimationProfile& profile); // retail 82245E28
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82245F08
};

class cProfileDataLedgeLaunch : public cProfileData
{
public:
    cProfileDataLedgeLaunch(cAnimationProfile& profile); // retail 82232190
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822322A8
};

class cProfileDataPropPickUpFull : public cProfileData
{
public:
    cProfileDataPropPickUpFull(cAnimationProfile& profile); // retail 8223BD38
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223BEE0
};

class cProfileDataPropThrow : public cProfileData
{
public:
    cProfileDataPropThrow(cAnimationProfile& profile); // retail 8223C358
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223C5C8
};

class cProfileDataJumpLaunch : public cProfileData
{
public:
    cProfileDataJumpLaunch(cAnimationProfile& profile); // retail 82227868
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822279B8
};

class cProfileDataEquipmentSwap : public cProfileData
{
public:
    cProfileDataEquipmentSwap(cAnimationProfile& profile); // retail 82242C30
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82242F00
};

class cProfileDataStandTurn : public cProfileData
{
public:
    cProfileDataStandTurn(cAnimationProfile& profile); // retail 822457D8
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822459D0
};

class cProfileDataJumpLand : public cProfileData
{
public:
    cProfileDataJumpLand(cAnimationProfile& profile); // retail 82226570
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82226A98
};

class cProfileDataJump : public cProfileData
{
public:
    cProfileDataJump(cAnimationProfile& profile); // retail 82225738
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82225AB0
};

class cProfileDataPropCarry : public cProfileData
{
public:
    cProfileDataPropCarry(cAnimationProfile& profile); // retail 8223A278
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223AC08
};

class cProfileDataEquipmentCarry : public cProfileData
{
public:
    cProfileDataEquipmentCarry(cAnimationProfile& profile); // retail 82240500
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822411D8
};

class cProfileDataSwim : public cProfileData
{
public:
    cProfileDataSwim(cAnimationProfile& profile); // retail 82247D78
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82247E80

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataCrouch : public cProfileData
{
public:
    cProfileDataCrouch(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82246EA8

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataStand : public cProfileData
{
public:
    cProfileDataStand(cAnimationProfile& profile); // retail 82243F00
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82244A50

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
};

class cProfileDataJumpLandFast : public cProfileData
{
public:
    cProfileDataJumpLandFast(cAnimationProfile& profile); // retail 82227230
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822273A8

    float m_fUnknown04;
    float m_fUnknown08;
    float m_fUnknown0C;
    float m_fUnknown10;
};

class cProfileDataSprint : public cProfileData
{
public:
    cProfileDataSprint(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82247768

    float m_fUnknown04;
    float m_fUnknown08;
};

class cProfileDataRunWalk : public cProfileData
{
public:
    cProfileDataRunWalk(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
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

class cProfileDataEquipmentAimAndFire : public cProfileData
{
public:
    cProfileDataEquipmentAimAndFire(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8223D3B8
};

class cLandVehicleProfileData : public cProfileData
{
public:
    cLandVehicleProfileData(cAnimationProfile& profile); // retail 822372C8
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822380C8
};

class cLedgeProfileData : public cProfileData
{
public:
    cLedgeProfileData(cAnimationProfile& profile); // retail 82233B90
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82234A48
};

class cDamageProfileData : public cProfileData
{
public:
    cDamageProfileData(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 82229590
};

class cDeathProfileData : public cProfileData
{
public:
    cDeathProfileData(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8222BC80
};

class cStunnedProfileData : public cProfileData
{
public:
    cStunnedProfileData(cAnimationProfile& profile); // inlined into the cCommonAnimProfile ctor (retail 82224708), no standalone address
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 8222FBB8
};


class cProfileDataEquipmentReload : public cProfileData
{
public:
    cProfileDataEquipmentReload(cAnimationProfile& profile); // retail 822421F0
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822426E8
};

class cProfileDataHand2HandFull : public cProfileData
{
public:
    cProfileDataHand2HandFull(cAnimationProfile& profile); // retail 822462D0
    virtual void Unknown00();
    virtual void HandleAttributes(cAnimationProfile& profile, const RWS::CAttributePacket& attr); // retail 822464B0
};

#endif // CCOMMONANIMPROFILE_H
