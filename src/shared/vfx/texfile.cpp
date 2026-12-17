// z:\rtw\depts\prog\libraries\shared\vfx\texfile.cpp
#include "vfx/texfile.h"
#include "rwlegacy/src/plcore/bastream.h"
#include "fundamental/Memory.h"
#include <xtl.h>
#include <xgraphics.h>
#include <string.h>
#include "rws/resourcehandler.h"

// PROVISIONAL class: the resource handler for "TPK" resources (retail vtable 820DB1F4); its code sits directly after
// the cTexturePack loaders. UnLoad is the same code as the crowd handler's (folded to retail 82346588).
class cTexturePackResourceHandler : public RWS::CResourceHandler
{
public:
    virtual bool IsHandled(const char* pType);
    virtual void* Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                       unsigned int nSize, unsigned int& nSizeOut);
    virtual bool UnLoad(const char* pType, void* pResource, unsigned int nSize);
};

namespace VFX
{

// retail 825F37F8. Reads a whole pack from an open file: the header, the CPU block (name table, strings, texture
// headers) and the texture bits, then turns the name offsets into pointers and points each texture at its bits.
cTexturePack::cTexturePack(HANDLE file, const eMemType memtype)
{
    DWORD read;
    ReadFile(file, &Header, sizeof(Header), &read, 0);

    const unsigned int cached_size = Header.NumTextures * (sizeof(char*) + sizeof(D3DBaseTexture)) + Header.StringSize;
    CachedData = new unsigned char[cached_size];
    ReadFile(file, CachedData, cached_size, &read, 0);

    PhysicalData = Fun_Runtime::FunMalloc_Contiguous(Header.PhysicalSize, 0x1000, memtype, PAGE_READWRITE | PAGE_WRITECOMBINE,
                                                     Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
    ReadFile(file, PhysicalData, Header.PhysicalSize, &read, 0);

    Names = reinterpret_cast<char**>(CachedData);
    StringData = reinterpret_cast<char*>(Names + Header.NumTextures);
    Textures = reinterpret_cast<D3DBaseTexture*>(StringData + Header.StringSize);
    for (unsigned int i = 0; i < Header.NumTextures; ++i)
    {
        Names[i] += reinterpret_cast<unsigned int>(StringData);
        XGOffsetResourceAddress(&Textures[i], PhysicalData);
    }
}

// retail 825F3970. The same load from a RenderWare stream.
cTexturePack::cTexturePack(RwStream* stream, const eMemType memtype)
{
    RwStreamRead(stream, &Header, sizeof(Header));

    const unsigned int cached_size = Header.NumTextures * (sizeof(char*) + sizeof(D3DBaseTexture)) + Header.StringSize;
    CachedData = new unsigned char[cached_size];
    RwStreamRead(stream, CachedData, cached_size);

    PhysicalData = Fun_Runtime::FunMalloc_Contiguous(Header.PhysicalSize, 0x1000, memtype, PAGE_READWRITE | PAGE_WRITECOMBINE,
                                                     Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
    RwStreamRead(stream, PhysicalData, Header.PhysicalSize);

    Names = reinterpret_cast<char**>(CachedData);
    StringData = reinterpret_cast<char*>(Names + Header.NumTextures);
    Textures = reinterpret_cast<D3DBaseTexture*>(StringData + Header.StringSize);
    for (unsigned int i = 0; i < Header.NumTextures; ++i)
    {
        Names[i] += reinterpret_cast<unsigned int>(StringData);
        XGOffsetResourceAddress(&Textures[i], PhysicalData);
    }
}

// retail 825F3AD0
unsigned int cTexturePack::FindTexture(const char* name) const
{
    for (unsigned int i = 0; i < Header.NumTextures; ++i)
    {
        if (_stricmp(name, Names[i]) == 0)
        {
            return i;
        }
    }
    return ~0u;
}

// retail 825F3B40
D3DTexture* cTexturePack::GetTexture(const char* name) const
{
    const unsigned int index = FindTexture(name);
    if (index != ~0u)
    {
        D3DBaseTexture* texture = &Textures[index];
        if (texture->GetType() == D3DRTYPE_TEXTURE)
        {
            return static_cast<D3DTexture*>(texture);
        }
    }
    return 0;
}

} // namespace VFX

// retail 825F3B98
void* cTexturePackResourceHandler::Load(const char* pName, const char* pType, const char* pFile, RwStream* pStream,
                                        unsigned int nSize, unsigned int& nSizeOut)
{
    nSizeOut = nSize;
    int nMemType = 0;
    if (strcmp(pName, "hudtextures.tpk") == 0)
    {
        nMemType = 0x33;
    }
    return new VFX::cTexturePack(pStream, static_cast<eMemType>(nMemType));
}

bool cTexturePackResourceHandler::UnLoad(const char* pType, void* pResource, unsigned int nSize)
{
    Fun_Runtime::FunFree(pResource, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
    return true;
}

// retail 825F3C30 (leaf, no .pdata)
bool cTexturePackResourceHandler::IsHandled(const char* pType)
{
    return strcmp(pType, "TPK") == 0;
}
