// z:\rtw\depts\prog\libraries\shared\fundamental\cSafeDeletablePointer.h
// Weak pointer to a cSafeDeletable: each pointer is a list node hanging off the target's list head, so the
// target can null every pointer to it when it dies (Burn: Fun_Runtime::cSafeDeletablePointerBase /
// cSafeDeletablePointer<T>, both size 0x10). All of it is inlined in retail; the bodies follow the stores
// in retail 82371DE0 (assignment from a raw pointer builds a temporary, assigns it, then destroys it) and
// 82372070 (destructor).
#ifndef CSAFEDELETABLEPOINTER_H
#define CSAFEDELETABLEPOINTER_H

#include "cLinkedListItem.h"
#include "cSafeDeletable.h"

namespace Fun_Runtime
{

class cSafeDeletablePointerBase : public cLinkedListItem
{
public:
    cSafeDeletablePointerBase() : m_pPtr(0) {}
    cSafeDeletablePointerBase(cSafeDeletable* pPtr) : m_pPtr(pPtr) {}
    virtual ~cSafeDeletablePointerBase() {}

    cSafeDeletablePointerBase& operator=(const cSafeDeletablePointerBase& other)
    {
        if (m_pPtr != 0)
        {
            Remove();
        }
        m_pPtr = other.m_pPtr;
        if (m_pPtr != 0)
        {
            Insert(&m_pPtr->m_SafeDeletablePointerListHead);
        }
        return *this;
    }

    cSafeDeletable* m_pPtr; // +0x0c
};

// Every instantiation's vtable folds to retail 8207B734.
template <class T>
class cSafeDeletablePointer : public cSafeDeletablePointerBase
{
public:
    typedef cSafeDeletablePointer<T> MyType;

    cSafeDeletablePointer() {}
    // T must be complete here: the upcast to its cSafeDeletable base is a non-zero offset in retail
    // (+0x20 for cGameBase), with the usual null check.
    // Links in the derived body too: retail stores the vtable before linking.
    cSafeDeletablePointer(T* pPtr) : cSafeDeletablePointerBase(pPtr)
    {
        if (m_pPtr != 0)
        {
            Insert(&m_pPtr->m_SafeDeletablePointerListHead);
        }
    }
    // Copies link the new pointer to the same target (vector elements such as cProximityCheck are copied).
    cSafeDeletablePointer(const MyType& other) : cSafeDeletablePointerBase(other.m_pPtr)
    {
        if (m_pPtr != 0)
        {
            Insert(&m_pPtr->m_SafeDeletablePointerListHead);
        }
    }
    // Retail unlinks here, not in the base: the vtable stored before Remove() is each instantiation's own
    // (folded to 8207B734 by the linker), so LTCG reloads it per member instead of reusing one constant.
    virtual ~cSafeDeletablePointer()
    {
        if (m_pPtr != 0)
        {
            Remove();
        }
    }

    MyType& operator=(const MyType& other)
    {
        cSafeDeletablePointerBase::operator=(other);
        return *this;
    }

    // The target, or 0 (inlined: the downcast from its cSafeDeletable base, with the null check).
    operator T*() const { return static_cast<T*>(m_pPtr); }
};

} // namespace Fun_Runtime

#endif // CSAFEDELETABLEPOINTER_H
