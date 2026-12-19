// z:\rtw\depts\prog\libraries\shared\vfx\cSkybox.cpp (part: retail 825B1D40.., only the scattering block's constructor
// so far).
#include "vfx/cSkybox.h"
#include "vfx/VFXTexture.h"
#include "gamerenderer/cLODClump.h"
#include <xtl.h>

namespace VFX
{

float g_fUnknown1558[3][3];      // retail 82C64074
float g_fUnknown1548 = 3000.0f; // retail 82C64098
float g_fUnknown154C = 1.0f;    // retail 82C6409C
float g_fUnknown1550 = 0.15f;   // retail 82C640A0
float g_fUnknown1554 = 1.0f;    // retail 82C640A4

// retail 825B1EF8
sSkyScattering::sSkyScattering()
{
    m_AMB.x = 0.2f;
    m_AMB.y = 0.2f;
    m_AMB.z = 0.2f;
    m_BC.x = 0.98f;
    m_BC.y = 0.67f;
    m_BC.z = 0.26f;
    m_fBCB = 1.5f;
    m_DC.x = 0.25f;
    m_DC.y = 0.25f;
    m_DC.z = 0.25f;
    m_fDCB = 1.0f;
    m_AMBF = m_AMB;
    m_BCF = m_BC;
    m_AMBS = m_AMB;
    m_BCS = m_BC;
    m_AMBM = m_AMB;
    m_BCM = m_BC;
    m_fSCB = 16.0f;
}

unsigned char g_bSunFlareLoaded;  // retail 83194DF0 PROVISIONAL name
D3DTexture* g_pSunFlareTexture;   // retail 83194DF4 PROVISIONAL name

// retail 825B51F0 PROVISIONAL name: (re)loads d:\Textures\SunFlare0.dds
void LoadSunFlareTexture()
{
    g_bSunFlareLoaded = 0;
    if (g_pSunFlareTexture != 0)
    {
        g_pSunFlareTexture->Release();
        g_pSunFlareTexture = 0;
    }
    LoadVFXTexture(GameRenderer::g_pD3DDevice, "d:\\Textures\\SunFlare0.dds", &g_pSunFlareTexture);
}

} // namespace VFX
