// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetObjectInfo.h (part). A target that is a game object
// (class ID 1039, size 0x160). Vtable 820822B8 (0x20 slots; +0x14/+0x20 sub-objects 82082338/82082340). Members follow
// RuffKing's order shifted by +0x30 (CD1's cAiTargetInfo is 0x100); names are RuffKing's unless marked PROVISIONAL.
#ifndef AI_CAITARGETOBJECTINFO_H
#define AI_CAITARGETOBJECTINFO_H

#include "cAiTargetInfo.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "script/cScriptHost.h"


// A copy of a position with w = 1 (retail copies x/y/z as floats). PROVISIONAL name.
__forceinline Fun_Runtime::Vec3 PointFrom(const Fun_Runtime::Vec3& v)
{
    Fun_Runtime::Vec3 vPoint;
    vPoint.m_Vector.x = v.X();
    vPoint.m_Vector.y = v.Y();
    vPoint.m_Vector.z = v.Z();
    vPoint.m_Vector.w = 1.0f;
    return vPoint;
}

class cAiTargetObjectInfo : public cAiTargetInfo
{
public:
    // retail 821F58F8. Builds the class descriptor on first use: class ID 1039, size 0x160.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821F5840 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821F5850 (non-virtual here)

    // retail 821F5A40 (also inlined into cAiTargetStack 821F2D50 / 821F2EE8 and 821F4FE8): every vector starts at the
    // origin, pTarget is the target's cScriptHost.
    cAiTargetObjectInfo(cAiTargetStack* pTargetStack, cScriptHost* pTarget);
    virtual ~cAiTargetObjectInfo() {} // deleting 821F5B78

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 821F58C0 (no .pdata)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADB7C PROVISIONAL name. Declared only.
    // +0x20 retail 821F68C8 (no .pdata): an unrevealed target takes the detected position as its last known one.
    virtual void OnDetectedTargetPosition(const Fun_Runtime::Vec3& vPosition)
    {
        if (!m_bTargetInfoUpToDate)
        {
            SetLastKnownPosition(vPosition);
        }
    }
    virtual Fun_Runtime::Vec3 RetLastTargetPosition() const;          // +0x24 retail 821F6A80 (folded with position info)
    virtual Fun_Runtime::Vec3 RetLastTargetVelocity() const;          // +0x28 retail 821F6AA8 (folded with position info)
    virtual Fun_Runtime::Vec3 RetLastTargetEyePosition() const;       // +0x2C retail 821F58D0 (no .pdata)
    virtual Fun_Runtime::Vec3 RetLastTargetCentrePosition() const;    // +0x30 retail 821F58D0 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetViewPointPosition() const; // +0x34 retail 8213F180 (no .pdata, folded)
    virtual Fun_Runtime::Vec3 RetTargetAttackPoint(bool bUseSuppressingFire); // +0x38 retail 821F60A8
    virtual Fun_Runtime::Vec3 RetHeadLookAtPoint();                   // +0x3C retail 821F5F98
    virtual Fun_Runtime::Vec3 RetTargetFacePoint();                   // +0x40 retail 821F5EF0
    virtual Fun_Runtime::Vec3 RetTargetChasePoint();                  // +0x44 retail 821F5E58
    virtual cScriptHost* RetTarget() { return m_pTarget; }            // +0x4C retail 821F68E8 (no .pdata)
    virtual cGameBase* RetCharacterTarget();                          // +0x50 retail 821F68F0
    virtual void CalcLastKnownTargetInfo();                           // +0x58 retail 821F6288
    virtual void CalcTargetVisibilityInfo();                          // +0x5C retail 821F63A8
    virtual void CalcSuppressingFireInfo();                           // +0x64 retail 821F6450 declared only
    virtual void CalcCombatTargetInfo();                              // +0x68 retail 821F66A0 declared only
    virtual void CalcObjectTargetInfo();                              // +0x6C retail 821F6710 declared only
    virtual void CalcVehicleTargetInfo();                             // +0x70 retail 821F6780 declared only
    void Unknown821F5C48(); // retail 821F5C48: the +0x94 tail slot (accumulator pass), non-virtual here; calls cAiTargetInfo's 821ED6B0
    virtual bool CanUpdateLastKnownTargetInfo();                      // +0x74 retail 821F5E08
    virtual Fun_Runtime::Vec3 RetTargetFocusPoint();                  // +0x78 retail 821F6198 (RuffKing name)
    virtual void SetLastKnownPosition(const Fun_Runtime::Vec3& vPosition); // +0x7C retail 821F67F0 (no .pdata)
    // retail 821F6838, script "SetLastKnownPosition" (C++ name PROVISIONAL): also sets the suppressing fire position.
    void SetLastKnownPositionFromScript(Fun_Runtime::Vec3 vecPosition);

    Fun_Runtime::Vec3 m_vecPosition;                 // +0x100
    Fun_Runtime::Vec3 m_vecVelocity;                 // +0x110
    Fun_Runtime::Vec3 m_vecCentrePosition;           // +0x120
    Fun_Runtime::Vec3 m_vecViewPointPosition;        // +0x130
    Fun_Runtime::Vec3 m_vecSuppressingFirePosition;  // +0x140 PROVISIONAL name: used while m_bUseSuppressingFirePosition
    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pTarget; // +0x150
};

#endif // AI_CAITARGETOBJECTINFO_H
