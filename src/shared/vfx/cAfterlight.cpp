// z:\rtw\depts\prog\libraries\shared\vfx\cAfterlight.cpp (part: the drop shadow texture reload only so far)
#include "vfx/VFXTexture.h"
#include "gamerenderer/cLODClump.h"
#include <xtl.h>

namespace VFX
{

D3DTexture* g_pDropShadowTexture; // retail 82DE40E0 PROVISIONAL name

// retail 8259FC00 PROVISIONAL name: (re)loads d:\VFX\DropShadow.dds, called from cAfterlight's setup (825A52D8)
void LoadDropShadowTexture()
{
    if (g_pDropShadowTexture != 0)
        g_pDropShadowTexture->Release();
    LoadVFXTexture(GameRenderer::g_pD3DDevice, "d:\\VFX\\DropShadow.dds", &g_pDropShadowTexture);
}

} // namespace VFX
