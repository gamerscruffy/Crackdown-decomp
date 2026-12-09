// z:\rtw\depts\prog\libraries\shared\crowd\rwstudio\ccrowdskinresourcehandler.cpp
// Two handlers live here:
//   cCrowdSkinResourceHandler (Burn name; vtable 82096BEC): B_PSKN / B_PSKN_R skins, whose vertex and index data
//     get D3D buffer headers.
//   cCrowdStaticMeshResourceHandler (PROVISIONAL name, not in Burn; vtable 82096C10): B_SMSH / B_SMSHP / B_SMSHP_R,
//     loaded as plain blocks. Its UnLoad slot is the shared retail 82A25DD0 and its ReleaseStreamed slot is the same
//     retail function as the skin's (82346D38, folded), so neither is written separately here.
// Static initialisers 82B193E8 / 82B19448 are not written (they need the base constructor from cresourcehandler.cpp).
#include "rws/resourcehandler.h"
#include "rwlegacy/src/plcore/bastream.h"
#include "crowd/hierarchy/hierarchyrtw.h"
#include "fundamental/Memory.h"
#include <xtl.h>
#include <xgraphics.h>
#include <string.h>

// Kernel export (xboxkrnl ordinal 196, import thunk retail 82742560); not declared by the XDK headers.
extern "C" DWORD __stdcall MmQueryAddressProtect(void* pAddress);

class cCrowdSkinResourceHandler : public RWS::CResourceHandler
{
public:
    virtual void* Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                       unsigned int nSize, unsigned int& nSizeOut);
    virtual bool UnLoad(const char* pType, void* pResource, unsigned int nSize);
    virtual bool IsHandled(const char* pType);
    virtual void* FixupStreamed_MainThread(void* pResource, unsigned int nSize, const char* pType);
    virtual void ReleaseStreamed(void* pResource, const char* pType, unsigned int nSize);
};

class cCrowdStaticMeshResourceHandler : public RWS::CResourceHandler // PROVISIONAL name
{
public:
    virtual void* Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                       unsigned int nSize, unsigned int& nSizeOut);
    virtual bool IsHandled(const char* pType);
};

// retail 823466B8. Burn's file has one helper, D3DFixupSkin; this is the full skin (0x24-byte vertices).
static void D3DFixupSkin(sHierarchySkin* pSkin)
{
    DWORD usage = 0;
    unsigned int nVertexBytes = (pSkin->m_pVertices->m_nCount * 0x24 + 0x1F) & ~0x1F;
    if ((MmQueryAddressProtect(pSkin) & (PAGE_NOCACHE | PAGE_WRITECOMBINE)) == 0)
    {
        usage = D3DUSAGE_CPU_CACHED_MEMORY;
    }
    D3DVertexBuffer* pVB = new (eMem_Anim, __FILE__, 49) D3DVertexBuffer;
    XGSetVertexBufferHeader(nVertexBytes, usage, D3DPOOL_MANAGED, 0, pVB);
    XGOffsetResourceAddress(pVB, pSkin->m_pVertices->m_pResource);
    pSkin->m_pVertices->m_pResource = pVB;

    unsigned int nIndexCount = pSkin->m_pIndices->m_nCount;
    D3DIndexBuffer* pIB = new (eMem_Anim, __FILE__, 65) D3DIndexBuffer;
    XGSetIndexBufferHeader((nIndexCount * 2 + 0x1F) & ~0x1F, usage, D3DFMT_INDEX16, D3DPOOL_MANAGED, 0, pIB);
    XGOffsetResourceAddress(pIB, pSkin->m_pIndices->m_pResource);
    pSkin->m_pIndices->m_pResource = pIB;
}

// retail 823467B0. PROVISIONAL name: the reduced (B_PSKN_R, 0x18-byte vertices) twin of D3DFixupSkin.
static void D3DFixupSkinReduced(sHierarchySkin* pSkin)
{
    DWORD usage = 0;
    unsigned int nVertexBytes = (pSkin->m_pVertices->m_nCount * 0x18 + 0x1F) & ~0x1F;
    if ((MmQueryAddressProtect(pSkin) & (PAGE_NOCACHE | PAGE_WRITECOMBINE)) == 0)
    {
        usage = D3DUSAGE_CPU_CACHED_MEMORY;
    }
    D3DVertexBuffer* pVB = new (eMem_Anim, __FILE__, 95) D3DVertexBuffer;
    XGSetVertexBufferHeader(nVertexBytes, usage, D3DPOOL_MANAGED, 0, pVB);
    XGOffsetResourceAddress(pVB, pSkin->m_pVertices->m_pResource);
    pSkin->m_pVertices->m_pResource = pVB;

    unsigned int nIndexCount = pSkin->m_pIndices->m_nCount;
    D3DIndexBuffer* pIB = new (eMem_Anim, __FILE__, 111) D3DIndexBuffer;
    XGSetIndexBufferHeader((nIndexCount * 2 + 0x1F) & ~0x1F, usage, D3DFMT_INDEX16, D3DPOOL_MANAGED, 0, pIB);
    XGOffsetResourceAddress(pIB, pSkin->m_pIndices->m_pResource);
    pSkin->m_pIndices->m_pResource = pIB;
}

// retail 823468A8
void* cCrowdSkinResourceHandler::Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                                      unsigned int nSize, unsigned int& nSizeOut)
{
    nSizeOut = nSize;
    sHierarchySkin* pSkin = (sHierarchySkin*)Fun_Runtime::AllocateNormal(nSize, 16, eMem_Varying_Character_GFX);
    RwStreamRead(pStream, pSkin, nSizeOut);
    if (strcmp(pType, "B_PSKN") == 0)
    {
        HierarchyFixupPSKN_Common(pSkin);
        D3DFixupSkin(pSkin);
    }
    else
    {
        HierarchyFixupPSKN_Reduced(pSkin);
        D3DFixupSkinReduced(pSkin);
    }
    return pSkin;
}

// retail 823469B8
static __forceinline void FreeMemoryBlock(void* p, Fun_Runtime::eMemCtorType type)
{
    Fun_Runtime::cMemoryBlock block(p, type);
    block.Deallocate();
}

bool cCrowdSkinResourceHandler::UnLoad(const char* pType, void* pResource, unsigned int nSize)
{
    sHierarchySkin* pSkin = (sHierarchySkin*)pResource;
    void* pIB = pSkin->m_pIndices->m_pResource;
    void* pVB = pSkin->m_pVertices->m_pResource;
    if (pIB != 0)
        FreeMemoryBlock(pIB, Fun_Runtime::eMemCtorType_New);
    if (pVB != 0)
        FreeMemoryBlock(pVB, Fun_Runtime::eMemCtorType_New);
    FreeMemoryBlock(pResource, Fun_Runtime::eMemCtorType_None); // freed without a null check
    return true;
}

// retail 82346A50 (leaf, no .pdata)
bool cCrowdSkinResourceHandler::IsHandled(const char* pType)
{
    return strcmp(pType, "B_PSKN") == 0 || strcmp(pType, "B_PSKN_R") == 0;
}

// retail 82346AD0: streamed skins arrive already read; the type name's "_R" suffix picks the reduced fixup.
void* cCrowdSkinResourceHandler::FixupStreamed_MainThread(void* pResource, unsigned int nSize, const char* pType)
{
    int nLen = (int)strlen(pType);
    if (nLen > 2 && pType[nLen - 2] == '_' && pType[nLen - 1] == 'R')
    {
        HierarchyFixupPSKN_Reduced(pResource);
        D3DFixupSkinReduced((sHierarchySkin*)pResource);
        return pResource;
    }
    HierarchyFixupPSKN_Common(pResource);
    D3DFixupSkin((sHierarchySkin*)pResource);
    return pResource;
}

// retail 82346B68
void* cCrowdStaticMeshResourceHandler::Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                                            unsigned int nSize, unsigned int& nSizeOut)
{
    if (strcmp(pType, "B_SMSH") == 0)
    {
        nSizeOut = nSize;
        void* pResource = Fun_Runtime::FunMalloc(nSize, 0, eMem_Varying_Character_GFX, false,
                                                 Fun_Runtime::eMemCtorType_None, __FILE__, 227);
        RwStreamRead(pStream, pResource, nSizeOut);
        return pResource;
    }
    if (strcmp(pType, "B_SMSHP") == 0 || strcmp(pType, "B_SMSHP_R") == 0)
    {
        nSizeOut = nSize;
        void* pResource = Fun_Runtime::FunMalloc(nSize, 0, eMem_Varying_Character_GFX, false,
                                                 Fun_Runtime::eMemCtorType_None, __FILE__, 239);
        RwStreamRead(pStream, pResource, nSizeOut);
        return pResource;
    }
    return 0;
}

// retail 82346C80 (leaf, no .pdata)
bool cCrowdStaticMeshResourceHandler::IsHandled(const char* pType)
{
    return strcmp(pType, "B_SMSH") == 0 || strcmp(pType, "B_SMSHP") == 0 || strcmp(pType, "B_SMSHP_R") == 0;
}

// retail 82346D38: frees the D3D buffer headers; the resource block itself belongs to the streaming system.
void cCrowdSkinResourceHandler::ReleaseStreamed(void* pResource, const char* pType, unsigned int nSize)
{
    sHierarchySkin* pSkin = (sHierarchySkin*)pResource;
    D3DVertexBuffer* pVB = (D3DVertexBuffer*)pSkin->m_pVertices->m_pResource;
    delete (D3DIndexBuffer*)pSkin->m_pIndices->m_pResource;
    delete pVB;
}
