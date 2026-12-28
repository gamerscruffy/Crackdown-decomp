// RTWUberShader.cpp (part): per-technique shader compile loops.
// Each loop builds a define list ({name,value}... terminated by {0,0}) and compiles 5 variants.
#include "vfx/VFXTexture.h"
#include "gamerenderer/cLODClump.h"
#include <xtl.h>
#include <d3dx9.h>
#include "fundamental/cString.h"
#include <string>

extern void sub_82555490(void* pOut, int nVariant);                                     // retail 82555490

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

extern void* sub_825F40D0(void* pCache, void* pKey);   // retail 825F40D0: vertex shader cache lookup (gap_)
extern void* sub_825F4158(void* pCache, void* pKey);   // retail 825F4158: pixel shader cache lookup (gap_)
extern void sub_826ACD08();                            // retail 826ACD08 (releases the cached shader)
extern void* sub_826B3748(void* pMicrocode);           // retail 826B3748: create vertex shader
extern void* sub_826B3338(void* pMicrocode);           // retail 826B3338: create pixel shader
extern unsigned char g_bShaderCacheEnabled_82BA7A8F;   // retail 82BA7A8F PROVISIONAL name
extern void* g_pShaderCache_82DE4034;                  // retail 82DE4034 PROVISIONAL name
extern const char g_UberShaderFile_820C7EF0[];         // "RTWUberShader.fx"
extern const char g_UberShaderPath_820A4068[];         // "d:\\ScreenRenderer\\RTWUberShader.fx"

extern unsigned int sub_8292D500(const char* pText, unsigned int nSeed); // retail 8292D500 (FNV hash)
extern unsigned int g_nHashSeed_8203D150;                                // retail 8203D150 (0x811C9DC5)

// retail 82554990 (PROVISIONAL name): shader cache key - the hash of the define names/values, profile, entry point and
// source file name.
void* RTWUberShader_CacheKey_82554990(const char* pFile, void* pDefines, const char* pProfile, const char* pEntry)
{
    std::string sKey("");
    if (pDefines != 0)
    {
        for (tDefine* pDefine = (tDefine*)pDefines; pDefine->m_pName != 0; ++pDefine)
        {
            sKey.append(pDefine->m_pName);
            if (pDefine->m_pValue != 0)
                sKey.append(pDefine->m_pValue);
        }
    }
    sKey.append(pProfile);
    sKey.append(pEntry);
    sKey.append("RTWUberShader.fx");
    return (void*)sub_8292D500(sKey.c_str(), g_nHashSeed_8203D150);
}

// retail 82554E50 (PROVISIONAL name): compiles one variant from d:\ScreenRenderer into pOutBuf and returns it (0 on
// failure). pKeyOut receives the cache key.
void* RTWUberShader_Compile_82554E50(void* pDefines, const char* pEntry, const char* pProfile, void* pOutBuf, int nBufSize,
                                     const char* pFile, const char* pFullPath, void** pKeyOut)
{
    *pKeyOut = RTWUberShader_CacheKey_82554990("RTWUberShader.fx", pDefines, pEntry, pProfile);
    ID3DXBuffer* pShader = 0;
    ID3DXBuffer* pErrors = 0;
    void* pResult = 0;
    D3DXCompileShaderFromFileA("d:\\ScreenRenderer\\RTWUberShader.fx", (const D3DXMACRO*)pDefines, 0, pEntry, pProfile, 0,
                               &pShader, &pErrors, 0);
    if (pShader != 0)
    {
        DWORD nSize = pShader->GetBufferSize();
        memcpy(pOutBuf, pShader->GetBufferPointer(), nSize);
        pShader->Release();
        pResult = pOutBuf;
    }
    if (pErrors != 0)
    {
        char szError[0x400];
        Fun_Runtime::Fun_snprintf(szError, 0x400, "Errors : %s\n", (const char*)pErrors->GetBufferPointer());
        pErrors->Release();
    }
    return pResult;
}

// retail 82554F80 (PROVISIONAL name): compiles (or fetches from the cache) the vertex and pixel shader of one variant.
// pDefines is a {name,value}... list terminated by {0,0}; it is copied and "COMPILE_VS" / "COMPILE_PS" is appended for each
// of the two passes. pSlot receives {vertex shader, pixel shader}. Returns true only if both exist.
unsigned char RTWUberShader_CompileShaderPair(void* pDefinesIn, const char* pVS, const char* pPS, void* pSlot)
{
    int* pOut = (int*)pSlot;
    tDefine aDefines[0x40];
    char aMicrocode[0x2800];
    char aErrors[8];
    char aVSName[11] = "COMPILE_VS";
    char aPSName[11] = "COMPILE_PS";
    char aVSProfile[28] = "vs_3_0";
    char aPSProfile[28] = "ps_3_0";

    int nCount = 0;
    tDefine* pSrc = (tDefine*)pDefinesIn;
    if (pSrc)
    {
        while (pSrc[nCount].m_pName)
        {
            aDefines[nCount] = pSrc[nCount];
            ++nCount;
        }
        aDefines[nCount].m_pName = 0;
        aDefines[nCount].m_pValue = 0;
        ++nCount;
    }
    aDefines[nCount].m_pName = 0;
    aDefines[nCount].m_pValue = 0;
    if (nCount != 0)
        aDefines[nCount - 1].m_pName = aVSName;

    pOut[0] = 0;
    if (g_bShaderCacheEnabled_82BA7A8F)
    {
        void* pKey = RTWUberShader_CacheKey_82554990(g_UberShaderFile_820C7EF0, aDefines, aVSProfile, pVS);
        pOut[0] = g_pShaderCache_82DE4034 ? (int)sub_825F40D0(g_pShaderCache_82DE4034, pKey) : 0;
    }
    if (pOut[0] == 0)
    {
        void* pCode = RTWUberShader_Compile_82554E50(aDefines, aVSProfile, pVS, aMicrocode, 0x2800, g_UberShaderFile_820C7EF0,
                                   g_UberShaderPath_820A4068, (void**)aErrors);
        if (pCode)
        {
            if (pOut[0] != 0)
            {
                sub_826ACD08();
                pOut[0] = 0;
            }
            pOut[0] = (int)sub_826B3748(pCode);
            if (pOut[0] != 0)
                *(int*)(pOut[0] + 0x10) = 0;
        }
    }

    pOut[1] = 0;
    if (nCount != 0)
        aDefines[nCount - 1].m_pName = aPSName;
    if (g_bShaderCacheEnabled_82BA7A8F)
    {
        void* pKey = RTWUberShader_CacheKey_82554990(g_UberShaderFile_820C7EF0, aDefines, aPSProfile, pPS);
        pOut[1] = g_pShaderCache_82DE4034 ? (int)sub_825F4158(g_pShaderCache_82DE4034, pKey) : 0;
    }
    if (pOut[1] == 0)
    {
        void* pCode = RTWUberShader_Compile_82554E50(aDefines, aPSProfile, pPS, aMicrocode, 0x2800, g_UberShaderFile_820C7EF0,
                                   g_UberShaderPath_820A4068, (void**)aErrors);
        if (pCode)
        {
            if (pOut[1] != 0)
            {
                sub_826ACD08();
                pOut[1] = 0;
            }
            pOut[1] = (int)sub_826B3338(pCode);
            if (pOut[1] != 0)
                *(int*)(pOut[1] + 0x10) = 0;
        }
    }
    return pOut[0] != 0 && pOut[1] != 0;
}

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
        RTWUberShader_CompileShaderPair(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + nVariant * 8);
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
        RTWUberShader_CompileShaderPair(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + 0x28 + nVariant * 8);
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
        RTWUberShader_CompileShaderPair(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + (SLOTOFF) + nVariant * 8);     \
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
        RTWUberShader_CompileShaderPair(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + (SLOTOFF) + nVariant * 8);     \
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
        RTWUberShader_CompileShaderPair(aDefines, pVS, pPS, g_UberShaderSlots_830BCB10 + 0x208 + nVariant * 8);
    }
}

// retail 82557750 (slots 830BCC50)
UBER_ONE_DEFINE_LOOP_EX(RTWUberShader_CompileVariants_82557750, "WINDOW_INTERIOR", 0x140, "vsWindowInterior", "psWindowInterior", "vsWindowInteriorNormalDepth", "psMainNormalDepth")

// retail 825588D0 (slots 830BCDE8)
UBER_TWO_DEFINE_LOOP(RTWUberShader_CompileVariants_825588D0, "FORTSURF", UBER_STR_NORMAL_MAP, 0x2D8, "vsMain", "psMain")
