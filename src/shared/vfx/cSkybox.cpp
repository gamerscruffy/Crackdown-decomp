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

extern unsigned char g_b82DE409A; // retail 82DE409A (selects 4 sun flare queries instead of 1)
extern float g_f82C63FE0;         // retail 82C63FE0 (0.0f)
extern float g_f82CFF77C;         // retail 82CFF77C (sample count scale)
extern float g_f820722CC;         // retail 820722CC (1.0f)
extern int sub_826C0D38(void* pQuery, void* pData, int nSize, int nFlags); // retail 826C0D38 (D3DQuery_GetData)

D3DQuery* g_pSunFlareQueries[4];       // retail 83194E04 PROVISIONAL name
unsigned char g_bSunFlareIssued[4];    // retail 83194E14 PROVISIONAL name
float g_fSunFlareVisible[4];           // retail 83194E1C PROVISIONAL name

// retail 825B66C0 PROVISIONAL name: collects the previous occlusion query results, then draws the sun flare quad(s)
// (24-byte vertices) once per query bracketed by Issue(BEGIN)/Issue(END); returns the sum of the visibility fractions.
float DrawSunFlareQueries(void* pUnused1, void* pUnused2, void* pUnused3, const float* pVerts)
{
    int nQueries = g_b82DE409A ? 4 : 1;
    D3DDevice* pDevice = GameRenderer::g_pD3DDevice;
    float fTotal = g_f82C63FE0;
    for (int i = 0; i < nQueries; i++)
    {
        int aData[4];
        if (sub_826C0D38(g_pSunFlareQueries[i], aData, 0x10, 0) == 0)
        {
            float fScale = g_f82CFF77C / (float)(unsigned)nQueries;
            float fVis = (float)aData[0] / fScale;
            if (!(fVis < g_f820722CC))
                fVis = g_f820722CC;
            g_fSunFlareVisible[i] = fVis;
            g_bSunFlareIssued[i] = 0;
        }
        if (g_bSunFlareIssued[i] == 0)
            D3DQuery_Issue(g_pSunFlareQueries[i], 2);
        unsigned* pDst = (unsigned*)D3DDevice_BeginVertices(pDevice, (D3DPRIMITIVETYPE)13, 4, 0x18);
        const unsigned* pSrc = (const unsigned*)pVerts;
        for (int v = 0; v < 4; v++)
        {
            pDst[0] = pSrc[0];
            pDst[1] = pSrc[1];
            pDst[2] = pSrc[2];
            pDst[3] = pSrc[3];
            pDst[4] = pSrc[4];
            pDst[5] = pSrc[5];
            pDst += 6;
            pSrc += 6;
        }
        *(unsigned*)((char*)pDevice + 0x30) = *(unsigned*)((char*)pDevice + 0x3314);
        if (g_bSunFlareIssued[i] == 0)
        {
            D3DQuery_Issue(g_pSunFlareQueries[i], 1);
            g_bSunFlareIssued[i] = 1;
        }
        fTotal = g_fSunFlareVisible[i] + fTotal;
    }
    return fTotal;
}

} // namespace VFX
