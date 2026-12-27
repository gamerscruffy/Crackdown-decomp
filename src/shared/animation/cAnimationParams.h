#pragma once
// z:\rtw\depts\prog\libraries\shared\animation\cAnimationParams.h
#include "fundamental/cClass.h"

class cScriptTypeRegistration;
class cAnimationParams
{
public:
    const Fun_Runtime::cClass& RetClass() const; // retail 8213ED00 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8213ED10 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 8213ED80 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADF80 PROVISIONAL name. Declared only.
    // Script setters (expose table 82213408): plain stores into the filler.
    void SetAnimID(int nId) { *reinterpret_cast<int*>(&m_Unknown[0x1C]) = nId; }          // retail 821899C8
    void SetLoop(unsigned char b) { m_Unknown[0x2C] = b; }                                // retail 821899D0
    void SetBlockInterrupts(unsigned char b) { m_Unknown[0x2E] = b; }                     // retail 821899D8
    void SetHoldAnimEnd(unsigned char b) { m_Unknown[0x2F] = b; }                         // retail 821899E0
    void SetBlendOut(unsigned char b) { m_Unknown[0x30] = b; }                            // retail 821899E8
    void SetSync(unsigned char b) { m_Unknown[0x31] = b; }                                // retail 821899F0
    void SetPermitControl(unsigned char b) { m_Unknown[0x32] = b; }                       // retail 821899F8
    // retail 82213358 PROVISIONAL name: stores a byte flag at +0x2D (precedes StaticCreateClass in address order).
    void Unknown82213358(unsigned char bFlag) { m_Unknown[0x2D] = bFlag; }
    cAnimationParams(); // retail 82213708
    float RetParamSum() const; // retail 822137E0 PROVISIONAL name: sum of every parameter field (a checksum-like value)
    void ResetData(); // retail 82213798 (script name "ResetData")
    void SetPlayBackRate(float fRate);   // retail 82573E98 (script name; body folded with same-shaped setters): float at +0x20
    void SetBlendInTime(float fTime);    // retail 82573EE0 (script name): float at +0x24
    void SetBlendOutTime(float fTime);   // retail 82573EE8 (script name): float at +0x28
    char m_Unknown[0x34]; // filler: base chain unmodelled
    // retail 82213360. Builds the class descriptor on first use: class ID 1012, size 0x34.
    static Fun_Runtime::cClass* StaticCreateClass();
};
