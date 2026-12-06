// PROVISIONAL: the table a script-exposed class fills in from its virtual at vtable +4. Retail code (e.g. 821655E8)
// allocates a 0x10-byte method exposure (cFunctorFactory.h, vtable, name, 8-byte member function pointer) from the
// script pool and appends it to the std::list at +0xC (list node insert 82563908). Names are not known.
#ifndef CSCRIPTMETHODTABLE_H
#define CSCRIPTMETHODTABLE_H

#include "fundamental/Memory.h"
#include <list>

struct sScriptMethod
{
    template <class C>
    sScriptMethod(const char* pName, void (C::*pMethod)()) : m_pName(pName)
    {
        *(unsigned long long*)m_aMethod = *(unsigned long long*)&pMethod;
    }
    virtual void Call() {}
    const char* m_pName;           // +0x04
    unsigned int m_aMethod[2];     // +0x08 the member function pointer
};

class cScriptMethodTable
{
public:
    typedef std::list<sScriptMethod*, Fun_Runtime::cAllocator<sScriptMethod*, eMem_Script> > cMethodList;

    int m_aPad[3];
    cMethodList m_Methods; // +0x0C
};

#endif // CSCRIPTMETHODTABLE_H
