// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetInfo.h (part). What a cAiTargetStack knows about one target
// (class ID 1037, size 0x100). Bases from the constructor 821ED310: cScriptHost at +0x00 (vtables 82081A08 / 82081A80)
// and Network::cNetRoleObject at +0x20 (constructor 8231BB08, vtable 82081A88). Method names: retail's script
// exposure 821EC168 and the vcall thunks it registers (821F4D38..821F4E08 give the virtual slots). Member names are
// RuffKing's (orig/pdb_refs, AI/Targeting/cAiTargetInfo.h) at CD1's offsets, PROVISIONAL: RuffKing's bools sit at
// +0x04..+0x23, CD1's at +0x78..+0x98 (one more byte from +0x8F, LeanOverWall, which RuffKing lacks).
#ifndef AI_CAITARGETINFO_H
#define AI_CAITARGETINFO_H

#include "script/cScriptHost.h"
#include "network/cNetRoleObject.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/tGlobalConstants.h"

// Heading (radians) to a 2D direction; used with x/z. PROVISIONAL names, owner module unknown.
struct sDirection2D
{
    float x;
    float y;
    sDirection2D() : x(0.0f), y(0.0f) {}
};
sDirection2D HeadingToDirection2D(float fRadians); // retail 821F4E18 PROVISIONAL name
// retail 82186568 PROVISIONAL name: x, y and z each within fTolerance.
bool IsNearlyEqual(const Fun_Runtime::Vec3& vA, const Fun_Runtime::Vec3& vB, float fTolerance);

class cAiTargetStack;

// PROVISIONAL (module unmodelled): a lazily built 0x54-byte singleton (accessor 82A13D68, constructor 82A13778). The
// item checks below only run when 82178CA8 allows it, and report back through 82A13468.
struct cUnknown82A13778
{
    bool Unknown82178CA8(int nUnknown200, int nUnknown9D4);
    void Unknown82A13468(int nUnknown200, int nUnknown9D4);
};
cUnknown82A13778* RetUnknown82A13D68();

extern Fun_Runtime::cClass* g_pClass_cAiTargetInfo; // retail 82DFB478, defined in cAiTargetInfo.cpp

class cAiTargetInfo : public cScriptHost, public Network::cNetRoleObject
{
public:
    // The script enum eTargetInfoFlags (exposed by 821ECF30 with these values; RuffKing's names without the n prefix).
    enum etTargetInfoFlags
    {
        eNone = 0,
        eAlwaysTrack = 0x1,
        eVisibilityChecks = 0x2,
        ePrimaryFireChecks = 0x4,
        eSecondaryFireChecks = 0x8,
        eThrowChecks = 0x10,
        eCombatTargetingChecks = 0x20,
        eObjectTargetingChecks = 0x40,
        eVehicleTargetingChecks = 0x80,
        eInventoryWeaponChecks = 0x100,
        eAreaWeaponChecks = 0x200,
        eAreaVehicleChecks = 0x400,
        eDangerousObjectChecks = 0x800,
        eLeanOverWallChecks = 0x1000,
        eHeadLookAt = 0x2000,
        eUpperBodyLookAt = 0x4000,
        eFacingTargetChecks = 0x8000,
        eTargetFacingMeChecks = 0x10000,
        eLookAt = 0x6000
    };

    // retail 821EC0C0. Builds the class descriptor on first use: class ID 1037, size 0x100.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821EBB80 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821EBB90 (non-virtual here)

    cAiTargetInfo(cAiTargetStack* pTargetStack); // retail 821ED310
    virtual ~cAiTargetInfo();                    // deleting 821ED518

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 821EBC00 (no .pdata)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAD634 PROVISIONAL name. Declared only.
    virtual Fun_Runtime::Vec3 RetScriptPosition() const;                       // +0x0C retail 821F2458
    virtual const char* RetName() const;                                        // +0x10 retail 821F2538

    virtual void OnActive() { m_bActive = true; }    // +0x18 retail 821EBC30 (no .pdata)
    virtual void OnInactive() { m_bActive = false; } // +0x1C retail 821EBC40 (no .pdata)
    virtual void OnDetectedTargetPosition(const Fun_Runtime::Vec3& vPosition) {} // +0x20 retail 82299000 (empty, folded)
    virtual Fun_Runtime::Vec3 RetLastTargetPosition() const;          // +0x24 retail 82573B80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetVelocity() const;          // +0x28 retail 82573B80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetEyePosition() const;       // +0x2C retail 82573B80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetCentrePosition() const;    // +0x30 retail 82573B80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetViewPointPosition() const; // +0x34 retail 82573B80 (folded)
    virtual Fun_Runtime::Vec3 RetTargetAttackPoint(bool bUseSuppressingFire); // +0x38 retail 821F2458
    virtual Fun_Runtime::Vec3 RetHeadLookAtPoint();                   // +0x3C retail 821F2458
    virtual Fun_Runtime::Vec3 RetTargetFacePoint();                   // +0x40 retail 821F2458
    virtual Fun_Runtime::Vec3 RetTargetChasePoint();                  // +0x44 retail 821F2498 (RuffKing name and slot order)
    virtual float RetLastTargetHeading() const { return Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0; } // +0x48 retail 821EBCA8
    // Returns the target's cScriptHost sub-object (cGameBase +0x20): cAiTargetPositionInfo::RetTarget 821F6DC0 converts
    // its cGameBase back up by +0x20, and FindTargetInfo's callers pass cGameBase + 0x20.
    virtual cScriptHost* RetTarget();                                 // +0x4C retail 827B76E8 (folded)
    virtual cGameBase* RetCharacterTarget();                          // +0x50 retail 827B76E8 (folded)
    // +0x54..+0x74: SetFlags 821F1AF0 runs +0x58/+0x5C/+0x60/+0x68/+0x6C/+0x70 when the first user of a flag sets it;
    // the names follow RuffKing's slot order (CalcLastKnownTargetInfo, CalcTargetVisibilityInfo, CalcTargetFacingMeInfo,
    // CalcSuppressingFireInfo, CalcObjectTargetInfo, CalcVehicleTargetInfo), with CalcCombatTargetInfo (exposed, +0x68)
    // moved in. +0x74 is RuffKing's last slot (bool CanUpdateLastKnownTargetInfo). +0x54 is RuffKing's
    // UpdateTargetVisibilityInfo: Update runs it for eVisibilityChecks and it runs +0x5C.
    virtual void UpdateTargetVisibilityInfo();                        // +0x54 retail 821EE4A8
    virtual void CalcLastKnownTargetInfo() {}                         // +0x58 retail 82299000 (empty, folded); flag eAlwaysTrack
    virtual void CalcTargetVisibilityInfo() {}                        // +0x5C retail 82299000 (empty, folded); eVisibilityChecks
    virtual void CalcTargetFacingMeInfo() {}                          // +0x60 retail 82299000 (empty, folded); eTargetFacingMeChecks
    virtual void CalcSuppressingFireInfo() {}                         // +0x64 retail 82299000 (empty, folded) PROVISIONAL name
    virtual void CalcCombatTargetInfo() {}                            // +0x68 retail 82299000 (empty, folded); eCombatTargetingChecks
    virtual void CalcObjectTargetInfo() {}                            // +0x6C retail 82299000 (empty, folded); eObjectTargetingChecks
    virtual void CalcVehicleTargetInfo() {}                           // +0x70 retail 82299000 (empty, folded); eVehicleTargetingChecks
    virtual bool CanUpdateLastKnownTargetInfo();                      // +0x74 retail 821EFD60 (no .pdata) PROVISIONAL name

    // retail 821EDFD0 (RuffKing name): runs the last-known-target update when allowed, then each flag's Update*Info.
    void Update();
    void UpdateLastKnownTargetInfo(); // retail 821EE1A0 (RuffKing name; Reveal and Update run it)
    void UpdateTargetFacingMeInfo();  // retail 821EE618 (RuffKing name); eTargetFacingMeChecks
    void UpdateFacingTargetInfo();    // retail 821EE740 (RuffKing name); eFacingTargetChecks
    void UpdateCombatTargetInfo();    // retail 821EE860 PROVISIONAL name; eCombatTargetingChecks
    void UpdateObjectTargetInfo();    // retail 821EE988 (RuffKing name); eObjectTargetingChecks
    void UpdateVehicleTargetInfo();   // retail 821EEAB0 (RuffKing name); eVehicleTargetingChecks
    void UpdateTargetPrimaryFireInfo();   // retail 821EEBD8 (RuffKing name); ePrimaryFireChecks
    void UpdateTargetSecondaryFireInfo(); // retail 821EEFB8 (RuffKing name); eSecondaryFireChecks
    void UpdateTargetThrowInfo();         // retail 821EF398 (RuffKing name); eThrowChecks
    void UpdateInventoryWeaponInfo();     // retail 821EF778 (RuffKing name); eInventoryWeaponChecks
    void UpdateAreaWeaponInfo();          // retail 821EF8A0 PROVISIONAL name; eAreaWeaponChecks
    void UpdateAreaVehicleInfo();         // retail 821EF9D0 (RuffKing name); eAreaVehicleChecks
    void UpdateDangerousObjectInfo();     // retail 821EFB00 PROVISIONAL name; eDangerousObjectChecks
    void UpdateLeanOverWallInfo();        // retail 821EFC28 PROVISIONAL name; eLeanOverWallChecks
    void CalcInventoryWeaponInfo();                // retail 821F0720 PROVISIONAL name, declared only
    void CalcAreaWeaponInfo(float fUnknown);       // retail 821F0998 PROVISIONAL name, declared only
    void CalcAreaVehicleInfo(float fUnknown);      // retail 821F0E70 PROVISIONAL name, declared only
    void CalcDangerousObjectInfo();                // retail 821F1388 PROVISIONAL name, declared only
    void Reveal();                  // retail 821EE168
    void SetFlags(unsigned int nFlags);   // retail 821F1AF0
    void ClearFlags(unsigned int nFlags); // retail 821F2070
    float RetDistance() const;      // retail 821F2230
    // retail 821F17C0: asks the owner (82159258, cCharacterEntityIF.cpp) about its rooftop info and the target's centre.
    // retail 821EBC50: script form of the +0x20 virtual (position by value).
    void OnDetectedTargetPosition(sFloat3 vPosition) const;
    bool CanLeanOverWall(void* pRooftopInfo);
    bool CanUseVehicle(cGameBase* pVehicle);      // retail 821F1260
    void CalcFacingTargetInfo();        // retail 821EFDC0; flag eFacingTargetChecks
    void CalcTargetPrimaryFireInfo();   // retail 821EFED8; ePrimaryFireChecks
    void CalcTargetSecondaryFireInfo(); // retail 821F01E0; eSecondaryFireChecks
    void CalcTargetThrowInfo();         // retail 821F0480; eThrowChecks

    // Script-exposed getters (inlined, no .pdata; retail addresses are the folded copies the exposure registers).
    bool IsPrimaryFireInRange() const { return m_bPrimaryFireInRange; }       // retail 821EBCD0
    bool IsPrimaryFireTooClose() const { return m_bPrimaryFireTooClose; }     // retail 821EBCD8
    bool IsPrimaryFireAreaClear() const { return m_bPrimaryFireAreaClear; }   // retail 821EBCE0
    bool IsPrimaryFirePathClear() const { return m_bPrimaryFirePathClear; }   // retail 821EBCE8
    bool IsPrimaryFireBlocked() const { return m_bPrimaryFireBlocked; }       // retail 82142708
    bool IsSecondaryFireInRange() const { return m_bSecondaryFireInRange; }   // retail 821EBCF0
    bool IsSecondaryFireTooClose() const { return m_bSecondaryFireTooClose; } // retail 821EBCF8
    bool IsSecondaryFireAreaClear() const { return m_bSecondaryFireAreaClear; } // retail 821EBD00
    bool IsSecondaryFirePathClear() const { return m_bSecondaryFirePathClear; } // retail 821EBD08
    bool IsSecondaryFireBlocked() const { return m_bSecondaryFireBlocked; }   // retail 821EBD10
    bool IsThrowInRange() const { return m_bThrowInRange; }                   // retail 821EBD18
    bool IsThrowTooClose() const { return m_bThrowTooClose; }                 // retail 821EBD20
    bool IsThrowAreaClear() const { return m_bThrowAreaClear; }               // retail 821EBD28
    bool IsThrowPathClear() const { return m_bThrowPathClear; }               // retail 821EBD30
    bool IsThrowBlocked() const { return m_bThrowBlocked; }                   // retail 821EBD38
    bool IsTargetVisible() const { return m_bVisible; }                       // retail 82142710
    bool IsFacingTarget() const { return m_bFacingTarget; }                   // retail 82189C18
    bool IsTargetFacingMe() const { return m_bFacingMe; }                     // retail 821EBD48
    bool Unknown821F1860() const; // retail 821F1860 PROVISIONAL name: secondary fire in range, not too close, path and area clear, not blocked
    bool Unknown821F18B0() const; // retail 821F18B0 PROVISIONAL name: throw in range, not too close, path and area clear, not blocked
    bool Unknown821F1820() const; // retail 821F1820 PROVISIONAL name: primary fire not too close, area and path clear, not blocked
    bool LeanOverWall() const { return m_bLeanOverWall; }                     // retail 821EBD60
    bool HasWeapon() const { return m_bHasWeapon; }                           // retail 821EBD58
    bool IsTargetAlive() const { return m_bIsAlive; }                         // retail 82189C20
    bool IsTargetDeleted() const { return m_bIsDeleted; }                     // retail 821EBD50
    bool IsTargetInsideVehicle() const { return m_bTargetInsideVehicle; }     // retail 821EBD40
    bool CanCloseAttackTarget() const { return m_bCanCloseAttackTarget; }     // retail 821EBCC0
    bool CanPickUpTarget() const { return m_bCanPickUpTarget; }               // retail 821EBCB8
    bool CanEnterTargetVehicle() const { return m_bCanEnterVehicleTarget; }   // retail 821EBCC8
    float RetLastVisibleTime() const { return m_fLastVisibleTime; }           // retail 821EBD68
    void AddReference() { ++m_nNumReferences; }                               // retail 821F2210 (no .pdata)
    void RemoveReference() { --m_nNumReferences; }                            // retail 821F2220 (no .pdata)
    unsigned char RetNumReferences() const { return m_nNumReferences; }       // retail 821EBCA0
    cGameBase* RetInventoryWeapon() { return m_pInventoryWeapon; }            // retail 821F24D8 (no .pdata)
    cGameBase* RetAreaWeapon() { return m_pAreaWeapon; }                      // retail 821F24F0 (no .pdata)
    cGameBase* RetAreaVehicle() { return m_pAreaVehicle; }                    // retail 821F2508 (no .pdata)
    cGameBase* RetDangerousObject() { return m_pDangerousObject; }            // retail 821F2520 (no .pdata)

    bool m_bPrimaryFireInRange;              // +0x78
    bool m_bPrimaryFireTooClose;             // +0x79
    bool m_bPrimaryFireAreaClear;            // +0x7A
    bool m_bPrimaryFirePathClear;            // +0x7B
    bool m_bPrimaryFireBlocked;              // +0x7C
    bool m_bPrimaryFireSuppressingBlocked;   // +0x7D
    bool m_bSecondaryFireInRange;            // +0x7E
    bool m_bSecondaryFireTooClose;           // +0x7F
    bool m_bSecondaryFireAreaClear;          // +0x80
    bool m_bSecondaryFirePathClear;          // +0x81
    bool m_bSecondaryFireBlocked;            // +0x82
    bool m_bSecondaryFireSuppressingBlocked; // +0x83
    bool m_bThrowInRange;                    // +0x84
    bool m_bThrowTooClose;                   // +0x85
    bool m_bThrowAreaClear;                  // +0x86
    bool m_bThrowPathClear;                  // +0x87
    bool m_bThrowBlocked;                    // +0x88
    bool m_bThrowSuppressingBlocked;         // +0x89
    bool m_bVisible;                         // +0x8A
    bool m_bFacingTarget;                    // +0x8B
    bool m_bFacingWall;                      // +0x8C
    bool m_bFacingMe;                        // +0x8D
    bool m_bActive;                          // +0x8E
    bool m_bLeanOverWall;                    // +0x8F CD1 only (getter LeanOverWall); the constructor leaves it unset
    bool m_bUseSuppressingFirePosition;      // +0x90 the constructor sets it
    bool m_bTargetInfoUpToDate;              // +0x91 Reveal sets it
    bool m_bHasWeapon;                       // +0x92
    bool m_bIsAlive;                         // +0x93
    bool m_bIsDeleted;                       // +0x94
    bool m_bTargetInsideVehicle;             // +0x95
    bool m_bCanCloseAttackTarget;            // +0x96
    bool m_bCanPickUpTarget;                 // +0x97
    bool m_bCanEnterVehicleTarget;           // +0x98
    // +0x99..+0xA9: how many users set each etTargetInfoFlags bit (index = bit number; SetFlags/ClearFlags count
    // them, cMemberInfo 8216BF20 drops eVisibilityChecks with the reference). PROVISIONAL name; RuffKing keeps m_nFlags.
    unsigned char m_nFlagCounts[17];
    unsigned char m_nNumReferences;          // +0xAA (RetNumReferences, AddReference, RemoveReference)
    float m_fLastVisibleTime;                // +0xAC
    float m_fLastPrimaryFireCheckTime;       // +0xB0
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pInventoryWeapon; // +0xB4
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pAreaWeapon;      // +0xC4
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pAreaVehicle;     // +0xD4
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pDangerousObject; // +0xE4
    unsigned int m_nUnknownF4;               // +0xF4 cleared by the constructor
    cAiTargetStack* m_pTargetStack;          // +0xF8 RuffKing: m_pTargetCache
};

#endif // AI_CAITARGETINFO_H
