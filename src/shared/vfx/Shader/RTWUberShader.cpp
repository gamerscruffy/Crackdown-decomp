// RTWUberShader.cpp (part): per-technique shader compile loops.
// Each loop builds a define list ({name,value}... terminated by {0,0}) and compiles 5 variants.
#include "vfx/VFXTexture.h"
#include "gamerenderer/cLODClump.h"
#include <xtl.h>

extern void sub_82555490(void* pOut, int nVariant);                                     // retail 82555490
extern unsigned char sub_82554F80(void* pDefines, const char* pVS, const char* pPS, void* pSlot); // retail 82554F80 (COMPILE_VS/COMPILE_PS)

extern char g_UberShaderSlots_830BCB10[]; // 8-byte slots, one block of 5 per technique
extern char g_UberEmptyString_820790B8[];

struct tDefine
{
    const char* m_pName;
    const char* m_pValue;
};

struct tShaderHolder
{
    tDefine* m_pTerminator;
    int      m_nUnknown[3];
};

D3DTexture* g_pStreetGlowTexture;            // retail 82DE4000 PROVISIONAL name
unsigned char g_bStreetGlowReload;           // retail 82BA7B28 PROVISIONAL name

// retail 82555268 PROVISIONAL name: loads d:\VFX\Streetglow.dds, releasing the old one when a reload was requested
bool RTWUberShader_LoadStreetGlow()
{
    if (g_bStreetGlowReload == 0)
    {
        if (g_pStreetGlowTexture != 0)
            return true;
    }
    else
    {
        g_bStreetGlowReload = 0;
        if (g_pStreetGlowTexture != 0)
        {
            g_pStreetGlowTexture->Release();
            g_pStreetGlowTexture = 0;
        }
    }
    VFX::LoadVFXTexture(GameRenderer::g_pD3DDevice, "d:\\VFX\\Streetglow.dds", &g_pStreetGlowTexture);
    return true;
}


#define UBER_STR_NORMAL_MAP "NORMAL_MAP"

// retail 82556B10
void RTWUberShader_CompileVariants_82556B10()
{
    for (int nVariant = 0; nVariant < 5; nVariant++)
    {
        tDefine aDefines[1];
        tShaderHolder holder;
        holder.m_pTerminator = &aDefines[0];
        sub_82555490(&holder, nVariant);
        holder.m_pTerminator->m_pName = 0;
        holder.m_pTerminator->m_pValue = 0;
        const char* pVS = "vsMain";
        const char* pPS = "psMain";
        if (nVariant == 4)
        {
            pVS = "vsMainNormalDepth";
            pPS = "psMainNormalDepth";
        }
        sub_82554F80(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + nVariant * 8);
    }
}

// retail 82556C90 (slots 830BCB38)
void RTWUberShader_CompileVariants_82556C90()
{
    for (int nVariant = 0; nVariant < 5; nVariant++)
    {
        tDefine aDefines[2];
        tShaderHolder holder;
        aDefines[0].m_pName = UBER_STR_NORMAL_MAP;
        aDefines[0].m_pValue = g_UberEmptyString_820790B8;
        holder.m_pTerminator = &aDefines[1];
        sub_82555490(&holder, nVariant);
        holder.m_pTerminator->m_pName = 0;
        holder.m_pTerminator->m_pValue = 0;
        const char* pVS = "vsMain";
        const char* pPS = "psMain";
        if (nVariant == 4)
        {
            pVS = "vsMainNormalDepth";
            pPS = "psMainNormalDepth";
        }
        sub_82554F80(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + 0x28 + nVariant * 8);
    }
}

// Template for the one-define variants: defines DEFNAME="" and compiles 5 variants into slot block SLOTOFF.
#define UBER_ONE_DEFINE_LOOP_EX(FUNCNAME, DEFNAME, SLOTOFF, VS, PS, VSND, PSND)                                              \
void FUNCNAME()                                                                                      \
{                                                                                                    \
    for (int nVariant = 0; nVariant < 5; nVariant++)                                                 \
    {                                                                                                \
        tDefine aDefines[2];                                                                         \
        tShaderHolder holder;                                                                        \
        aDefines[0].m_pName = DEFNAME;                                                               \
        aDefines[0].m_pValue = g_UberEmptyString_820790B8;                                           \
        holder.m_pTerminator = &aDefines[1];                                                         \
        sub_82555490(&holder, nVariant);                                                             \
        holder.m_pTerminator->m_pName = 0;                                                           \
        holder.m_pTerminator->m_pValue = 0;                                                          \
        const char* pVS = VS;                                                                        \
        const char* pPS = PS;                                                                        \
        if (nVariant == 4)                                                                           \
        {                                                                                            \
            pVS = VSND;                                                                              \
            pPS = PSND;                                                               \
        }                                                                                            \
        sub_82554F80(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + (SLOTOFF) + nVariant * 8);     \
    }                                                                                                \
}

#define UBER_ONE_DEFINE_LOOP(FUNCNAME, DEFNAME, SLOTOFF) \
    UBER_ONE_DEFINE_LOOP_EX(FUNCNAME, DEFNAME, SLOTOFF, "vsMain", "psMain", "vsMainNormalDepth", "psMainNormalDepth")

// retail 82557060 (slots 830BCB60)
UBER_ONE_DEFINE_LOOP(RTWUberShader_CompileVariants_82557060, "LIGHTMAP", 0x50)

// retail 82557550 (slots 830BCC00)
UBER_ONE_DEFINE_LOOP(RTWUberShader_CompileVariants_82557550, "NEON", 0xF0)

// retail 82557950 (slots 830BCCA0)
UBER_ONE_DEFINE_LOOP_EX(RTWUberShader_CompileVariants_82557950, "LODGEO", 0x190, "vsMainGeo", "psMainGeo", "vsMainGeoNormalDepth", "psMainGeoNormalDepth")

// retail 82557A48 (slots 830BCCC8)
UBER_ONE_DEFINE_LOOP_EX(RTWUberShader_CompileVariants_82557A48, "LODVCOL", 0x1B8, "vsMainVCol", "psMainVCol", "vsMainVColNormalDepth", "psMainVColNormalDepth")

// retail 82557B40 (slots 830BCCF0)
UBER_ONE_DEFINE_LOOP(RTWUberShader_CompileVariants_82557B40, "DAMAGEMAP", 0x1E0)

// Template for the two-define variants.
#define UBER_TWO_DEFINE_LOOP(FUNCNAME, DEFA, DEFB, SLOTOFF, VS, PS)                                  \
void FUNCNAME()                                                                                      \
{                                                                                                    \
    for (int nVariant = 0; nVariant < 5; nVariant++)                                                 \
    {                                                                                                \
        tDefine aDefines[3];                                                                         \
        tShaderHolder holder;                                                                        \
        aDefines[0].m_pName = DEFA;                                                                  \
        aDefines[0].m_pValue = g_UberEmptyString_820790B8;                                           \
        aDefines[1].m_pName = DEFB;                                                                  \
        aDefines[1].m_pValue = g_UberEmptyString_820790B8;                                           \
        holder.m_pTerminator = &aDefines[2];                                                         \
        sub_82555490(&holder, nVariant);                                                             \
        holder.m_pTerminator->m_pName = 0;                                                           \
        holder.m_pTerminator->m_pValue = 0;                                                          \
        const char* pVS = "vsMain";                                                                  \
        const char* pPS = "psMain";                                                                  \
        if (nVariant == 4)                                                                           \
        {                                                                                            \
            pVS = "vsMainNormalDepth";                                                               \
            pPS = "psMainNormalDepth";                                                               \
        }                                                                                            \
        if (nVariant != 4) { pVS = VS; pPS = PS; }                                                   \
        sub_82554F80(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + (SLOTOFF) + nVariant * 8);     \
    }                                                                                                \
}

// retail 82557238 (slots 830BCB88)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_82557238, "LIGHTMAP", "LAYERED", 0x78, "vsMainLayered", "psMainLayered")

// retail 82557340 (slots 830BCBB0)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_82557340, "LIGHTMAP", "TERRAIN", 0xA0, "vsMainTerrain", "psMainTerrain")

// retail 82557448 (slots 830BCBD8)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_82557448, "LIGHTMAP", "ROAD", 0xC8, "vsMainRoad", "psMainRoad")

// retail 82557648 (slots 830BCC28)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_82557648, "LIGHTMAP", "WINDOW", 0x118, "vsMain", "psMain")

// retail 82557848 (slots 830BCC78)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_82557848, "LIGHTMAP", "AGENCYBILLBOARD", 0x168, "vsMain", "psMain")

// retail 82557D18 (slots 830BCD18): three defines
void RTWUberShader_CompileVariants_82557D18()
{
    for (int nVariant = 0; nVariant < 5; nVariant++)
    {
        tDefine aDefines[4];
        tShaderHolder holder;
        aDefines[0].m_pName = "SHADE_CARPAINT";
        aDefines[0].m_pValue = g_UberEmptyString_820790B8;
        aDefines[1].m_pName = UBER_STR_NORMAL_MAP;
        aDefines[1].m_pValue = g_UberEmptyString_820790B8;
        aDefines[2].m_pName = "DAMAGEMAP";
        aDefines[2].m_pValue = g_UberEmptyString_820790B8;
        holder.m_pTerminator = &aDefines[3];
        sub_82555490(&holder, nVariant);
        holder.m_pTerminator->m_pName = 0;
        holder.m_pTerminator->m_pValue = 0;
        const char* pVS = "vsMain";
        const char* pPS = "psMain";
        if (nVariant == 4)
        {
            pVS = "vsMainNormalDepth";
            pPS = "psMainNormalDepth";
        }
        sub_82554F80(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + 0x208 + nVariant * 8);
    }
}

// retail 82557750 (slots 830BCC50)
UBER_ONE_DEFINE_LOOP_EX(RTWUberShader_CompileVariants_82557750, "WINDOW_INTERIOR", 0x140, "vsWindowInterior", "psWindowInterior", "vsWindowInteriorNormalDepth", "psMainNormalDepth")

// retail 825588D0 (slots 830BCDE8)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_825588D0, "FORTSURF", UBER_STR_NORMAL_MAP, 0x2D8, "vsMain", "psMain")
