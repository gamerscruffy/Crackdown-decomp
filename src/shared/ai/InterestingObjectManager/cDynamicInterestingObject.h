// Z:\RTW\Depts\Prog\Libraries\Shared\AI/InterestingObjectManager/cDynamicInterestingObject.h (part)
// cDynamicInterestingObject (class ID 1004, size 0x60): an interesting object that follows a game object.
// Vtables 82082F0C / 82082F28. Field names follow the script methods registered by 821FD308.
#ifndef AI_CDYNAMICINTERESTINGOBJECT_H
#define AI_CDYNAMICINTERESTINGOBJECT_H

#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "cInterestingObject.h"

class cDynamicInterestingObject : public cInterestingObject
{
public:
    cDynamicInterestingObject(cNonGameBase* pObject); // retail 821FD4D0
    virtual ~cDynamicInterestingObject();             // retail 821FAF58 (no .pdata; deleting 821FAFE0)

    // retail 821FD260. Builds the class descriptor on first use: class ID 1004, size 0x60.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FAEC8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FAED8 (non-virtual here)

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 821FAF48 (no .pdata)
    virtual bool IsInRange(cNonGameBase* pObject, float fRangeSq); // +0x18 retail 821FD9C8 (PROVISIONAL name)
    void FindReactingCharacters(); // retail 821FD5B0 (PROVISIONAL name; no .pdata)

    // Script methods (no .pdata).
    cNonGameBase* RetObject() const;                // retail 821E3780 (folded)
    void SetUpdateInterval(float fInterval);        // retail 821FAFD8
    float RetUpdateInterval() const;                // retail 821FAFD0
    bool IsDeleted() const;                         // retail 821E38B8 (folded)

    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADDA4 (declared only)

    Fun_Runtime::cSafeDeletablePointer<cNonGameBase> m_pObject; // +0x40 (pointer at +0x4C)
    float m_fUpdateInterval;  // +0x50
    float m_fUnknown54;       // +0x54
    int m_nUnknown58;         // +0x58
    bool m_bUnknown5C;        // +0x5C
    bool m_bUnknown5D;        // +0x5D
};

#endif // AI_CDYNAMICINTERESTINGOBJECT_H
