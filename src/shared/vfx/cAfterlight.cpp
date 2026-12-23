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

extern int g_aDeviceHolder_82D07F98[]; // [1] = device
extern int g_aShaderSet0_82C64000[];   // PROVISIONAL: 3-int slots written by the loaders below
extern int g_aShaderSet1_82C6400C[];
extern int g_aShaderSet2_82C64018[];
extern int g_aShaderSet3_82C64024[];
extern int g_aShaderSet4_82C64030[];
extern int g_nQuality_82DE4228;
extern int g_aShaderTable_82DE4104[];
extern int g_nLastQuality_82BA7054;
extern void sub_825A39A0(int pDevice, int nArg, int* p1, int* p2, int* p3); // cAfterlight shader loaders, declared only
extern void sub_825A3F50(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A4248(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A4818(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A4D38(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A2120();

// retail 825A52D8 PROVISIONAL name: cAfterlight setup - loads the five shader sets, publishes them in the table at 82DE4104 and reloads the drop shadow texture when the quality value changed
void Afterlight_Setup_825A52D8()
{
    int pDevice = g_aDeviceHolder_82D07F98[1];
    sub_825A39A0(pDevice, 8, g_aShaderSet0_82C64000 + 2, g_aShaderSet0_82C64000, g_aShaderSet0_82C64000 + 1);
    sub_825A3F50(pDevice, g_aShaderSet1_82C6400C + 2, g_aShaderSet1_82C6400C, g_aShaderSet1_82C6400C + 1);
    sub_825A4248(pDevice, g_aShaderSet2_82C64018 + 2, g_aShaderSet2_82C64018, g_aShaderSet2_82C64018 + 1);
    sub_825A4818(pDevice, g_aShaderSet3_82C64024 + 2, g_aShaderSet3_82C64024, g_aShaderSet3_82C64024 + 1);
    sub_825A4D38(pDevice, g_aShaderSet4_82C64030 + 2, g_aShaderSet4_82C64030, g_aShaderSet4_82C64030 + 1);
    sub_825A2120();
    int nQuality = g_nQuality_82DE4228;
    g_aShaderTable_82DE4104[1] = (int)g_aShaderSet0_82C64000;
    g_aShaderTable_82DE4104[2] = (int)g_aShaderSet2_82C64018;
    g_aShaderTable_82DE4104[5] = (int)g_aShaderSet4_82C64030;
    g_aShaderTable_82DE4104[6] = (int)g_aShaderSet4_82C64030;
    g_aShaderTable_82DE4104[7] = (int)g_aShaderSet2_82C64018;
    if (g_nLastQuality_82BA7054 != nQuality)
    {
        g_nLastQuality_82BA7054 = nQuality;
        LoadDropShadowTexture();
    }
}

} // namespace VFX
