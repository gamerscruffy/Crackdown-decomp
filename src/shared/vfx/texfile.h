// z:\rtw\depts\prog\libraries\shared\vfx\texfile.h
// A texture pack (.tpk): a 12-byte header, then the name table, the name strings and one D3D texture header per texture
// (CPU memory), then the texture bits (physical memory). Retail's class is 0x24 bytes. Class and member names from
// Burn's PDB (Renderer::cTexturePack, 0x84 there: it adds Hashes, file/pack names, load events); each retail offset
// checked against the code. Retail keeps it in vfx\texfile.cpp; the namespace is PROVISIONAL.
#ifndef VFX_TEXFILE_H
#define VFX_TEXFILE_H

#include <xtl.h>
#include "fundamental/Memory.h"

struct RwStream;

namespace VFX
{

// Burn PDB layout.
struct TexturePackHeader
{
    unsigned int NumTextures;  // +0x0
    unsigned int StringSize;   // +0x4: bytes of name strings after the name table
    unsigned int PhysicalSize; // +0x8: bytes of texture bits
};

class cTexturePack
{
public:
    cTexturePack(HANDLE file, const eMemType memtype);     // retail 825F37F8
    cTexturePack(RwStream* stream, const eMemType memtype); // retail 825F3970

    unsigned int FindTexture(const char* name) const; // retail 825F3AD0: the texture's index, or ~0 if absent
    D3DTexture* GetTexture(const char* name) const;   // retail 825F3B40: 0 if absent or not a 2D texture
    // Inlined into FindVFXTexture 825F3C70.
    D3DCubeTexture* GetCubeTexture(const char* name) const
    {
        const unsigned int index = FindTexture(name);
        if (index != ~0u)
        {
            D3DBaseTexture* texture = &Textures[index];
            if (texture->GetType() == D3DRTYPE_CUBETEXTURE)
            {
                return static_cast<D3DCubeTexture*>(texture);
            }
        }
        return 0;
    }

private:
    TexturePackHeader Header;   // +0x00
    char** Names;               // +0x0C: offsets into StringData until the constructor fixes them up
    char* StringData;           // +0x10
    D3DBaseTexture* Textures;   // +0x14: NumTextures headers, 0x34 bytes each
    unsigned char* CachedData;  // +0x18: the CPU block Names, StringData and Textures live in
    void* PhysicalData;         // +0x1C
    bool bFreeData;             // +0x20: never set by the constructors retail has
};

} // namespace VFX

#endif // VFX_TEXFILE_H
