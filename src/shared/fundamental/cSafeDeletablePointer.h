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
    cSafeDeletablePointerBase(cSafeDeletable* pPtr)
    {
        m_pPtr = pPtr;
        if (pPtr != 0)
        {
            Insert(&pPtr->m_SafeDeletablePointerListHead);
        }
    }
    virtual ~cSafeDeletablePointerBase()
    {
        if (m_pPtr != 0)
        {
            Remove();
        }
    }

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
    cSafeDeletablePointer(T* pPtr) : cSafeDeletablePointerBase(pPtr) {}
    virtual ~cSafeDeletablePointer() {}

    MyType& operator=(const MyType& other)
    {
        cSafeDeletablePointerBase::operator=(other);
        return *this;
    }
};

} // namespace Fun_Runtime

#endif // CSAFEDELETABLEPOINTER_H
