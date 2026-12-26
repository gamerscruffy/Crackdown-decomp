// z:\rtw\depts\prog\libraries\shared\ai\DangerousObjectManager\cDangerousObject.h (PROVISIONAL file and class name:
// the prototypes have cdangerousobject.cpp; retail inlines everything into cDangerousObjectManager.cpp).
// One node of cDangerousObjectManager's singly linked list (size 0x3C, operator new in 82173800). Its virtual
// destructor folds into the generic one (vtable 820E5958). Member names are PROVISIONAL.
#ifndef CDANGEROUSOBJECT_H
#define CDANGEROUSOBJECT_H

class cNonGameBase;
class cCharacterEntityIF;
namespace Fun_Runtime { class Vec3; }

class cDangerousObject
{
public:
    enum { kNumSides = 9 }; // 82173CC8 indexes the arrays with the asking entity's side (+0x114 ->+0x64), < 9

    cDangerousObject(cNonGameBase* pObject, cDangerousObject* pNext)
        : m_pObject(pObject), m_pNext(pNext), m_nRefCount(0)
    {
        for (int i = 0; i < kNumSides; i++)
        {
            m_bCanBeUsed[i] = false;
        }
        for (int i = 0; i < kNumSides; i++)
        {
            m_nLastCheckTime[i] = 0;
        }
    }
    virtual ~cDangerousObject() {}

    // retail 82173D60 PROVISIONAL name (cAiTargetInfo's 821F1388 calls it): false when this object is gone or dead,
    // true when pOther is; else whether this object's centre (vslot +0xB8) is nearer vPosition than pOther's.
    bool IsCloserThan(cNonGameBase* pOther, const Fun_Runtime::Vec3& vPosition);

    // retail 82173CC8 PROVISIONAL name (cAiTargetInfo's 821F1388 / 821F22C0 call it): the per-side cached result of the
    // object's vslot +0x3C8, refreshed when older than 1000 ms; true when there is no object or the asker has no valid side.
    bool CanBeUsedBy(cNonGameBase* pAsker);

    // retail 82173BF0 PROVISIONAL name (cAiTargetInfo's 821F22C0 and 82173998 call it): true when pWeapon is a cCWHeavyWeapon, or a
    // cCWFirearm whose ammo-derived value (+0x240 * +0x310->+0x2C * owner profile +0xC4) reaches this object's threshold (+0x190).
    bool Unknown82173BF0(void* pWeapon);

    // retail 82173998 PROVISIONAL name (cAiTargetInfo::CalcDangerousObjectInfo 821F1388 calls it): whether the asking
    // character's current weapon (+0x18A0 of its host) can usefully fire at this object (range / blocked / area / path checks).
    bool Unknown82173998(cCharacterEntityIF* pAsker);

    cNonGameBase* m_pObject;       // +0x04 the adding object (its callers gate on IsAlive, vslot +0xC4)
    cDangerousObject* m_pNext;     // +0x08
    unsigned char m_nRefCount;     // +0x0C the adders increment it; the manager's update frees nodes at 0
    bool m_bCanBeUsed[kNumSides];  // +0x0D per side, cached by 82173CC8 from the object's vslot +0x3C8
    int m_nLastCheckTime[kNumSides]; // +0x18 per side, ms; 82173CC8 refreshes the cache after 1000
};

#endif // CDANGEROUSOBJECT_H
