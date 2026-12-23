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

// retail 82711220 - PROVISIONAL name: looks the class name up in the factory map and creates an instance with its MakeNew callback; the new
// handler is then attached (vslot 0x14, 0x4) and, unless the class is "cStaticEnvironment", finalised through vslot 0x1C.
void* sub_82711220(const char* pName, void* pParam2, void* pParam3)
{
    tClassMap::iterator it = GetClassMap().find(pName);
    if (it == GetClassMap().end() || it->second == 0 || it->second->m_pMakeNew == 0)
        return 0;
    typedef void* (*tMakeNew2)(void*, void*);
    int* pObject = (int*)((tMakeNew2)it->second->m_pMakeNew)(pParam2, pParam3);
    if (pObject != 0)
    {
        char aResult[16];
        typedef void (*tAttach)(void*, void*, void*);
        typedef void (*tOnCreate)(void*, void*);
        typedef void (*tFinish)(void*);
        ((tAttach)(*(int**)pObject)[0x14 / 4])(aResult, pObject, pParam2);
        ((tOnCreate)(*(int**)pObject)[0x4 / 4])(pObject, pParam2);
        if (strcmp(pName, "cStaticEnvironment") != 0)
            ((tFinish)(*(int**)pObject)[0x1C / 4])(pObject);
    }
    return pObject;
}

} // namespace RWS
