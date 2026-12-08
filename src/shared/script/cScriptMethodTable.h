// PROVISIONAL: the table a script-exposed class fills in from its virtual at vtable +4 (CD2: cScriptTypeRegistration,
// whose per-class cScriptTypeRegistrar<T>::RegisterMethods this is). Retail code (e.g. 821655E8) allocates a 0x10-byte
// method exposure (cFunctorFactory.h: vtable, name, 8-byte member function pointer) from the script pool and appends it
// to the std::list at +0xC (list node insert 82563908). Names are not known.
#ifndef CSCRIPTMETHODTABLE_H
#define CSCRIPTMETHODTABLE_H

#include "fundamental/Memory.h"
#include <list>

// The exposure base: retail stores the name (base ctor) before the derived functor's vtable.
struct sScriptMethodBase
{
    sScriptMethodBase(const char* pName) : m_pName(pName) {}
    virtual void Call() = 0;
    const char* m_pName;           // +0x04
};

#pragma pack(push, 4) // the 8-byte member function pointer sits at +0x08 in a 0x10 object

// Non-const member function exposure (folded vtable 8207B324, cFunctorFactory.h line 0x38).
template <class C, class R>
struct sScriptMethod : public sScriptMethodBase
{
    typedef R (C::*tMethod)();
    sScriptMethod(const char* pName, tMethod pMethod) : sScriptMethodBase(pName), m_pMethod(pMethod) {}
    virtual void Call() {}
    tMethod m_pMethod;             // +0x08
};

// Const one-argument member function exposure (folded vtable 8207B328, cFunctorFactory.h line 0x3E).
template <class C, class R, class A>
struct sScriptConstMethod : public sScriptMethodBase
{
    typedef R (C::*tMethod)(A) const;
    sScriptConstMethod(const char* pName, tMethod pMethod) : sScriptMethodBase(pName), m_pMethod(pMethod) {}
    virtual void Call() {}
    tMethod m_pMethod;             // +0x08
};

// Const no-argument member function exposure (folded vtable 82080E10, cFunctorFactory.h line 0x70).
template <class C, class R>
struct sScriptConstMethod0 : public sScriptMethodBase
{
    typedef R (C::*tMethod)() const;
    sScriptConstMethod0(const char* pName, tMethod pMethod) : sScriptMethodBase(pName), m_pMethod(pMethod) {}
    virtual void Call() {}
    tMethod m_pMethod;             // +0x08
};

#pragma pack(pop)

class cScriptMethodTable
{
public:
    typedef std::list<sScriptMethodBase*, Fun_Runtime::cAllocator<sScriptMethodBase*, eMem_Script> > cMethodList;

    int m_aPad[3];
    cMethodList m_Methods; // +0x0C
};

#endif // CSCRIPTMETHODTABLE_H
