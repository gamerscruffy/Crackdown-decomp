// z:\rtw\depts\prog\libraries\shared\vfx\vfxtexture.cpp
#include "vfx/VFXTexture.h"
#include "vfx/texfile.h"
#include <xtl.h>
#include <d3dx9.h>
#include <stdio.h>
#include <string.h>

namespace VFX
{

static bool s_bTexturePackLoaded;       // retail 82DE4481 (PROVISIONAL name)
static cTexturePack* s_pTexturePack;    // retail 82DE4490 (PROVISIONAL name): 0 if the pack failed to open

// retail 825F3C70
bool FindVFXTexture(const char* filename, D3DBaseTexture** texture, const D3DRESOURCETYPE type)
{
    if (!s_bTexturePackLoaded)
    {
        HANDLE file = CreateFileA("d:\\vfx_textures.tpk", GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        cTexturePack* pack = 0;
        if (file != INVALID_HANDLE_VALUE)
        {
            pack = new cTexturePack(file, eMem_Effects);
            CloseHandle(file);
        }
        s_pTexturePack = pack;
        s_bTexturePackLoaded = true;
    }

    *texture = 0;
    if (s_pTexturePack == 0)
    {
        return false;
    }

    const char* name_start = filename;
    for (const char* p = filename; *p != '\0'; ++p)
    {
        if (*p == ':' || *p == '/' || *p == '\\')
        {
            name_start = p + 1;
        }
    }
    const char* extension = strrchr(filename, '.');
    if (name_start < extension)
    {
        char name[MAX_PATH];
        strncpy(name, name_start, extension - name_start);
        name[extension - name_start] = '\0';
        if (type == D3DRTYPE_TEXTURE)
        {
            D3DTexture* found = s_pTexturePack->GetTexture(name);
            if (found != 0)
            {
                found->AddRef();
                *texture = found;
                return true;
            }
        }
        else if (type == D3DRTYPE_CUBETEXTURE)
        {
            D3DCubeTexture* found = s_pTexturePack->GetCubeTexture(name);
            if (found != 0)
            {
                found->AddRef();
                *texture = found;
                return true;
            }
        }
    }
    return false;
}

// retail 825F3E40. Falls back to loading the loose file through D3DX.
HRESULT LoadVFXTexture(D3DDevice* device, const char* filename, D3DTexture** texture)
{
    if (FindVFXTexture(filename, reinterpret_cast<D3DBaseTexture**>(texture), D3DRTYPE_TEXTURE))
    {
        return S_OK;
    }
    // The message's debug output is compiled out of this build; the formatting is not.
    char message[1024];
    sprintf(message, "LoadVFXTexture: %s\n", filename);
    return D3DXCreateTextureFromFileA(device, filename, texture);
}

} // namespace VFX
