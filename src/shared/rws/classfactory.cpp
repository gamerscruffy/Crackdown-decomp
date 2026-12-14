// PROVISIONAL file name (see classfactory.h).
// Not built: defining the registrar's constructor in a linked unit lets LTCG drop its unused arguments at every
// static initialiser (about 190 of them stop matching). The bodies below match on their own.
#if 0
#include "rws/classfactory.h"
#include "fundamental/Memory.h"

namespace RWS
{

// retail 82711348
CClassFactory::CRegistrar::CRegistrar(const char* pName, MakeNewFn pMakeNew, unsigned int size, bool bUnknown)
{
    sClassEntry* pEntry = new(static_cast<eMemType>(0x23), __FILE__, 186) sClassEntry;
    pEntry->m_pMakeNew = pMakeNew;
    pEntry->m_Unknown04 = 0;
    GetClassMap().insert(tClassMap::value_type(pName, pEntry));
}

// retail 827113B0
CClassFactory::CRegistrar::~CRegistrar()
{
    for (tClassMap::iterator it = GetClassMap().begin(); it != GetClassMap().end(); ++it)
    {
        delete it->second;
    }
    GetClassMap().clear();
}

} // namespace RWS
#endif
