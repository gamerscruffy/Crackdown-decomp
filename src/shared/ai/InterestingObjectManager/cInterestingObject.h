// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cInterestingObject.h (part)
// cInterestingObject (class ID 1002, size 0x40): something characters may react to. cScriptHost at +0x00 (vtables
// 82082E8C / 82082EA8). Field names follow the script methods registered by 821FC380 that read or write them
// (CD2 unknown::cInterestingObject has the same layout).
#ifndef AI_CINTERESTINGOBJECT_H
#define AI_CINTERESTINGOBJECT_H

#include "script/cScriptHost.h"

class cNonGameBase;

// retail 82BADCD4: zero-initialised data whose float at +0x10 seeds the range, dot product and reaction
// probability (owner not found; PROVISIONAL name).
extern float g_afUnknown82BADCD4[8];

class cInterestingObject : public cScriptHost
{
public:
    cInterestingObject();           // retail 821FAD20 (no .pdata, inlined into the derived constructors)
    virtual ~cInterestingObject();  // inlined into the deleting destructor 821FAE50
    // +0x18 pure (retail 82AB6388 in vtable 82082E8C); cDynamicInterestingObject 821FD9C8 tests the squared
    // distance between its object and pObject (PROVISIONAL name).
    virtual bool IsInRange(cNonGameBase* pObject, float fRangeSq) = 0;

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 821FAC60 (no .pdata)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BACE30 (declared only)

    // retail 821FC180. Builds the class descriptor on first use: class ID 1002, size 0x40.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FAC70 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FAC80 (non-virtual here)

    // Script methods (none has .pdata; several fold with identical bodies elsewhere).
    unsigned short RetID() const;                   // retail 821FADC8
    int RetType() const;                            // retail 8215B6A0 (folded)
    float RetRange() const;                         // retail 821FADD0
    float RetMaxDotProduct() const;                 // retail 823C7E30 (folded)
    unsigned short RetMaxReactingChars() const;     // retail 821FADD8
    unsigned char RetBasicReaction() const;         // retail 821FADE0
    float RetBasicReactionProbability() const;      // retail 823F7CC8 (folded)
    float RetMinimumDuration() const;               // retail 823C7E50 (folded)
    float RetMaximumDuration() const;               // retail 823C7E40 (folded)
    unsigned char RetPriority() const;              // retail 821FADE8
    bool IsDangerous() const;                       // retail 821FADF0
    void SetDangerous(bool bDangerous);             // retail 821FAE48
    void SetRange(float fRange);                    // retail 821FADF8
    void SetType(int nType);                        // retail 821FAE00
    void SetMaxDotProduct(float fMaxDotProduct);    // retail 82573EE0 (folded)
    void SetMaxReactingChars(unsigned short nMax);  // retail 821FAE08
    void IncrementReactingCharCount();              // retail 821FAE10
    void DecrementReactingCharCount();              // retail 821FAE20
    void SetBasicReaction(unsigned char eReaction); // retail 821FAE38
    void SetBasicReactionProbability(float fProbability); // retail 82573EE8 (folded)
    void SetMinimumDuration(float fDuration);       // retail 823C7E48 (folded)
    void SetMaximumDuration(float fDuration);       // retail 823C7E38 (folded)
    void SetPriority(unsigned char ePriority);      // retail 821FAE40

    float m_fRange;                       // +0x1C
    int m_nType;                          // +0x20
    float m_fMaxDotProduct;               // +0x24
    float m_fBasicReactionProbability;    // +0x28
    float m_fMaximumDuration;             // +0x2C
    float m_fMinimumDuration;             // +0x30
    unsigned short m_nReactingCharCount;  // +0x34
    unsigned short m_nMaxReactingChars;   // +0x36
    unsigned short m_nID;                 // +0x38
    unsigned char m_eBasicReaction;       // +0x3A eBasicReactions
    unsigned char m_ePriority;            // +0x3B eNotifyPriority (eNP_Normal = 2 by default)
    bool m_bDangerous;                    // +0x3C
};

#endif // AI_CINTERESTINGOBJECT_H
