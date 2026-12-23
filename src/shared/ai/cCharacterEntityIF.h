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
    unsigned char m_Unknown9F0[0xA84 - 0x9F0];
    void* m_pRooftopInfo;       // +0xA84 PROVISIONAL type (82159258 asserts "pRooftopInfo" on it; cAiTargetInfo::SetFlags reads it)
    bool m_bUnknownA88;         // +0xA88 PROVISIONAL name: set once a rooftop point is given
    unsigned char m_UnknownA89[0xA90 - 0xA89];
    bool m_bMissionIsCMission;  // +0xA90 PROVISIONAL name: the mission is a cMission (IsA)
    cMission* m_pMission;       // +0xA94 PROVISIONAL name
    unsigned char m_UnknownA98[0xA9C - 0xA98];
    float m_fTargetTrackingTimeout; // +0xA9C PROVISIONAL name: seconds a target stays tracked after it was last seen
                                    // (cAiTargetInfo::CanUpdateLastKnownTargetInfo 821EFD60)
    unsigned char m_UnknownAA0[0xAB0 - 0xAA0]; // filler up to the class size 0xAB0 (same exception)
};

#endif // CCHARACTERENTITYIF_H
