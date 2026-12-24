// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetCharacterInfo.h (part). A target that is a character
// (class ID 1040, size 0x180). Vtable 820821B8 (0x20 slots; +0x14/+0x20 sub-objects 82082238/82082240).
#ifndef AI_CAITARGETCHARACTERINFO_H
#define AI_CAITARGETCHARACTERINFO_H

#include "cAiTargetObjectInfo.h"

class cAiTargetCharacterInfo : public cAiTargetObjectInfo
{
public:
    // retail 821F4F40. Builds the class descriptor on first use: class ID 1040, size 0x180.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821F4E80 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821F4E90 (non-virtual here)

    // retail 821F4FE8 (also inlined into cAiTargetStack 821F2D50 / 821F2EE8): pCharacter is the target's cGameBase.
    cAiTargetCharacterInfo(cAiTargetStack* pTargetStack, cGameBase* pCharacter);
    virtual ~cAiTargetCharacterInfo() {} // deleting 821F5090

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 821F4F00 (no .pdata)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADAF0 PROVISIONAL name. Declared only.
    virtual Fun_Runtime::Vec3 RetLastTargetEyePosition() const;       // +0x2C retail 821F4F10 (no .pdata)
    virtual Fun_Runtime::Vec3 RetHeadLookAtPoint();                   // +0x3C retail 821F53A0 (no .pdata) declared only
    virtual float RetLastTargetHeading() const { return m_fLastTargetHeading; } // +0x48 retail 821F4F38 (no .pdata)
    // +0x50 retail 821F5810 (no .pdata): the character behind the target's +0x124 host.
    virtual cGameBase* RetCharacterTarget();
    virtual void UpdateTargetVisibilityInfo();                        // +0x54 retail 821F51B0 declared only
    virtual void CalcLastKnownTargetInfo();                           // +0x58 retail 821F5530 declared only
    virtual void CalcTargetFacingMeInfo();                            // +0x60 retail 821F56B0
    void Unknown821F5118(); // retail 821F5118 (slot not identified; non-virtual here)
    virtual bool CanUpdateLastKnownTargetInfo();                      // +0x74 retail 821F52D8
    virtual Fun_Runtime::Vec3 RetTargetFocusPoint();                  // +0x78 retail 821F5468
    virtual void SetLastKnownPosition(const Fun_Runtime::Vec3& vPosition); // +0x7C retail 821F57A8 (no .pdata)

    Fun_Runtime::Vec3 m_vecEyePosition; // +0x160 PROVISIONAL name (RetLastTargetEyePosition returns it)
    float m_fLastTargetHeading;         // +0x170 PROVISIONAL name (RetLastTargetHeading returns it)
    unsigned char m_Unknown174[0x180 - 0x174];
};

#endif // AI_CAITARGETCHARACTERINFO_H
