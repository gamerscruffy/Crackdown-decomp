// PROVISIONAL file name (see classfactory.h).
// Built without /GL (tools/tuflags.txt): LTCG would otherwise drop the unused constructor arguments at every
// static initialiser.
#include "rws/classfactory.h"
#include "fundamental/Memory.h"

#include <map>
#include <string.h>

namespace RWS
{

// PROVISIONAL names: the factory's class map and its entry.
struct sClassEntry
{
    CClassFactory::MakeNewFn m_pMakeNew;
    unsigned int m_Unknown04;
};

struct sClassNameLess : std::binary_function<const char*, const char*, bool>
{
    bool operator()(const char* pA, const char* pB) const { return strcmp(pA, pB) < 0; }
};

typedef std::map<const char*, sClassEntry*, sClassNameLess,
                 Fun_Runtime::cAllocator<std::pair<const char* const, sClassEntry*>, static_cast<eMemType>(35)> > tClassMap;

__declspec(noinline) tClassMap& GetClassMap() // retail 82711138
{
    static tClassMap s_ClassMap;
    return s_ClassMap;
}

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
        void* pEntry = it->second;
        if (pEntry != 0)
        {
            Fun_Runtime::cMemoryBlock block(pEntry, Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
        }
    }
    GetClassMap().clear();
}

} // namespace RWS
