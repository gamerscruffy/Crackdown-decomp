// z:\rtw\depts\prog\libraries\shared\ai\cCharacterEntityIF.h (partial)
#ifndef CCHARACTERENTITYIF_H
#define CCHARACTERENTITYIF_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Vector.h"
#include "ai/targeting/cAiTargetStack.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "character/cCharacterInterface.h"
#include "gameobjectmanager/cNonGameBase.h" // sFloat3
#include "ai/agents/cWanderAgents.h"          // sAnimID

extern Fun_Runtime::cClass* g_pClass_cVehicle; // retail 8309E218 (cVehicle.cpp)
extern Fun_Runtime::cClass* g_pClass_cProp;    // retail 830A771C (cProp.cpp)
extern Fun_Runtime::cClass* g_pClass_cCharacterEntityIF; // retail 82DEC6E0

class cMission;
class cPatrol;
class cGameBase;
class cDynamicBody;
namespace CHARACTER
{
    class cCharacter;
}
namespace AI
{
    class cAgent;
    class cMoveAgent;
}

// PROVISIONAL class name: the view point object at cCharacterEntityIF +0x9D4 (+0xE0 viewing angle, +0xE4 its cosine,
// +0xE8 range, +0x100 direction, +0x110 position). Not modelled; only the call below is declared.
class cAiViewPoint
{
public:
    // retail 82160698, PROVISIONAL name, declared only: line of sight to the target.
    bool IsVisible(const class cScriptHost* pTarget);
    // retail 821607A0, PROVISIONAL name, declared only: within fRange and inside the cone.
    bool IsPositionInViewCone(const Fun_Runtime::Vec3& vPosition, float fRange) const;
    // PROVISIONAL names: the cosine of the viewing angle (+0xE4) and the viewing character (+0x128).
    float RetCosViewingAngle() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0xE4); }
    class cCharacterInterface* RetViewer() const { return *reinterpret_cast<class cCharacterInterface* const*>(reinterpret_cast<const char*>(this) + 0x128); }
};

#include "ai/cPointLockQuery.h"

// PROVISIONAL name: a script method's hidden result, the number of values it left on the Lua stack.
struct sScriptReturnCount
{
    explicit sScriptReturnCount(int nCount) : m_nCount(nCount) {}
    int m_nCount;
};

// PROVISIONAL name: the damage record the damage slots receive; only the members retail reads are named.
struct sDamageReport
{
    unsigned char m_Unknown00[0x10];
    unsigned char m_Unknown10[0x10]; // +0x10 a vector (82154650 passes its address on)
    unsigned char m_Unknown20[0x10]; // +0x20 likewise
    unsigned char m_Unknown30[0x60 - 0x30];
    float m_fDamage;               // +0x60
    unsigned char m_Unknown64[4];
    int m_nAttacker;               // +0x68 a cGameBase pointer; retail tests it with a signed compare
    unsigned char m_Unknown6C[4];
    int m_nUnknown70;              // +0x70
    unsigned char m_Unknown74[4];
    int m_nUnknown78;              // +0x78
    unsigned char m_Unknown7C[4];
    int m_nUnknown80;              // +0x80 damage type; 6 posts no event
};

// PROVISIONAL name: the record the +0x1414 region of which names who did it; only +0x141C is read.
struct sKillReport
{
    unsigned char m_Unknown00[0x141C];
    char* m_pAttackerHost; // +0x141C a cGameBase's +0x20 base, or null
};

// retail 82140E00, PROVISIONAL name: flattened unit direction of the vector at the rooftop info's +0x10.
Fun_Runtime::Vec3 RetRooftopDirection(const void* pRooftopInfo);
extern float g_82DEBF60; // retail 82DEBF60, initialised by 82AFAAC0 (HandSmall23.cpp)

// retail 82494600, PROVISIONAL name and signature, declared only: whether something blocks the line vFrom..vTo.
bool IsLineBlocked(const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTo, unsigned int nFilter, int nUnknown4,
                   int nUnknown5, int nUnknown6, int nUnknown7);

class cCharacterEntityIF
{
public:
    const Fun_Runtime::cClass& RetClass() const; // retail 8213F260 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8213F270 (non-virtual here)
    // retail 82154428: cNonGameBase::Init override (vtable +0x44; non-virtual here, base chain unmodelled)
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype);
    void OnSetOnFire(cGameBase* pEntity); // retail 82154888, PROVISIONAL name
    void OnEndFire();                     // retail 82154968, PROVISIONAL name
    void OnKilled(const sKillReport* pReport); // retail 82154A00, PROVISIONAL name
    // retail 82154650, PROVISIONAL name: the base of cAiPlayer's damage slot.
    void OnDamageReceived(const sDamageReport* pReport);
    void OnDied(const sDamageReport* pReport); // retail 821546F8, PROVISIONAL name
    // retail 82154B10 / 82154C00, PROVISIONAL names: post an interesting-object event (the safe pointer comes by value).
    void OnInterestingObject(Fun_Runtime::cSafeDeletablePointer<cNonGameBase> pObject);
    void OnInterestingObjectBasicReaction(Fun_Runtime::cSafeDeletablePointer<cNonGameBase> pObject);
    bool QueryTargetValue(char* pHost, char* pTarget, char* pCtx, float* pOut); // retail 82155E58, PROVISIONAL name
    bool QueryHostVisibility(char* pHost, float* pOut); // retail 82155BB8, PROVISIONAL name
    // The prototype MakeNew builds (0x90 bytes; cPlayer's and cAiPlayer's prototypes derive from it). Vtable 8207C058:
    // HandleAttributes 82159C58, Init 82150BF8 (cAiPlayer's prototype table 8207C0E4 has the same slot); secondary
    // table 820BF55C (the streaming client's, shared by every prototype).
    class cCharacterEntityIFPrototype : public cCharacterInterface::cCharacterInterfacePrototype
    {
    public:
        cCharacterEntityIFPrototype(const RWS::CAttributePacket& attr); // retail 82159BF8 (out of line)
        // retail 82159C58: calls the base, then reads +0x80 from every type 0 attribute (byte-swapped).
        virtual void HandleAttributes(const RWS::CAttributePacket& attr);
        // retail 82150BF8: returns the word at 82DEA470.
        virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);

        float m_fUnknown80;                   // +0x80 default 2.0 (attribute 0)
        unsigned char m_Unknown84[0x90 - 0x84];
    };

    // retail 8213F2E0 (defined in the header: the allocation names cCharacterEntityIF.h, line 61)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_Prototype, __FILE__, 61) cCharacterEntityIFPrototype(attr);
    }
    // retail 82151088. Builds the class descriptor on first use: class ID 1521, size 0xAB0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213F358 (no .pdata)

    void Unknown8214CC08(int nA, int nB); // retail 8214CC08 PROVISIONAL name: stores the wander parameters at +0x9C8/+0x9CC/+0x9D0
    void Unknown82159F50(void** ppMission); // retail 82159F50 PROVISIONAL name: stores the handle at +0xB4 and SetMission(*handle); null clears +0xA94/+0xA90/+0xB4
    void SetMission(cMission* pMission); // retail 82159F78 PROVISIONAL name

    // retail 82155BB8, PROVISIONAL name, declared only (not decompiled: 672 bytes; tests the target's class IDs, calls
    // 82155E58 / 82160698 and a raycast 82494600). this = the observer's cGameBase minus 0x20; pTarget is the target
    // cGameBase (0 gives false); pOut is a 16-byte result buffer. Returns whether the observer can see the target.
    bool CanSee(cGameBase* pTarget, void* pOut);

    // retail 82159258, PROVISIONAL name (cCharacterEntityIF.cpp asserts "pRooftopInfo"):
    // true when vPosition lies below the rooftop info's point and in front of it (dot product against 82DEBF60);
    // this is not read. cAiTargetInfo::CanLeanOverWall passes the target's centre.
    bool CanLeanOverWall(void* pRooftopInfo, const Fun_Runtime::Vec3& vPosition);

    // Script methods (registered by 82151130), names are retail's script names.
    void ProtectPosition(float fUnknownF0, sFloat3 vPosition, float fUnknownE0);       // retail 821585D0
    void ProtectObject(float fUnknownF0, cGameBase* pObject, float fUnknownE0);        // retail 82158630
    void Panic(bool bUnknown, sFloat3 vPosition, float fUnknown);                      // retail 821586E0
    void SetDriveParrams(int n1, float f1, int n2, float f2, float f3, float f4, int n3); // retail 821588B8
    void EquipItem(cGameBase* pItem, int nUnknown); // retail 821583B8
    void Chase(bool bUnknown, cScriptHost* pTarget, sFloat3 vPosition, float fUnknown); // retail 821589B8
    void SetRooftopPoint(class cInfo* pPoint);        // retail 821593B8
    void TeleportToNamedLocation(const char* pName);  // retail 82159510
    void DriveTrafficVehicle();                 // retail 82158748
    void SetGlobalGraphTracking(bool bEnabled); // retail 82159148
    void StopGlobalGraphTracking();             // retail 821591B0, PROVISIONAL name
    Fun_Runtime::Vec3 RetHeadingDirection();                                    // retail 82155720
    Fun_Runtime::Vec3 RetPosFromYaw(float fDistance, float fYaw);                // retail 82156FE0
    Fun_Runtime::Vec3 RetPosFromDirection(float fDistance, sFloat3 vDirection);  // retail 82157068
    Fun_Runtime::Vec3 RetPosAwayFromObject(cNonGameBase* pObject);               // retail 82157130
    cAiTargetInfo* AddTargetWithPosition(cScriptHost* pTarget, sFloat3 vPosition, unsigned int nFlags); // retail 8213F500
    cAiTargetInfo* AddTargetPosition(sFloat3 vPosition, unsigned int nFlags);                           // retail 8213F550
    cAiTargetInfo* PushTargetWithPosition(cScriptHost* pTarget, sFloat3 vPosition, unsigned int nFlags); // retail 8213F5F0
    cAiTargetInfo* PushTargetPosition(sFloat3 vPosition, unsigned int nFlags);                          // retail 8213F668
    bool CanLeanOverWall(void* pRooftopInfo, sFloat3 vPosition);                                        // retail 8213F848
    bool IsPositionInViewCone(sFloat3 vPosition);                                                       // retail 8213F480
    void SetViewingAngle(float fDegrees);                                                               // retail 82155A18
    bool IsTargetInRange(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget); // retail 82159830
    bool IsTargetTooClose(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget); // retail 821598C0
    bool IsTargetAreaClear(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget); // retail 82159970
    bool IsTargetPathClear(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget); // retail 82159A20
    bool IsTargetBlocked(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget);   // retail 82159AD0
    bool IsTargetBlocked(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget,
                         Fun_Runtime::Vec3& vHit, int& nHit, char& nSurface); // retail 821597B8
    bool CanAttackTarget(cDynamicBody* pEquipment, cGameBase* pTarget, sFloat3 vFrom, sFloat3 vTarget, unsigned int nFlags,
                         bool bCheck); // retail 82159B88
    bool CanAttackTarget(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget,
                         unsigned int nFlags, bool bCheck); // retail 821595B8
    // retail 82157E20: script "SetCharacterState".
    void SetCharacterState(unsigned int nState);
    // retail 82158188: script "SetMovementType": stores the type and sets the speed from the character's range.
    void SetMovementType(unsigned char nMovementType);
    // retail 82157EE0: script "SetScaledMovementSpeed": picks speed and type from the distance to the top target.
    void SetScaledMovementSpeed(float fNearDistance, float fFarDistance, float fRandomSpeed);
    // retail 82158318, PROVISIONAL name, declared only: hands the speed to the movement agent and view point.
    void SetMovementSpeed(float fSpeed);
    void SetWanderFleeAvoidPosition(Fun_Runtime::Vec3 vPosition) const; // retail 821579C0 (script)
    bool IsInViewCone(void* pHost); // retail 8213F4D0 (script)
    void AddTarget(cScriptHost* pTarget, unsigned int nFlags); // retail 8213F4F8 (script)
    float RetViewingAngle(); // retail 8213F408 (script)
    void SetCharacterStateProfileFromID(int nArg); // retail 82157EB8 (script)
    void SetSpawnTrafficIDs(int nArg); // retail 821588A0 (script)
    void SetDriveStyles(int nArg); // retail 82158958 (script)
    void SetTrafficInternalState(int nArg); // retail 82158968 (script)
    float Unknown821557B8() const; // retail 821557B8 PROVISIONAL name: float +4 of ((+0x9D4)->+0xCC) scaled by a constant
    void Unknown82155598(); // retail 82155598 PROVISIONAL name: clears the byte +0x140 of the object at +0x9D4 and pops inactive entries unless +0x12C is set
    void Unknown82158B18(void* pLinked, int nFlag); // retail 82158B18 PROVISIONAL name: sets byte +0x7F of the +0x9D8 component, then cActionLink_Set on host+0x1430
    void Unknown82158B40(); // retail 82158B40 PROVISIONAL name: clears byte +0x7F of the +0x9D8 component, then cActionLink_Clear on host+0x1430
    bool Unknown82155688() const; // retail 82155688 PROVISIONAL name
    unsigned char Unknown8213F040() const; // retail 8213F040 PROVISIONAL name: byte at +0x14C
    void Unknown8214CC18(int nValue); // retail 8214CC18 PROVISIONAL name: sets the word at +0xAE8
    const char* Unknown8213FD28() const; // retail 8213FD28 PROVISIONAL name: c_str of the std::string at +0xAAC
    void Unknown82155600(); // retail 82155600 PROVISIONAL name: as Unknown82155628 but vtable slot 0x48
    void Unknown82155628(); // retail 82155628 PROVISIONAL name: calls vtable slot 0x4C of the brain's +0x170 object when it is also the +0x90 object
    bool Unknown82155650(); // retail 82155650 PROVISIONAL name: see the .cpp
    int Unknown8213FDD0() const; // retail 8213FDD0 PROVISIONAL name: word at +0xAE8
    void Unknown8213FBB0(void* pTarget); // retail 8213FBB0 PROVISIONAL name: re-points the safe pointer node at +0xB50 to pTarget+0x20 (null stays null)
    int Unknown8213FE00(); // retail 8213FE00 PROVISIONAL name: tail-calls vslot 0xF8 of the host object
    bool Unknown82158998() const; // retail 82158998 PROVISIONAL name: (+0x9D8) fields +0x170 and +0x90 are equal
    void Unknown821594E8(); // retail 821594E8 PROVISIONAL name: clears +0xA84 when +0xA88 is 0, then ticks the target stack (+0x994)
    // PROVISIONAL names: vtable 8207B900 slots whose bodies forward to a virtual of the host object at +0x124 (or read it).
    bool Unknown8213EE40() const;      // retail 8213EE40: host at +0x124 is non-null
    int Unknown8213EE58();             // retail 8213EE58: host vslot 0xA4
    int Unknown8213EE80();             // retail 8213EE80: host vslot 0xB4
    int Unknown8213EF00();             // retail 8213EF00: host vslot 0xBC
    int Unknown8213EFA0();             // retail 8213EFA0: host vslot 0xA0
    int Unknown8213EFC8();             // retail 8213EFC8: host vslot 0x4B0
    int Unknown8213EFF0();             // retail 8213EFF0: host vslot 0x4B8
    unsigned char Unknown8213F3D8() const; // retail 8213F3D8: byte at +0x9DD
    unsigned char Unknown8213F3E0() const; // retail 8213F3E0: byte at +0x9DE
    bool Unknown82158C88(const void* pObject) const; // retail 82158C88: +0x9D4 equals pObject
    void Unknown821555C8();            // retail 821555C8: empty
    void Unknown821555D0();            // retail 821555D0 PROVISIONAL name: clears bit 0 of the byte at +0xBB, then tail-calls vslot 0x6C of the object at +0xA0 if set (vtable 8207B900 slot +0x68)
    Fun_Runtime::Vec3 Unknown8213EEA8() const; // retail 8213EEA8 PROVISIONAL name: returns (by hidden pointer) the result of vslot 0xC of the interface linked at +0x104

    // retail 822B7570 / 822B75C0 (script names), declared only; inherited from cCharacterInterface in retail.
    bool IsEnemy(cCharacterInterface* pOther);
    bool IsFriend(cCharacterInterface* pOther);

    // retail 82155F38: script "RetNearestVisibleEnemy".
    cCharacterInterface* RetNearestVisibleEnemy();
    // retail 82156708: script "RetNearestCarriableObject".
    cGameBase* RetNearestCarriableObject(float fRadius) const;
    // retail 82156870: script "RetCarriableStationaryProps"; returns one table of the props found.
    sScriptReturnCount RetCarriableStationaryProps(bool bIncludeOwned, sFloat3 vPosition, float fRadius, float fMaxHeight);
    bool IsVehicleUsable(cGameBase* pVehicle); // retail 82158810 PROVISIONAL name
    // retail 82156B18: script "RetVehicleForJacking".
    cGameBase* RetVehicleForJacking(float fRadius, float fMaxSpeed);
    // retail 82156CE0: script "RetNearestValuableProp".
    cGameBase* RetNearestValuableProp(float fRadius, float fMinValue);
    // retail 82156E58: script "RetNearestObjectOfType" (a prototype name).
    cGameBase* RetNearestObjectOfType(float fRadius, const char* pTypeName) const;

    void OnEjectedFromVehicle(cGameBase* pVehicle);    // retail 82155528 (PROVISIONAL name)
    void SetGameImportance(eGameImportance eImportance); // retail 821556C0 (PROVISIONAL name)

    // PROVISIONAL name: the character behind the host at +0x124.
    CHARACTER::cCharacter* RetCharacter() const;

    // Movement script methods (registered by 82151130).
    void PatrolTo(sFloat3 vPosition);                                          // retail 821571F0
    void MoveTo(sFloat3 vPosition, bool bUsePrecision, float fStuckTimeout);   // retail 821573A0
    void MoveAndFace(sFloat3 vPosition, bool bUsePrecision, float fStuckTimeout);   // retail 82157428
    void MoveAndReload(sFloat3 vPosition, bool bUsePrecision, float fStuckTimeout); // retail 821574B0
    void UpperBodyAnimateAndMove(sFloat3 vPosition);                           // retail 82157D98
    void MoveAndPrimaryFire(sFloat3 vPosition, float fSuppressingFireTime, bool bFaceTargetWhenNotFiring,
                            bool bUsePrecision, float fStuckTimeout);                  // retail 82157648
    void Flee(bool b1, sFloat3 vPosition, float f1, int n1, float f2, bool b2, bool b3); // retail 82157700
    void WanderFlee(bool bWander, bool b1, float f1);                                  // retail 82157930
    void Wander(bool bWander);                                                         // retail 82157B20
    void LocalWander(bool b1, sFloat3 vPosition, float f1);                            // retail 82157B88
    void FollowPatrol(cPatrol* pPatrol, int n1, int n2, int n3, cGameBase* pTarget, float f1); // retail 82157278
    void MoveToAndEnterVehicle(cGameBase* pVehicle, int nDoorSelection);                       // retail 82157538
    void MoveToAndPickUpItem(cGameBase* pObject);                                              // retail 821575A8
    void SetIntelliFleeLookBehindAnim(bool bUse, sAnimID lookAnim, sAnimID turnAnim, float fMinTime,
                                      float fMaxTime);                                         // retail 82157808
    void SetIntelliFleeCowerAnim(sAnimID startAnim, sAnimID loopAnim, sAnimID endAnim);        // retail 82157880
    void SetWanderFleeLookBehindAnim(bool bUse, sAnimID lookAnim, sAnimID turnAnim, float fMinTime,
                                     float fMaxTime);                                          // retail 82157A60
    void SetIntelliFleePanicAnim(sAnimID panicAnim);                           // retail 82157900
    void SetWanderFleeAvoidObject(cGameBase* pObject);                         // retail 82157A08
    void Dodge(bool bUnknownED, bool bUnknownEC);                              // retail 821586C8
    unsigned char RetMovementType() const;                                     // retail 8213F750
    void SetPerceptionOptions(int nOptions);                                   // retail 821557D8
    int RetMaxAiToAiVisibilityLevel() const;                                   // retail 8213F838
    cAiTargetInfo* RetTargetInfo() const;                                    // retail 8213F6F0
    int RetTargetStackSize() const;                                          // retail 8213F728
    cAiTargetInfo* FindTargetInfo(cScriptHost* pTarget);                     // retail 8213F6E8
    bool IsSpawnedByCrowdSystem() const;                                     // retail 8213F8A8
    cMission* RetNPCOwner() const;                                           // retail 8213F8B0
    void PopTarget();                                                        // retail 8213F6E0
    cGameBase* RetKiller() const;                                            // retail 8213F890
    const char* RetName() const;                                             // retail 8213F348 (non-virtual here: the base chain is unmodelled)
    void Idle();                                                        // retail 821571D0
    void IntelliFlee(float f1, float f2, float f3, float f4);           // retail 82157778 (script "IntelliFlee"; PROVISIONAL params)
    void ResetIntelliFleeTimeout();                                     // retail 821577A0 (script "ResetIntelliFleeTimeout")
    void SetBulletSoundLODDeafnessEnabled(bool bEnabled); // retail 8213F478 (script)
    int RetCharacterState();                              // retail 8213F760 (script)
    float RetHeight();                                    // retail 821557A8 (script)
    void SetCloseAttackStandingAttack1Anim(int nAnimID, float fA, float fB); // retail 821584B0 (script)
    void SetCloseAttackStandingAttack2Anim(int nAnimID, float fA, float fB); // retail 821584F8 (script)
    void SetCloseAttackRunningAnimationIDs(int nAnimID, float fA, float fB); // retail 82158540 (script)
    void SetCloseAttackStompAnimationIDs(int nAnimID, float fA, float fB); // retail 82158588 (script)
    void* RetUpperbodyAnimationParams(); // retail 8213F4D8 (script)
    void* RetFullbodyAnimationParams(); // retail 8213F4E0 (script)
    bool IsPlayingUpperBodyAnimation(); // retail 8213F4E8 (script)
    bool IsPlayingFullBodyAnimation(); // retail 8213F4F0 (script)
    void PrimaryFire(float fValue); // retail 82157AF0 (script)
    void SecondaryFire(float fValue); // retail 82157B00 (script)
    void Face(float fValue); // retail 821587F8 (script)
    void StopUpperBodyAnimation(); // retail 82157C90 (script)
    void SetNextTrafficInternalState(int nState); // retail 82158978 (script)
    int RetTrafficInternalState(); // retail 82158988 (script)
    void DropImmediately(); // retail 82158B68 (script)
    void ExitVehicleImmediately(); // retail 82158B78 (script)
    void CrouchImmediately(); // retail 82158B88 (script)
    void SetCheckTargetAreaClear(bool bFlag); // retail 8213F8C0 (script)
    void SetCheckTargetPathClear(bool bFlag); // retail 8213F8C8 (script)
    void SetCheckTargetBlocked(bool bFlag); // retail 8213F8D0 (script)
    bool IsCheckingTargetTooClose(); // retail 8213F8D8 (script)
    bool IsCheckingTargetAreaClear(); // retail 8213F8E0 (script)
    bool IsCheckingTargetPathClear(); // retail 8213F8E8 (script)
    bool IsCheckingTargetBlocked(); // retail 8213F8F0 (script)
    void SetGuardRadius(float fRadius); // retail 8213FBA8 (script)
    void SetMapStatus(int nStatus); // retail 8213FCC0 (script)
    bool IsSpeaking();                                      // retail 8213FB68 (script)
    void SetGuardPosition(Fun_Runtime::Vec3 vPos);          // retail 8213FC80 (script)
    char* RetOwnedVehicle();                                // retail 8213FDE8 (script)
    void Speak(int nId);                                    // retail 8214D310 (script)
    void ShoutPain(int nUnused, int nId);                   // retail 8214D350 (script)
    void ShoutPainAudio(int nA, int nUnused, int nB);       // retail 8214D370 (script)
    void SpeakHeadshot(int nUnused, int nId);   // retail 8214D398 (script)
    void SpeakHeadshotAudio(int nA, int nUnused, int nB);   // retail 8214D3B8 (script)
    void ShoutEnemyWarning(int nUnused, int nId);   // retail 8214D3E0 (script)
    void ShoutEnemyWarningAudio(int nA, int nUnused, int nB);   // retail 8214D400 (script)
    void ShoutGrenadeWarning(int nUnused, int nId);   // retail 8214D428 (script)
    int RetTeamSide();                                      // retail 8213F178 (script)
    float RetFullHealth();                                  // retail 8213F018 (script)
    bool IsCrouching();                                     // retail 8213F048 (script)
    int RetCarriedObject();                                 // retail 8213F070 (script)
    int RetCharacterTarget();                                // retail 8213F0D0 (script)
    int RetTarget();                             // retail 821A0C48 (script)
    unsigned char RetVehicleSeatID();            // retail 821A0C70 (script)
    int RetObjectTarget();                       // retail 82189A68 (script)
    int RetCombatTarget();                       // retail 82189A90 (script)
    bool IsEquipmentInInventory(int nEquipment); // retail 82189AB8 (script)
    int RetCurrentPrimaryEquipment();                       // retail 8213F0F8 (script)
    bool IsCurrentSecondaryEquipmentEquiped();              // retail 8213F118 (script)
    bool IsVehicleDriver();                                 // retail 8213F138 (script)
    int RetEquipmentFromPosition(int nPosition);            // retail 821EBB20 (script)
    int RetCurrentSecondaryEquipment();                     // retail 821EBB40 (script)
    int RetInventorySize();                                 // retail 821EBB60 (script)
    bool IsVehiclePassenger();                              // retail 821FAC20 (script)
    bool RetTriggerEventFlag(int nMask);                    // retail 8214DD40 (script)
    int RetBossInfo(); // retail 8213FE28 (script)
    int RetGuardBossInfo(); // retail 8213FE30 (script)
    void SetGuardBossInfo(int nInfo); // retail 82150DA0 (script)
    bool Unknown82150DA8(); // retail 82150DA8 PROVISIONAL
    bool Unknown82150DE0(); // retail 82150DE0 PROVISIONAL
    bool Unknown82150E38(); // retail 82150E38 PROVISIONAL
    void Unknown82150E70(void* pTarget); // retail 82150E70 PROVISIONAL
    int RetMapStatus(); // retail 8213FCC8 (script)
    void SetShotsRemaining(int nShots); // retail 8213FDD8 (script)
    int RetShotsRemaining(); // retail 8213FDE0 (script)
    void SetOneOffAnimsEnabled(bool bEnabled); // retail 8213FD70 (script)
    bool RetOneOffAnimsEnabled(); // retail 8213FD68 (script)
    void SetIsAllowedToUsePedCrossings(bool bAllowed); // retail 8213FDB8 (script)
    bool IsAllowedToUsePedCrossings(); // retail 8213FDB0 (script)
    void SetApologiseLookAtEnabled(bool bEnabled); // retail 8213FDC8 (script)
    bool IsApologiseLookAtEnabled(); // retail 8213FDC0 (script)
    void SetInterestingObjectReactionEnabled(bool bEnabled); // retail 8213FD98 (script)
    bool IsInterestingObjectReactionEnabled(); // retail 8213FD90 (script)
    void SetFriendlyFireTolerance(float fValue); // retail 8213FD48 (script)
    float RetFriendlyFireTolerance(); // retail 8213FD58 (script)
    void SetCombatFriendlyFireTolerance(float fValue); // retail 8213FD50 (script)
    float RetCombatFriendlyFireTolerance(); // retail 8213FD60 (script)
    void SetTriggerEventFlags(int nFlags); // retail 8214DD38 (script)
    Fun_Runtime::Vec3* RetHeadDirection(); // retail 8213F3E8 (script)
    Fun_Runtime::Vec3* RetEyePosition(); // retail 8213F3F8 (script)
    void InflictHandToHandDamage(int n1, int n2, int n3, int n4, int n5); // retail 82159120 (script)
    void UncrouchImmediately();                           // retail 82158B98 (script)
    void Brake(bool bFlag, float fValue);                 // retail 821587E0 (script)
    void SetBreakTrafficLaws(bool bFlag);                 // retail 82158808 (script)
    void SetAdditionalDriveParrams(float f1, float f2, float f3, float f4, float f5, float f6); // retail 82158930 (script)
    void PlayUpperBodyAnimation();                      // retail 82157C08 (script)
    void PlayFullBodyAnimation();                       // retail 82157CC8 (script)
    void StopFullBodyAnimation();                         // retail 82157D50 (script)
    void Circle(float fValue, bool bFlag);                // retail 82158698 (script)
    void BackAway(bool bFlag);                            // retail 821586B0 (script)
    void Throw(float fValue);                             // retail 82157B10 (script)
    void FullBodyAnimate(float fValue, bool bFlag);       // retail 82157BF0 (script)
    void FaceAndPrimaryFire(float fA, float fB);          // retail 82157AD8 (script)
    void CloseAttack(float fValue);                       // retail 821584A0 (script)
    void SetMaxAiToAiVisibilityLevel(int nLevel);         // retail 8213F840 (script)
    void SetCheckTargetTooClose(bool bEnabled);           // retail 8213F8B8 (script)
    void SetIntelliFleeUpperBodyAnim(bool bFlag, Fun_Runtime::Vec3 vValue); // retail 821577C0 (script)
    void SetWanderFleeUpperBodyAnim(bool bFlag, Fun_Runtime::Vec3 vValue);  // retail 82157A18 (script)
    void Reload(float fValue);                                          // retail 821571E0 (script "Reload"; PROVISIONAL param)
    void Follow(float fA, float fB);                                    // retail 821576E8 (script "Follow"; PROVISIONAL params)
    void ChaseAndPrimaryFire(int nUnused, float fValue, bool bFlag);    // retail 82158AE0 (script "ChaseAndPrimaryFire"; PROVISIONAL params)
    void UpperBodyAnimateAndFace();                                     // retail 82157D88
    void StoreItem();                                                   // retail 821583F8
    void PickUpItem();                                                  // retail 82158408
    void PickUp();                                                      // retail 82158418
    void Drop();                                                        // retail 82158428
    void Crouch();                                                      // retail 82158438
    void Uncrouch();                                                    // retail 82158448
    void ExitVehicle();                                                 // retail 82158490
    void ChaseAndReload();                                              // retail 82158AF8
    void Intercept();                                                   // retail 82158B08
    float RetViewingDistance() const; // retail 8213F448
    float RetThreatObjectViewingDistance() const; // retail 8213F458
    float RetHearingAcuteness() const; // retail 8213F468
    void SetViewingDistance(float fValue); // retail 82155A60
    void SetPlayerViewingDistance(float fValue); // retail 82155A70
    void SetThreatObjectViewingDistance(float fValue); // retail 82155A80
    void SetHearingAcuteness(float fValue); // retail 82155A90
    void SetAiming(bool bAiming); // retail 82158BA8
    void ClearRooftopPoint(bool bClearInfo);                                   // retail 82159418 (script "ClearRooftopPoint"; PROVISIONAL param)
    void* RetRooftopPoint() const;                                             // retail 82159438
    void SetVariation(int n1, int n2, int n3, int n4);                         // retail 82159D40
    bool IsPointLocked(Fun_Runtime::Vec3 vPosition);                           // retail 82159440
    // retail 82158BB8 (CD2 name): exits the brain's active agent and enters pAgent, unless it is already active.
    void SetActiveAgent(AI::cAgent* pAgent);

    // PROVISIONAL name: the agent preallocated at nOffset in the brain (AI::cCharacterBrain, not modelled).
    template <class T> T* RetAgentSlot(int nOffset) const { return *reinterpret_cast<T**>(m_pCharacterBrain + nOffset); }

    // Inlined into CanAttackTarget.
    bool IsTargetInRange(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget);
    bool IsTargetTooClose(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget);
    bool IsTargetAreaClear(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget);
    bool IsTargetPathClear(cDynamicBody* pEquipment, cGameBase* pTarget, const Fun_Runtime::Vec3& vFrom, const Fun_Runtime::Vec3& vTarget);

    // retail 82155AA0, PROVISIONAL name (in the view cone, then a raycast 82494600 from the
    // owner): whether vPosition is in sight. cAiTargetPositionInfo::CalcTargetVisibilityInfo passes it by value.
    bool CanSeePosition(Fun_Runtime::Vec3 vPosition);

    // PROVISIONAL name (inline accessor guess): the view point held by m_pUnknown9D4.
    Fun_Runtime::Vec3 RetViewPointPosition() const
    {
        return *reinterpret_cast<const Fun_Runtime::Vec3*>(m_pUnknown9D4 + 0x110);
    }

    // FILLER EXCEPTION (user-approved, session 93): the base chain cCharacterInterface (0x150) up to 0xAB0 is not
    // modelled and CD2's layout (0x540) differs, so everything before the first known field is filler.
    unsigned char m_Unknown00[0x994];
    cAiTargetStack m_TargetStack; // +0x994 PROVISIONAL name (RuffKing: m_TargetCache); 8213F550/8213F668 pass it
    int m_nUnknown9C8; // +0x9C8 PROVISIONAL (handed to the wander agents)
    unsigned char m_Unknown9CC[0x9D0 - 0x9CC];
    int m_nUnknown9D0; // +0x9D0 PROVISIONAL
    // +0x9D4 PROVISIONAL: object of an unmodelled class; its Vec3 at +0x110 is the owner's view point
    // (cAiTargetPositionInfo 821F2C40/821F6D30 copy it; the AI time-slicer 82178CA8 is also handed it).
    unsigned char* m_pUnknown9D4;
    unsigned char* m_pCharacterBrain; // +0x9D8 (CD2 name; class not modelled)
    unsigned char m_Unknown9DC[0x9E8 - 0x9DC];
    int m_nMovementType;         // +0x9E8 (CD2 name)
    float m_fMovementSpeedBlend; // +0x9EC PROVISIONAL name: position between the type's minimum and maximum speed
    unsigned char m_Unknown9F0[0xA14 - 0x9F0];
    cScriptHost* m_pKiller;     // +0xA14 PROVISIONAL name (script RetKiller 8213F890 returns it converted to its cGameBase)
    unsigned char m_UnknownA18[0xA84 - 0xA18];
    void* m_pRooftopInfo;       // +0xA84 PROVISIONAL type (82159258 asserts "pRooftopInfo" on it; cAiTargetInfo::SetFlags reads it)
    bool m_bUnknownA88;         // +0xA88 PROVISIONAL name: set once a rooftop point is given
    bool m_bSpawnedByCrowdSystem; // +0xA89 PROVISIONAL name (script IsSpawnedByCrowdSystem 8213F8A8)
    unsigned char m_UnknownA8A[0xA90 - 0xA8A];
    bool m_bMissionIsCMission;  // +0xA90 PROVISIONAL name: the mission is a cMission (IsA)
    cMission* m_pMission;       // +0xA94 PROVISIONAL name
    unsigned char m_UnknownA98[0xA9C - 0xA98];
    float m_fTargetTrackingTimeout; // +0xA9C PROVISIONAL name: seconds a target stays tracked after it was last seen
                                    // (cAiTargetInfo::CanUpdateLastKnownTargetInfo 821EFD60)
    unsigned char m_UnknownAA0[0xAB0 - 0xAA0]; // filler up to the class size 0xAB0 (same exception)
};

#endif // CCHARACTERENTITYIF_H
