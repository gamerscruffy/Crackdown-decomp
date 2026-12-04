// z:\rtw\depts\prog\libraries\shared\vfx\vfxtexture.h
// Loads the textures the VFX code uses: first from the shared pack d:\vfx_textures.tpk, else from the loose file.
// Function names from Burn's PDB (VFXTexture.obj); retail has one pack, loaded on first use.
#ifndef VFX_VFXTEXTURE_H
#define VFX_VFXTEXTURE_H

#include <xtl.h>

namespace VFX
{

// retail 825F3C70. Looks the file's base name (no folder, no extension) up in the pack; on a hit of the asked type
// AddRefs the texture into *texture and returns true. Only D3DRTYPE_TEXTURE and D3DRTYPE_CUBETEXTURE are looked up.
bool FindVFXTexture(const char* filename, D3DBaseTexture** texture, const D3DRESOURCETYPE type);
// retail 825F3E40
HRESULT LoadVFXTexture(D3DDevice* device, const char* filename, D3DTexture** texture);

} // namespace VFX

#endif // VFX_VFXTEXTURE_H
