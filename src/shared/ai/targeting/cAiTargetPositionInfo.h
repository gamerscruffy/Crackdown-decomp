// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetPositionInfo.h (part). A target that is a fixed point
// (RuffKing name and members; CD1 has no cTargetMarker member, size 0x120). Vtable 820823A8 (+0x14/+0x20 sub-objects
// 82082420/82082428). The constructor is inlined into cAiTargetStack::CreatePositionTargetInfo 821F2C40.
#ifndef AI_CAITARGETPOSITIONINFO_H
#define AI_CAITARGETPOSITIONINFO_H

#include "cAiTargetInfo.h"
#include "cAiTargetStack.h"
#include "ai/cCharacterEntityIF.h"

class cAiTargetPositionInfo : public cAiTargetInfo
{
public:
    void Unknown821F6C60(); // retail 821F6C60 (slot not identified; non-virtual here)
    // retail 821F6AD0. Builds the class descriptor on first use: class ID 1038, size 0x120.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821F6A00 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821F6A10 (non-virtual here)

    cAiTargetPositionInfo(cAiTargetStack* pTargetStack, const Fun_Runtime::Vec3& vPosition, unsigned int nFlags)
        : cAiTargetInfo(pTargetStack)
    {
        m_vecPosition = Fun_Runtime::Vec3(vPosition.X(), vPosition.Y(), vPosition.Z());
        m_vecPosition.m_Vector.w = 1.0f;
        m_vecViewPointPosition = Fun_Runtime::Vec3(g_vZero8306F480.X(), g_vZero8306F480.Y(), g_vZero8306F480.Z());
        m_vecViewPointPosition.m_Vector.w = 1.0f;
        m_vecViewPointPosition = m_pTargetStack->m_pOwner->RetViewPointPosition();
        CalcFacingTargetInfo();
        SetFlags(nFlags);
    }
    virtual ~cAiTargetPositionInfo() {} // deleting 821F6B78

    // retail 821F6C00: moves the stack's target object to the position (cNonGameBase slot +0xA4, ForcePosition) and
    // activates. Declared only: retail's body is the matched legacy CallVirtA4OnSubObject (core/HandSmall12.cpp)
    // until ForcePosition's parameters are typed.
    virtual void OnActive();
    virtual Fun_Runtime::Vec3 RetLastTargetPosition() const;          // +0x24 retail 821F6A80 (folded with object info)
    virtual Fun_Runtime::Vec3 RetLastTargetEyePosition() const;       // +0x2C retail 821F6A80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetCentrePosition() const;    // +0x30 retail 821F6A80 (folded)
    virtual Fun_Runtime::Vec3 RetLastTargetViewPointPosition() const; // +0x34 retail 821F6AA8 (folded with object info)
    virtual cScriptHost* RetTarget();                                 // +0x4C retail 821F6DC0 (no .pdata)
    virtual cGameBase* RetCharacterTarget();                          // +0x50 retail 821F6DF8 (no .pdata)
    virtual void CalcLastKnownTargetInfo();                           // +0x58 retail 821F6D30 (no .pdata)
    virtual void CalcTargetVisibilityInfo();                          // +0x5C retail 821F6D50

    Fun_Runtime::Vec3 m_vecPosition;          // +0x100 RuffKing name
    Fun_Runtime::Vec3 m_vecViewPointPosition; // +0x110 RuffKing name
};

#endif // AI_CAITARGETPOSITIONINFO_H
