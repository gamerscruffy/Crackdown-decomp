// z:\rtw\depts\prog\libraries\shared\crowd\rwstudio\ccrowdanimresourcehandler.cpp
// Burn: cCrowdAnimResourceHandler : RWS::CResourceHandler (4 bytes), one global instance g_CrowdAnimResourceHandler
// (retail 82BAEFB4, vtable 82096BC8; static initialiser 82B19388 not written: it needs the base constructor's
// handler-list insert from cresourcehandler.cpp). The destructor slot is the shared deleting dtor 82598668.
#include "rws/resourcehandler.h"
#include "rwlegacy/src/plcore/bastream.h"
#include "crowd/hierarchy/hierarchyrtw.h"
#include "fundamental/Memory.h"
#include <string.h>

class cCrowdAnimResourceHandler : public RWS::CResourceHandler
{
public:
    virtual void* Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                       unsigned int nSize, unsigned int& nSizeOut);
    virtual bool UnLoad(const char* pType, void* pResource, unsigned int nSize);
    virtual bool IsHandled(const char* pType);
};

// retail 82346368
void* cCrowdAnimResourceHandler::Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                                      unsigned int nSize, unsigned int& nSizeOut)
{
    nSizeOut = nSize;
    void* pResource = Fun_Runtime::AllocateNormal(nSize, 16, eMem_Character_Anims);
    RwStreamRead(pStream, pResource, nSizeOut);

    if (strcmp(pType, "B_PANIM") == 0)
    {
        return HierarchyFixupPANM(pResource);
    }
    if (strcmp(pType, "BASE_B_PANIM") == 0)
    {
        HierarchyFixupPANMB(pResource);
        return pResource;
    }
    if (strcmp(pType, "B_PSKL") == 0)
    {
        HierarchyFixupPSKL(pResource);
        return pResource;
    }
    if (strcmp(pType, "ANM") == 0)
    {
        return pResource;
    }
    // ORIGINAL BUG: an unhandled type leaks the block just read.
    return 0;
}

// retail 82346588
bool cCrowdAnimResourceHandler::UnLoad(const char* pType, void* pResource, unsigned int nSize)
{
    Fun_Runtime::FunFree(pResource, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
    return true;
}

// retail 823465C8 (leaf, no .pdata)
bool cCrowdAnimResourceHandler::IsHandled(const char* pType)
{
    return strcmp(pType, "B_PANIM") == 0 || strcmp(pType, "BASE_B_PANIM") == 0 || strcmp(pType, "B_PSKL") == 0 ||
           strcmp(pType, "ANM") == 0;
}
