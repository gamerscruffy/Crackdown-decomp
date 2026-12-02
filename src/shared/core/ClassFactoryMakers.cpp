// Class factory entry points (MakeNew): allocate the object from the class's memory pool and run its constructor
// (the constructors keep their retail names until the classes are decompiled). Sizes, pool and source line are
// taken from the retail allocation call; the object type is a raw stand-in of the right size.
#include "fundamental/Memory.h"
// BYTE BLOCKER: retail does not merge the null/non-null epilogues and does not tail-call the constructor (104 bytes);
// both `if (!p) return 0; return ctor()` (tail call, 100) and `if (p) p = ctor(); return p;` (merged epilogue, 80) miss.

struct sRaw_8213F2E0 { char b[0x90]; };
extern void* sub_82159BF8(void* pMem, int p); // retail 82159BF8
struct cCharacterEntityIF { static void* MakeNew(int p); };
void* cCharacterEntityIF::MakeNew(int p) // retail 8213F2E0
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x3d) sRaw_8213F2E0;
    if (pMem)
        pMem = sub_82159BF8(pMem, p);
    return pMem;
}

struct sRaw_82140AF8 { char b[0x248]; };
extern void* sub_821456C0(void* pMem, int p); // retail 821456C0
struct cAiManager { static void* MakeNew(int p); };
void* cAiManager::MakeNew(int p) // retail 82140AF8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x51) sRaw_82140AF8;
    if (pMem)
        pMem = sub_821456C0(pMem, p);
    return pMem;
}

struct sRaw_82213958 { char b[0xfe0]; };
extern void* sub_8221EAC8(void* pMem, int p); // retail 8221EAC8
struct cCharacterAnimSetManager { static void* MakeNew(int p); };
void* cCharacterAnimSetManager::MakeNew(int p) // retail 82213958
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x54) sRaw_82213958;
    if (pMem)
        pMem = sub_8221EAC8(pMem, p);
    return pMem;
}

struct sRaw_82213A50 { char b[0x5c]; };
extern void* sub_82213C20(void* pMem, int p); // retail 82213C20
struct cAnimationProfile { static void* MakeNew(int p); };
void* cAnimationProfile::MakeNew(int p) // retail 82213A50
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0xec) sRaw_82213A50;
    if (pMem)
        pMem = sub_82213C20(pMem, p);
    return pMem;
}

struct sRaw_822245E8 { char b[0x13c]; };
extern void* sub_82224708(void* pMem, int p); // retail 82224708
struct cCommonAnimProfile { static void* MakeNew(int p); };
void* cCommonAnimProfile::MakeNew(int p) // retail 822245E8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x70) sRaw_822245E8;
    if (pMem)
        pMem = sub_82224708(pMem, p);
    return pMem;
}

struct sRaw_82248560 { char b[0x13c]; };
extern void* sub_82248680(void* pMem, int p); // retail 82248680
struct cCWAnimationProfile { static void* MakeNew(int p); };
void* cCWAnimationProfile::MakeNew(int p) // retail 82248560
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x19) sRaw_82248560;
    if (pMem)
        pMem = sub_82248680(pMem, p);
    return pMem;
}

struct sRaw_82263230 { char b[0x60]; };
extern void* sub_8226F450(void* pMem, int p); // retail 8226F450
struct cAudioBaseProfile { static void* MakeNew(int p); };
void* cAudioBaseProfile::MakeNew(int p) // retail 82263230
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x29) sRaw_82263230;
    if (pMem)
        pMem = sub_8226F450(pMem, p);
    return pMem;
}

struct sRaw_82263328 { char b[0x1e0]; };
extern void* sub_82272AD0(void* pMem, int p); // retail 82272AD0
struct cAudioEngineProfile { static void* MakeNew(int p); };
void* cAudioEngineProfile::MakeNew(int p) // retail 82263328
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x22) sRaw_82263328;
    if (pMem)
        pMem = sub_82272AD0(pMem, p);
    return pMem;
}

struct sRaw_82263580 { char b[0xac]; };
extern void* sub_82278EC8(void* pMem, int p); // retail 82278EC8
struct cAudioWheelsProfile { static void* MakeNew(int p); };
void* cAudioWheelsProfile::MakeNew(int p) // retail 82263580
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x21) sRaw_82263580;
    if (pMem)
        pMem = sub_82278EC8(pMem, p);
    return pMem;
}

struct sRaw_82263938 { char b[0x570]; };
extern void* sub_82274528(void* pMem, int p); // retail 82274528
struct cAudioLandVehicleProfile { static void* MakeNew(int p); };
void* cAudioLandVehicleProfile::MakeNew(int p) // retail 82263938
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x25) sRaw_82263938;
    if (pMem)
        pMem = sub_82274528(pMem, p);
    return pMem;
}

struct sRaw_82263E20 { char b[0x158]; };
extern void* sub_82278988(void* pMem, int p); // retail 82278988
struct cAudioWeaponProfile { static void* MakeNew(int p); };
void* cAudioWeaponProfile::MakeNew(int p) // retail 82263E20
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x1f) sRaw_82263E20;
    if (pMem)
        pMem = sub_82278988(pMem, p);
    return pMem;
}

struct sRaw_82270C28 { char b[0x100]; };
extern void* sub_82271BF0(void* pMem, int p); // retail 82271BF0
struct cAudioEmitterProfile { static void* MakeNew(int p); };
void* cAudioEmitterProfile::MakeNew(int p) // retail 82270C28
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x2a) sRaw_82270C28;
    if (pMem)
        pMem = sub_82271BF0(pMem, p);
    return pMem;
}

struct sRaw_82275400 { char b[0x370]; };
extern void* sub_82275520(void* pMem, int p); // retail 82275520
struct cAudioPointListProfile { static void* MakeNew(int p); };
void* cAudioPointListProfile::MakeNew(int p) // retail 82275400
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x21) sRaw_82275400;
    if (pMem)
        pMem = sub_82275520(pMem, p);
    return pMem;
}

struct sRaw_822840E8 { char b[0x1da0]; };
extern void* sub_82285558(void* pMem, int p); // retail 82285558
struct cVirtualCamera { static void* MakeNew(int p); };
void* cVirtualCamera::MakeNew(int p) // retail 822840E8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x69) sRaw_822840E8;
    if (pMem)
        pMem = sub_82285558(pMem, p);
    return pMem;
}

struct sRaw_822842A0 { char b[0x2c0]; };
extern void* sub_822846A0(void* pMem, int p); // retail 822846A0
struct cCameraManager { static void* MakeNew(int p); };
void* cCameraManager::MakeNew(int p) // retail 822842A0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x2a) sRaw_822842A0;
    if (pMem)
        pMem = sub_822846A0(pMem, p);
    return pMem;
}

struct sRaw_82298018 { char b[0x430]; };
extern void* sub_822D3220(void* pMem, int p); // retail 822D3220
struct cRagdollProfile { static void* MakeNew(int p); };
void* cRagdollProfile::MakeNew(int p) // retail 82298018
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x67) sRaw_82298018;
    if (pMem)
        pMem = sub_822D3220(pMem, p);
    return pMem;
}

struct sRaw_82298090 { char b[0x2a0]; };
extern void* sub_822C1690(void* pMem, int p); // retail 822C1690
struct cCharacterProfile { static void* MakeNew(int p); };
void* cCharacterProfile::MakeNew(int p) // retail 82298090
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x24) sRaw_82298090;
    if (pMem)
        pMem = sub_822C1690(pMem, p);
    return pMem;
}

struct sRaw_82298878 { char b[0x240]; };
extern void* sub_822A60E8(void* pMem, int p); // retail 822A60E8
void* MakeNew_82298878(int p) // retail 82298878
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x68) sRaw_82298878;
    if (pMem)
        pMem = sub_822A60E8(pMem, p);
    return pMem;
}

struct sRaw_82298F08 { char b[0x250]; };
extern void* sub_8229D5E0(void* pMem, int p); // retail 8229D5E0
struct cCwCharacter { static void* MakeNew(int p); };
void* cCwCharacter::MakeNew(int p) // retail 82298F08
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x38) sRaw_82298F08;
    if (pMem)
        pMem = sub_8229D5E0(pMem, p);
    return pMem;
}

struct sRaw_822991B8 { char b[0x350]; };
extern void* sub_8229C420(void* pMem, int p); // retail 8229C420
struct cCwTransCharacter { static void* MakeNew(int p); };
void* cCwTransCharacter::MakeNew(int p) // retail 822991B8
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x24) sRaw_822991B8;
    if (pMem)
        pMem = sub_8229C420(pMem, p);
    return pMem;
}

struct sRaw_8229AE10 { char b[0x108]; };
extern void* sub_822C3108(void* pMem, int p); // retail 822C3108
struct cGenCharProfile { static void* MakeNew(int p); };
void* cGenCharProfile::MakeNew(int p) // retail 8229AE10
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x3f) sRaw_8229AE10;
    if (pMem)
        pMem = sub_822C3108(pMem, p);
    return pMem;
}

struct sRaw_822B7930 { char b[0x78]; };
extern void* sub_822C5EC8(void* pMem, int p); // retail 822C5EC8
struct cGlobalControlsProfile { static void* MakeNew(int p); };
void* cGlobalControlsProfile::MakeNew(int p) // retail 822B7930
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x18) sRaw_822B7930;
    if (pMem)
        pMem = sub_822C5EC8(pMem, p);
    return pMem;
}

struct sRaw_82350C00 { char b[0xa0]; };
extern void* sub_82350C78(void* pMem, int p); // retail 82350C78
struct cGlassWall { static void* MakeNew(int p); };
void* cGlassWall::MakeNew(int p) // retail 82350C00
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x59) sRaw_82350C00;
    if (pMem)
        pMem = sub_82350C78(pMem, p);
    return pMem;
}

struct sRaw_82352C58 { char b[0x240]; };
extern void* sub_823552D8(void* pMem, int p); // retail 823552D8
struct cEquipment { static void* MakeNew(int p); };
void* cEquipment::MakeNew(int p) // retail 82352C58
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x3d) sRaw_82352C58;
    if (pMem)
        pMem = sub_823552D8(pMem, p);
    return pMem;
}

struct sRaw_82352E48 { char b[0x2a0]; };
extern void* sub_82369CA8(void* pMem, int p); // retail 82369CA8
struct cWeapon { static void* MakeNew(int p); };
void* cWeapon::MakeNew(int p) // retail 82352E48
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x28) sRaw_82352E48;
    if (pMem)
        pMem = sub_82369CA8(pMem, p);
    return pMem;
}

struct sRaw_82353410 { char b[0x2c0]; };
extern void* sub_823631B0(void* pMem, int p); // retail 823631B0
struct cGrenade { static void* MakeNew(int p); };
void* cGrenade::MakeNew(int p) // retail 82353410
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x29) sRaw_82353410;
    if (pMem)
        pMem = sub_823631B0(pMem, p);
    return pMem;
}

struct sRaw_82357F68 { char b[0x310]; };
extern void* sub_823616B8(void* pMem, int p); // retail 823616B8
struct cCWWeapon { static void* MakeNew(int p); };
void* cCWWeapon::MakeNew(int p) // retail 82357F68
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x47) sRaw_82357F68;
    if (pMem)
        pMem = sub_823616B8(pMem, p);
    return pMem;
}

struct sRaw_823580B8 { char b[0x610]; };
extern void* sub_8235A8F8(void* pMem, int p); // retail 8235A8F8
struct cCWFirearm { static void* MakeNew(int p); };
void* cCWFirearm::MakeNew(int p) // retail 823580B8
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x35) sRaw_823580B8;
    if (pMem)
        pMem = sub_8235A8F8(pMem, p);
    return pMem;
}

struct sRaw_823582A0 { char b[0xac]; };
extern void* sub_8236A0C0(void* pMem, int p); // retail 8236A0C0
struct cBulletData { static void* MakeNew(int p); };
void* cBulletData::MakeNew(int p) // retail 823582A0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x1a) sRaw_823582A0;
    if (pMem)
        pMem = sub_8236A0C0(pMem, p);
    return pMem;
}

struct sRaw_8235D190 { char b[0x260]; };
extern void* sub_823685A0(void* pMem, int p); // retail 823685A0
struct cHWProjectile { static void* MakeNew(int p); };
void* cHWProjectile::MakeNew(int p) // retail 8235D190
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x66) sRaw_8235D190;
    if (pMem)
        pMem = sub_823685A0(pMem, p);
    return pMem;
}

struct sRaw_8235E2E8 { char b[0x2d0]; };
extern void* sub_82363D90(void* pMem, int p); // retail 82363D90
struct cExplosiveGrenade { static void* MakeNew(int p); };
void* cExplosiveGrenade::MakeNew(int p) // retail 8235E2E8
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x24) sRaw_8235E2E8;
    if (pMem)
        pMem = sub_82363D90(pMem, p);
    return pMem;
}

struct sRaw_82371A60 { char b[0x91980]; };
extern void* sub_82373DD8(void* pMem, int p); // retail 82373DD8
struct cExplosionManager { static void* MakeNew(int p); };
void* cExplosionManager::MakeNew(int p) // retail 82371A60
{
    void* pMem = new((eMemType)0x12, "MakeNew", 0x32) sRaw_82371A60;
    if (pMem)
        pMem = sub_82373DD8(pMem, p);
    return pMem;
}

struct sRaw_8238D7D0 { char b[0xc0]; };
extern void* sub_8238E078(void* pMem, int p); // retail 8238E078
struct cJammerZone { static void* MakeNew(int p); };
void* cJammerZone::MakeNew(int p) // retail 8238D7D0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x15) sRaw_8238D7D0;
    if (pMem)
        pMem = sub_8238E078(pMem, p);
    return pMem;
}

struct sRaw_8238E808 { char b[0xb0]; };
extern void* sub_8238EF60(void* pMem, int p); // retail 8238EF60
struct cRollItGoalZone { static void* MakeNew(int p); };
void* cRollItGoalZone::MakeNew(int p) // retail 8238E808
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x15) sRaw_8238E808;
    if (pMem)
        pMem = sub_8238EF60(pMem, p);
    return pMem;
}

struct sRaw_8239DB88 { char b[0x70]; };
extern void* sub_82399FC8(void* pMem, int p); // retail 82399FC8
struct cNonGameBase { static void* MakeNew(int p); };
void* cNonGameBase::MakeNew(int p) // retail 8239DB88
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x8a) sRaw_8239DB88;
    if (pMem)
        pMem = sub_82399FC8(pMem, p);
    return pMem;
}

struct sRaw_8239DCA0 { char b[0xd0]; };
extern void* sub_82397BB0(void* pMem, int p); // retail 82397BB0
void* MakeNew_8239DCA0(int p) // retail 8239DCA0
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x59) sRaw_8239DCA0;
    if (pMem)
        pMem = sub_82397BB0(pMem, p);
    return pMem;
}

struct sRaw_8239F460 { char b[0xfb80]; };
extern void* sub_823B2350(void* pMem, int p); // retail 823B2350
void* MakeNew_8239F460(int p) // retail 8239F460
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x5f) sRaw_8239F460;
    if (pMem)
        pMem = sub_823B2350(pMem, p);
    return pMem;
}

struct sRaw_823A0F60 { char b[0x80]; };
extern void* sub_823A1060(void* pMem, int p); // retail 823A1060
void* MakeNew_823A0F60(int p) // retail 823A0F60
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x1b) sRaw_823A0F60;
    if (pMem)
        pMem = sub_823A1060(pMem, p);
    return pMem;
}

struct sRaw_823A40F8 { char b[0x1b14]; };
extern void* sub_823A9898(void* pMem, int p); // retail 823A9898
struct cMovableLight { static void* MakeNew(int p); };
void* cMovableLight::MakeNew(int p) // retail 823A40F8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x54) sRaw_823A40F8;
    if (pMem)
        pMem = sub_823A9898(pMem, p);
    return pMem;
}

struct sRaw_823B0548 { char b[0x7c]; };
extern void* sub_823B0EE8(void* pMem, int p); // retail 823B0EE8
struct cScreenCapture { static void* MakeNew(int p); };
void* cScreenCapture::MakeNew(int p) // retail 823B0548
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x15) sRaw_823B0548;
    if (pMem)
        pMem = sub_823B0EE8(pMem, p);
    return pMem;
}

struct sRaw_823FFB00 { char b[0x834]; };
extern void* sub_823FFB78(void* pMem, int p); // retail 823FFB78
struct cHUDDebugMessage { static void* MakeNew(int p); };
void* cHUDDebugMessage::MakeNew(int p) // retail 823FFB00
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x17) sRaw_823FFB00;
    if (pMem)
        pMem = sub_823FFB78(pMem, p);
    return pMem;
}

struct sRaw_8247F710 { char b[0x1e0]; };
extern void* sub_82484068(void* pMem, int p); // retail 82484068
void* MakeNew_8247F710(int p) // retail 8247F710
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x84) sRaw_8247F710;
    if (pMem)
        pMem = sub_82484068(pMem, p);
    return pMem;
}

struct sRaw_8247FD88 { char b[0x108]; };
extern void* sub_8248DC60(void* pMem, int p); // retail 8248DC60
void* MakeNew_8247FD88(int p) // retail 8247FD88
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x108) sRaw_8247FD88;
    if (pMem)
        pMem = sub_8248DC60(pMem, p);
    return pMem;
}

struct sRaw_8247FE80 { char b[0x1f0]; };
extern void* sub_82488C80(void* pMem, int p); // retail 82488C80
struct cDynamicBody { static void* MakeNew(int p); };
void* cDynamicBody::MakeNew(int p) // retail 8247FE80
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x5b) sRaw_8247FE80;
    if (pMem)
        pMem = sub_82488C80(pMem, p);
    return pMem;
}

struct sRaw_8247FFB0 { char b[0x280]; };
extern void* sub_824DDD98(void* pMem, int p); // retail 824DDD98
struct cVehicle { static void* MakeNew(int p); };
void* cVehicle::MakeNew(int p) // retail 8247FFB0
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x255) sRaw_8247FFB0;
    if (pMem)
        pMem = sub_824DDD98(pMem, p);
    return pMem;
}

struct sRaw_82480190 { char b[0x360]; };
extern void* sub_824B08B0(void* pMem, int p); // retail 824B08B0
struct cRigidBodyProfile { static void* MakeNew(int p); };
void* cRigidBodyProfile::MakeNew(int p) // retail 82480190
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x2d) sRaw_82480190;
    if (pMem)
        pMem = sub_824B08B0(pMem, p);
    return pMem;
}

struct sRaw_82480440 { char b[0x930]; };
extern void* sub_824ABFE8(void* pMem, int p); // retail 824ABFE8
struct cLandVehicleProfile { static void* MakeNew(int p); };
void* cLandVehicleProfile::MakeNew(int p) // retail 82480440
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x3e) sRaw_82480440;
    if (pMem)
        pMem = sub_824ABFE8(pMem, p);
    return pMem;
}

struct sRaw_824805B0 { char b[0x290]; };
extern void* sub_824CBE08(void* pMem, int p); // retail 824CBE08
struct cLandVehicle { static void* MakeNew(int p); };
void* cLandVehicle::MakeNew(int p) // retail 824805B0
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0xd5) sRaw_824805B0;
    if (pMem)
        pMem = sub_824CBE08(pMem, p);
    return pMem;
}

struct sRaw_82480BB0 { char b[0x4d0]; };
extern void* sub_824B9690(void* pMem, int p); // retail 824B9690
struct cTransformingCar { static void* MakeNew(int p); };
void* cTransformingCar::MakeNew(int p) // retail 82480BB0
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x4f) sRaw_82480BB0;
    if (pMem)
        pMem = sub_824B9690(pMem, p);
    return pMem;
}

struct sRaw_824812F8 { char b[0x2e0]; };
extern void* sub_8248A0F8(void* pMem, int p); // retail 8248A0F8
struct cStaticBody { static void* MakeNew(int p); };
void* cStaticBody::MakeNew(int p) // retail 824812F8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x26) sRaw_824812F8;
    if (pMem)
        pMem = sub_8248A0F8(pMem, p);
    return pMem;
}

struct sRaw_8249DE78 { char b[0x100]; };
extern void* sub_824A9780(void* pMem, int p); // retail 824A9780
struct cGenVehicleProfile { static void* MakeNew(int p); };
void* cGenVehicleProfile::MakeNew(int p) // retail 8249DE78
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x5b) sRaw_8249DE78;
    if (pMem)
        pMem = sub_824A9780(pMem, p);
    return pMem;
}

struct sRaw_824B17A8 { char b[0x210]; };
extern void* sub_824B1820(void* pMem, int p); // retail 824B1820
struct cCarDamageProfile { static void* MakeNew(int p); };
void* cCarDamageProfile::MakeNew(int p) // retail 824B17A8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x61) sRaw_824B17A8;
    if (pMem)
        pMem = sub_824B1820(pMem, p);
    return pMem;
}

struct sRaw_824CF708 { char b[0x200]; };
extern void* sub_824EC490(void* pMem, int p); // retail 824EC490
struct cStuntZone { static void* MakeNew(int p); };
void* cStuntZone::MakeNew(int p) // retail 824CF708
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x24) sRaw_824CF708;
    if (pMem)
        pMem = sub_824EC490(pMem, p);
    return pMem;
}

struct sRaw_824EB680 { char b[0x1a0]; };
extern void* sub_824EB7A8(void* pMem, int p); // retail 824EB7A8
struct cWaterZone { static void* MakeNew(int p); };
void* cWaterZone::MakeNew(int p) // retail 824EB680
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x22) sRaw_824EB680;
    if (pMem)
        pMem = sub_824EB7A8(pMem, p);
    return pMem;
}

struct sRaw_824EEE08 { char b[0x140]; };
extern void* sub_824EFD98(void* pMem, int p); // retail 824EFD98
struct cPickup { static void* MakeNew(int p); };
void* cPickup::MakeNew(int p) // retail 824EEE08
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x19) sRaw_824EEE08;
    if (pMem)
        pMem = sub_824EFD98(pMem, p);
    return pMem;
}

struct sRaw_82504BA0 { char b[0x200]; };
extern void* sub_825050E8(void* pMem, int p); // retail 825050E8
struct cDebugPlayer { static void* MakeNew(int p); };
void* cDebugPlayer::MakeNew(int p) // retail 82504BA0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x29) sRaw_82504BA0;
    if (pMem)
        pMem = sub_825050E8(pMem, p);
    return pMem;
}

struct sRaw_8250F2E8 { char b[0x110]; };
extern void* sub_82510690(void* pMem, int p); // retail 82510690
struct cPopulationManager { static void* MakeNew(int p); };
void* cPopulationManager::MakeNew(int p) // retail 8250F2E8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x33) sRaw_8250F2E8;
    if (pMem)
        pMem = sub_82510690(pMem, p);
    return pMem;
}

struct sRaw_82516B08 { char b[0x2b0]; };
extern void* sub_8251B250(void* pMem, int p); // retail 8251B250
struct cProp { static void* MakeNew(int p); };
void* cProp::MakeNew(int p) // retail 82516B08
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0xc5) sRaw_82516B08;
    if (pMem)
        pMem = sub_8251B250(pMem, p);
    return pMem;
}

struct sRaw_82520210 { char b[0x2c0]; };
extern void* sub_82521EE8(void* pMem, int p); // retail 82521EE8
struct cHingedProp { static void* MakeNew(int p); };
void* cHingedProp::MakeNew(int p) // retail 82520210
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x21) sRaw_82520210;
    if (pMem)
        pMem = sub_82521EE8(pMem, p);
    return pMem;
}

struct sRaw_82523310 { char b[0x2c0]; };
extern void* sub_825251D0(void* pMem, int p); // retail 825251D0
struct cPrismaticProp { static void* MakeNew(int p); };
void* cPrismaticProp::MakeNew(int p) // retail 82523310
{
    void* pMem = new((eMemType)0x13, "MakeNew", 0x47) sRaw_82523310;
    if (pMem)
        pMem = sub_825251D0(pMem, p);
    return pMem;
}

struct sRaw_82541898 { char b[0x340]; };
extern void* sub_825419B8(void* pMem, int p); // retail 825419B8
struct cSkillProfile { static void* MakeNew(int p); };
void* cSkillProfile::MakeNew(int p) // retail 82541898
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x1b) sRaw_82541898;
    if (pMem)
        pMem = sub_825419B8(pMem, p);
    return pMem;
}

struct sRaw_82547410 { char b[0x80]; };
extern void* sub_82548B58(void* pMem, int p); // retail 82548B58
struct cSkillPickupProfile { static void* MakeNew(int p); };
void* cSkillPickupProfile::MakeNew(int p) // retail 82547410
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x30) sRaw_82547410;
    if (pMem)
        pMem = sub_82548B58(pMem, p);
    return pMem;
}

struct sRaw_8255CB18 { char b[0x4b8]; };
extern void* sub_8255E348(void* pMem, int p); // retail 8255E348
struct cScriptManager { static void* MakeNew(int p); };
void* cScriptManager::MakeNew(int p) // retail 8255CB18
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x52) sRaw_8255CB18;
    if (pMem)
        pMem = sub_8255E348(pMem, p);
    return pMem;
}

struct sRaw_82565148 { char b[0x90]; };
extern void* sub_82565B88(void* pMem, int p); // retail 82565B88
struct cTimeOfDay { static void* MakeNew(int p); };
void* cTimeOfDay::MakeNew(int p) // retail 82565148
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x58) sRaw_82565148;
    if (pMem)
        pMem = sub_82565B88(pMem, p);
    return pMem;
}

struct sRaw_825932E8 { char b[0x4a0]; };
extern void* sub_82599EF0(void* pMem, int p); // retail 82599EF0
struct cVehicleTrainer { static void* MakeNew(int p); };
void* cVehicleTrainer::MakeNew(int p) // retail 825932E8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x78) sRaw_825932E8;
    if (pMem)
        pMem = sub_82599EF0(pMem, p);
    return pMem;
}

struct sRaw_8259F0B8 { char b[0x120]; };
extern void* sub_825AFC00(void* pMem, int p); // retail 825AFC00
struct cRenderToTextureManager { static void* MakeNew(int p); };
void* cRenderToTextureManager::MakeNew(int p) // retail 8259F0B8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0xc) sRaw_8259F0B8;
    if (pMem)
        pMem = sub_825AFC00(pMem, p);
    return pMem;
}

struct sRaw_8259F270 { char b[0x3d0]; };
extern void* sub_825A76E0(void* pMem, int p); // retail 825A76E0
struct cOutlines { static void* MakeNew(int p); };
void* cOutlines::MakeNew(int p) // retail 8259F270
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x5e) sRaw_8259F270;
    if (pMem)
        pMem = sub_825A76E0(pMem, p);
    return pMem;
}

struct sRaw_8259F2E8 { char b[0x140]; };
extern void* sub_825BBE68(void* pMem, int p); // retail 825BBE68
struct cLightData { static void* MakeNew(int p); };
void* cLightData::MakeNew(int p) // retail 8259F2E8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x26) sRaw_8259F2E8;
    if (pMem)
        pMem = sub_825BBE68(pMem, p);
    return pMem;
}

struct sRaw_8259F5C0 { char b[0x110]; };
extern void* sub_825BCFB0(void* pMem, int p); // retail 825BCFB0
void* MakeNew_8259F5C0(int p) // retail 8259F5C0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0xe9) sRaw_8259F5C0;
    if (pMem)
        pMem = sub_825BCFB0(pMem, p);
    return pMem;
}

struct sRaw_825A7278 { char b[0x3f0]; };
extern void* sub_825E01D0(void* pMem, int p); // retail 825E01D0
struct cParticleEffectManager { static void* MakeNew(int p); };
void* cParticleEffectManager::MakeNew(int p) // retail 825A7278
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0xff) sRaw_825A7278;
    if (pMem)
        pMem = sub_825E01D0(pMem, p);
    return pMem;
}

struct sRaw_825AB238 { char b[0x168]; };
extern void* sub_825AB360(void* pMem, int p); // retail 825AB360
struct cAgencyVision { static void* MakeNew(int p); };
void* cAgencyVision::MakeNew(int p) // retail 825AB238
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0xc) sRaw_825AB238;
    if (pMem)
        pMem = sub_825AB360(pMem, p);
    return pMem;
}

struct sRaw_825B0A98 { char b[0x350]; };
extern void* sub_825B0CC0(void* pMem, int p); // retail 825B0CC0
struct cSkidMarks { static void* MakeNew(int p); };
void* cSkidMarks::MakeNew(int p) // retail 825B0A98
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x44) sRaw_825B0A98;
    if (pMem)
        pMem = sub_825B0CC0(pMem, p);
    return pMem;
}

struct sRaw_825B6900 { char b[0x1c0]; };
extern void* sub_825B6A28(void* pMem, int p); // retail 825B6A28
struct cTracers { static void* MakeNew(int p); };
void* cTracers::MakeNew(int p) // retail 825B6900
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x2b) sRaw_825B6900;
    if (pMem)
        pMem = sub_825B6A28(pMem, p);
    return pMem;
}

struct sRaw_825B87A8 { char b[0x5b70]; };
extern void* sub_825B9590(void* pMem, int p); // retail 825B9590
struct cGlobalLightManager { static void* MakeNew(int p); };
void* cGlobalLightManager::MakeNew(int p) // retail 825B87A8
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x73) sRaw_825B87A8;
    if (pMem)
        pMem = sub_825B9590(pMem, p);
    return pMem;
}

struct sRaw_825CC298 { char b[0x430]; };
extern void* sub_825CCCC0(void* pMem, int p); // retail 825CCCC0
struct cWater { static void* MakeNew(int p); };
void* cWater::MakeNew(int p) // retail 825CC298
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x140) sRaw_825CC298;
    if (pMem)
        pMem = sub_825CCCC0(pMem, p);
    return pMem;
}

struct sRaw_825D4F08 { char b[0x168]; };
extern void* sub_825D5B38(void* pMem, int p); // retail 825D5B38
struct cAmbientVFXManager { static void* MakeNew(int p); };
void* cAmbientVFXManager::MakeNew(int p) // retail 825D4F08
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x20) sRaw_825D4F08;
    if (pMem)
        pMem = sub_825D5B38(pMem, p);
    return pMem;
}

struct sRaw_825D58C0 { char b[0x80]; };
extern void* sub_825D68E0(void* pMem, int p); // retail 825D68E0
struct cAmbientVFXSpawner { static void* MakeNew(int p); };
void* cAmbientVFXSpawner::MakeNew(int p) // retail 825D58C0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x20) sRaw_825D58C0;
    if (pMem)
        pMem = sub_825D68E0(pMem, p);
    return pMem;
}

struct sRaw_826032C0 { char b[0x4530]; };
extern void* sub_82603B68(void* pMem, int p); // retail 82603B68
struct cWorldManager { static void* MakeNew(int p); };
void* cWorldManager::MakeNew(int p) // retail 826032C0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x2f) sRaw_826032C0;
    if (pMem)
        pMem = sub_82603B68(pMem, p);
    return pMem;
}

struct sRaw_82603420 { char b[0x330]; };
extern void* sub_82606690(void* pMem, int p); // retail 82606690
struct cStaticEnvironment { static void* MakeNew(int p); };
void* cStaticEnvironment::MakeNew(int p) // retail 82603420
{
    void* pMem = new((eMemType)0xe, "MakeNew", 0x3b) sRaw_82603420;
    if (pMem)
        pMem = sub_82606690(pMem, p);
    return pMem;
}

struct sRaw_8269EDD0 { char b[0x108]; };
extern void* sub_826A3E08(void* pMem, int p); // retail 826A3E08
struct cZoneManager { static void* MakeNew(int p); };
void* cZoneManager::MakeNew(int p) // retail 8269EDD0
{
    void* pMem = new((eMemType)0x10, "MakeNew", 0x24) sRaw_8269EDD0;
    if (pMem)
        pMem = sub_826A3E08(pMem, p);
    return pMem;
}
