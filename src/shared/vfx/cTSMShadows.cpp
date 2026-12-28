// z:\rtw\depts\prog\libraries\shared\vfx\cTSMShadows.cpp (part: only the "tsm" debug console command callbacks so far)
// Trapezoidal shadow maps (d:\vfx\shader_tsm.fx). The commands are registered by retail 825BFE80 (not yet
// decompiled; called from 823B2350 in cTestRenderer.cpp) with the cTSMShadows object as pObject.
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <string.h>

// PROVISIONAL class and method names: the effect objects the shadows own, one method per permutation builder.
class cTSMShader
{
public:
    void Compile(const char* szFile, const char* szVertexShader, const char* szPixelShader, void* pVertexShader,
                 void* pPixelShader); // retail 825B0218
    void CreateSkinned(bool bShadowDepth);                                   // retail 825BF430
    void CreateSkinnedFourMaps(bool bShadowDepth);                           // retail 825BF7A0
    void CreateReceive(bool bShadowDepth, bool bEarlyOut, int nFilter);      // retail 825BDDB8
    void CreateReceiveFourMaps(bool bShadowDepth, bool bEarlyOut, int nFilter); // retail 825BE030
    void CreateFarClip(bool bEarlyOut, bool bSingle, int nFilter);           // retail 825BE2E0
    void CreateReversed(bool bEarlyOut, int nFilter);                        // retail 825BE488
    void CreateFalloff(bool bEarlyOut, int nFilter);                         // retail 825BE600
    void CreateTwoMaps(bool bEarlyOut, bool bFalloff, int nFilter);          // retail 825BE778

    unsigned char m_Unknown00[0x3C];
    void* m_pVertexShader;      // +0x3C
    void* m_pPixelShader;       // +0x40
    unsigned char m_Unknown44[0x54 - 0x44];
    const char* m_szDefines;    // +0x54
    unsigned char m_Unknown58[0x128 - 0x58];
    void* m_apSkinnedVS[4];     // +0x128 (retail 825BF430: one vertex shader per bone-count permutation)
    void* m_apSkinnedPS[4];     // +0x138
};

// Partial layout: only the members the console commands touch. Total size not known yet.
class cTSMShadows
{
public:
    void CreateShaders(); // retail 825CB6F0 (PROVISIONAL name). Rebuilds the TSM shaders.

    cTSMShader* m_pStatic;          // 0x00 PROVISIONAL names from here to 0x28
    cTSMShader* m_pSkinned;         // 0x04
    cTSMShader* m_pStaticFourMaps;  // 0x08
    cTSMShader* m_pSkinnedFourMaps; // 0x0C
    cTSMShader* m_pReceive;         // 0x10
    cTSMShader* m_pReceiveFourMaps; // 0x14
    cTSMShader* m_pUnknown18;       // 0x18
    cTSMShader* m_pFarClip;         // 0x1C
    cTSMShader* m_pReversed;        // 0x20
    cTSMShader* m_pFalloff;         // 0x24
    cTSMShader* m_pTwoMaps;         // 0x28
    unsigned char m_Unknown02C[0x5D4 - 0x2C];
    int m_nDebugFace;          // 0x5D4 "tsmdebugface" (-1 = off)
    unsigned char m_Unknown5D8[0x4];
    int m_nMapSize;            // 0x5DC "tsmmapsize"
    int m_nDebugMap;           // 0x5E0 "tsmdebugmap"
    int m_nMulti;              // 0x5E4 "tsmmulti"
    unsigned char m_Unknown5E8[0x4];
    int m_nQuantCam;           // 0x5EC "tsmquantcam"
    unsigned char m_Unknown5F0[0x4];
    int m_nCullMode;           // 0x5F4 "tsmcullmode"
    bool m_bDebugTrapezoid;    // 0x5F8 "tsmdebugtrapezoid"
    bool m_bEnableTrapezoid;   // 0x5F9 "tsmenabletrapezoid"
    unsigned char m_Unknown5FA[0x1];
    bool m_bAlign;             // 0x5FB "tsmalign"
    bool m_bShadowDepth;       // 0x5FC "tsmshadowdepth"
    bool m_bFreeze;            // 0x5FD "tsmfreeze"
    bool m_bShowShadowMap;     // 0x5FE "tsmshowshadowmap"
    bool m_bShowDepth;         // 0x5FF "tsmshowdepth"
    bool m_bHalfTexel;         // 0x600 "tsmhalftexel"
    unsigned char m_Unknown601[0x1];
    bool m_bShowMaps;          // 0x602 "tsmshowmaps"
    unsigned char m_Unknown603[0x1];
    bool m_bFaceScaling;       // 0x604 "tsmfacescaling"
    bool m_bProcessDepth;      // 0x605 "tsmprocessdepth"
    bool m_bUseProcessBias;    // 0x606 "tsmuseprocessbias"
    bool m_bShowNormals;       // 0x607 "tsmshownormals"
    bool m_bUseTiling;         // 0x608 "tsmusetiling"
    bool m_bFourMaps;          // 0x609 "tsmfourmaps"
    bool m_bMultiFarObj;       // 0x60A "tsmmultifarobj"
    bool m_bMultiHalfUpdate;   // 0x60B "tsmmultihalfupdate"
    bool m_bMultiCombined;     // 0x60C "tsmmulticombined"
    bool m_bOldBlend;          // 0x60D "tsmoldblend"
    bool m_bBlur;              // 0x60E "tsmblur"
    bool m_bEarlyOut;          // 0x60F "tsmearlyout"
    unsigned char m_Unknown610[0x1];
    bool m_bNightMode;         // 0x611 "tsmnightmode"
    unsigned char m_Unknown612[0x2];
    int m_anFilter[3];         // 0x614 "tsmfilter" sets [0]; "tsmmap" sets [map] (array length is a guess)
    unsigned char m_Unknown620[0x244];
    float m_fFarClip;          // 0x864 "tsmfarclip"
    unsigned char m_Unknown868[0x4];
    float m_fFocusDist;        // 0x86C "tsmfocusdist"
    float m_fTransition;       // 0x870 "tsmtransition" indexes from here by map number
    float m_fDepthBias;        // 0x874 "tsmdepthbias"
    float m_afMultiDepthBias[2]; // 0x878 "tsmmultidepthbias" (array length is a guess)
    float m_fSlopeScale;       // 0x880 "tsmslopescale"
    float m_fFalloff;          // 0x884 "tsmfalloff"
    float m_fLightDist;        // 0x888 "tsmlightdist"
    float m_fLightFar;         // 0x88C "tsmlightfar"
    float m_fDepthRangeMin;    // 0x890 "tsmdepthrange"
    float m_fDepthRangeMax;    // 0x894 "tsmdepthrange"
    float m_fProcessBias;      // 0x898 "tsmprocessbias"
    float m_afMapDistance[4];  // 0x89C "tsmmap" (array length is a guess)
    float m_afMapRadius[2];    // 0x8AC "tsmmap" (array length is a guess)
    float m_fForceNearClip;    // 0x8B4 "tsmforcenearclip"
};

// retail 825CB5B8: console command "tsmdebugtrapezoid".
void ConsoleCmd_tsmdebugtrapezoid(void* pObject, wchar_t* /*pArgs*/)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bDebugTrapezoid = !pTSM->m_bDebugTrapezoid;
}

// retail 825CB5D0: console command "tsmfarclip".
void ConsoleCmd_tsmfarclip(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fFarClip = (float)_wtof(pArgs);
}

// retail 825CB608: console command "tsmfocusdist".
void ConsoleCmd_tsmfocusdist(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fFocusDist = (float)_wtof(pArgs);
}

// retail 825CB640: console command "tsmenabletrapezoid".
void ConsoleCmd_tsmenabletrapezoid(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bEnableTrapezoid = _wtoi(pArgs) != 0;
}

// retail 825CB680: console command "tsmdepthbias".
void ConsoleCmd_tsmdepthbias(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fDepthBias = (float)_wtof(pArgs);
}

// retail 825CB6B8: console command "tsmslopescale".
void ConsoleCmd_tsmslopescale(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fSlopeScale = (float)_wtof(pArgs);
}

// retail 825BDDB8
void cTSMShader::CreateReceive(bool bShadowDepth, bool bEarlyOut, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "FILTER_SIZE=%d", nFilter < 0 ? -nFilter : nFilter);
    if (bShadowDepth)
        strcat(aDefines, ";USE_SHADOWMAP_DEPTH");
    if (nFilter < 0)
        strcat(aDefines, ";BILINEAR_FILTER");
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BE030
void cTSMShader::CreateReceiveFourMaps(bool bShadowDepth, bool bEarlyOut, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "FILTER_SIZE=%d", nFilter < 0 ? -nFilter : nFilter);
    if (bShadowDepth)
        strcat(aDefines, ";USE_SHADOWMAP_DEPTH");
    strcat(aDefines, ";USE_FOUR_MAPS");
    if (nFilter < 0)
        strcat(aDefines, ";BILINEAR_FILTER");
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BE2E0
void cTSMShader::CreateFarClip(bool bEarlyOut, bool bSingle, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "USE_SHADOWMAP_DEPTH;FILTER_SIZE=%d", nFilter);
    if (!bSingle)
        strcat(aDefines, ";FAR_CLIP_ONLY");
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BE488
void cTSMShader::CreateReversed(bool bEarlyOut, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "USE_SHADOWMAP_DEPTH;FILTER_SIZE=%d", nFilter);
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BE600
void cTSMShader::CreateFalloff(bool bEarlyOut, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "USE_SHADOWMAP_DEPTH;FILTER_SIZE=%d;FALLOFF_ONLY", nFilter);
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BE778
void cTSMShader::CreateTwoMaps(bool bEarlyOut, bool bFalloff, int nFilter)
{
    char aDefines[0xA0];
    sprintf(aDefines, "USE_SHADOWMAP_DEPTH;FILTER_SIZE=%d;TWO_MAPS", nFilter);
    if (bFalloff)
        strcat(aDefines, ";FALLOFF_ONLY");
    else
        strcat(aDefines, ";NO_FALLOFF");
    if (bEarlyOut)
        strcat(aDefines, ";EARLY_OUT_ON_FULLY_SHADOWED");
    strcat(aDefines, ";REVERSED_Z");
    m_szDefines = _strdup(aDefines);
    Compile("d:\\vfx\\shader_tsm_receive.fx", "vsTSMReceive", "psTSMReceive", &m_pVertexShader, &m_pPixelShader);
}

// retail 825BF430
void cTSMShader::CreateSkinned(bool bShadowDepth)
{
    int nBones = 0;
    void** ppVS = m_apSkinnedVS;
    do
    {
        nBones++;
        char aDefines[0xC0];
        sprintf(aDefines, "NUM_BONES=%d", nBones);
        if (bShadowDepth)
            strcat(aDefines, ";USE_SHADOWMAP_DEPTH");
        m_szDefines = aDefines;
        Compile("d:\\vfx\\shader_tsm.fx", "vsSkinnedTSM", bShadowDepth ? 0 : "psTSM", ppVS, ppVS + 4);
        ppVS++;
        m_szDefines = 0;
    } while (nBones < 4);
}

// retail 825BF7A0
void cTSMShader::CreateSkinnedFourMaps(bool bShadowDepth)
{
    int nBones = 0;
    void** ppVS = m_apSkinnedVS;
    do
    {
        nBones++;
        char aDefines[0xC0];
        sprintf(aDefines, "NUM_BONES=%d", nBones);
        if (bShadowDepth)
            strcat(aDefines, ";USE_SHADOWMAP_DEPTH");
        strcat(aDefines, ";USE_FOUR_MAPS");
        m_szDefines = aDefines;
        Compile("d:\\vfx\\shader_tsm.fx", "vsSkinnedTSM", bShadowDepth ? 0 : "psTSM", ppVS, ppVS + 4);
        ppVS++;
        m_szDefines = 0;
    } while (nBones < 4);
}

// retail 825CB6F0
void cTSMShadows::CreateShaders()
{
    m_pStatic->m_szDefines = m_bShadowDepth ? "USE_SHADOWMAP_DEPTH" : 0;
    m_pStatic->Compile("d:\\vfx\\shader_tsm.fx", "vsStaticTSM", m_bShadowDepth ? 0 : "psTSM",
                       &m_pStatic->m_pVertexShader, &m_pStatic->m_pPixelShader);
    m_pSkinned->CreateSkinned(m_bShadowDepth);
    m_pStaticFourMaps->m_szDefines = m_bShadowDepth ? "USE_SHADOWMAP_DEPTH;USE_FOUR_MAPS" : "USE_FOUR_MAPS";
    m_pStaticFourMaps->Compile("d:\\vfx\\shader_tsm.fx", "vsStaticTSM", m_bShadowDepth ? 0 : "psTSM",
                               &m_pStaticFourMaps->m_pVertexShader, &m_pStaticFourMaps->m_pPixelShader);
    m_pSkinnedFourMaps->CreateSkinnedFourMaps(m_bShadowDepth);
    m_pReceive->CreateReceive(m_bShadowDepth && !m_bProcessDepth, m_bEarlyOut, m_anFilter[0]);
    m_pReceiveFourMaps->CreateReceiveFourMaps(m_bShadowDepth && !m_bProcessDepth, m_bEarlyOut, m_anFilter[0]);
    m_pFarClip->CreateFarClip(m_bEarlyOut, m_nMulti == 1, m_anFilter[0]);
    m_pReversed->CreateReversed(m_bEarlyOut, m_anFilter[1]);
    m_pFalloff->CreateFalloff(m_bEarlyOut, m_anFilter[2]);
    m_pTwoMaps->CreateTwoMaps(m_bEarlyOut, static_cast<unsigned int>(m_nMulti) < 3, m_anFilter[0]);
}

// retail 825CB890: console command "tsmfilter".
void ConsoleCmd_tsmfilter(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_anFilter[0] = _wtoi(pArgs);
    pTSM->CreateShaders();
}

// retail 825CB8D0: console command "tsmshadowdepth".
void ConsoleCmd_tsmshadowdepth(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bShadowDepth = _wtoi(pArgs) != 0;
    pTSM->CreateShaders();
}

// retail 825CB920: console command "tsmprocessdepth".
void ConsoleCmd_tsmprocessdepth(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bProcessDepth = _wtoi(pArgs) != 0;
    pTSM->CreateShaders();
}

// retail 825CB970: console command "tsmalign".
void ConsoleCmd_tsmalign(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bAlign = _wtoi(pArgs) != 0;
}

// retail 825CB9B0: console command "tsmfalloff".
void ConsoleCmd_tsmfalloff(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fFalloff = (float)_wtof(pArgs);
}

// retail 825CB9E8: console command "tsmlightdist".
void ConsoleCmd_tsmlightdist(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fLightDist = (float)_wtof(pArgs);
}

// retail 825CBA20: console command "tsmlightfar".
void ConsoleCmd_tsmlightfar(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fLightFar = (float)_wtof(pArgs);
}

// retail 825CBA58: console command "tsmfreeze".
void ConsoleCmd_tsmfreeze(void* pObject, wchar_t* /*pArgs*/)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bFreeze = !pTSM->m_bFreeze;
}

// retail 825CBA70: console command "tsmshowshadowmap".
void ConsoleCmd_tsmshowshadowmap(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bShowShadowMap = _wtoi(pArgs) != 0;
}

// retail 825CBAB0: console command "tsmshowdepth".
void ConsoleCmd_tsmshowdepth(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bShowDepth = _wtoi(pArgs) != 0;
}

// retail 825CBAF0: console command "tsmdepthrange" (format L"%f %f" at 820D6494; tail-calls swscanf).
void ConsoleCmd_tsmdepthrange(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    swscanf(pArgs, L"%f %f", &pTSM->m_fDepthRangeMin, &pTSM->m_fDepthRangeMax);
}

// retail 825CBB10: console command "tsmhalftexel".
void ConsoleCmd_tsmhalftexel(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bHalfTexel = _wtoi(pArgs) != 0;
}

// retail 825CBB50: console command "tsmfourmaps".
void ConsoleCmd_tsmfourmaps(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bFourMaps = _wtoi(pArgs) != 0;
    // FUNCTIONAL: retail branches (li 0 / bne / li -1); our build emits a branchless select. An explicit if/else
    // was worse (116 vs 92 bytes).
    pTSM->m_nDebugFace = pTSM->m_bFourMaps ? 0 : -1;
}

// retail 825CBBB0: console command "tsmdebugface".
void ConsoleCmd_tsmdebugface(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_nDebugFace = _wtoi(pArgs);
}

// retail 825CBBE8: console command "tsmshowmaps".
void ConsoleCmd_tsmshowmaps(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bShowMaps = _wtoi(pArgs) != 0;
}

// retail 825CBC28: console command "tsmusetiling".
void ConsoleCmd_tsmusetiling(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bUseTiling = _wtoi(pArgs) != 0;
}

// retail 825CBC68: console command "tsmfacescaling".
void ConsoleCmd_tsmfacescaling(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bFaceScaling = _wtoi(pArgs) != 0;
}

// retail 825CBCA8: console command "tsmcullmode". Values outside 0..4 leave the mode unchanged.
void ConsoleCmd_tsmcullmode(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    switch (_wtoi(pArgs))
    {
    case 0: pTSM->m_nCullMode = 0; break;
    case 1: pTSM->m_nCullMode = 2; break;
    case 2: pTSM->m_nCullMode = 6; break;
    case 3: pTSM->m_nCullMode = -1; break;
    case 4: pTSM->m_nCullMode = -2; break;
    }
}

// retail 825CBD38: console command "tsmmapsize".
void ConsoleCmd_tsmmapsize(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_nMapSize = _wtoi(pArgs);
}

// retail 825CBD70: console command "tsmuseprocessbias".
void ConsoleCmd_tsmuseprocessbias(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bUseProcessBias = _wtoi(pArgs) != 0;
}

// retail 825CBDB0: console command "tsmprocessbias".
void ConsoleCmd_tsmprocessbias(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fProcessBias = (float)_wtof(pArgs);
}

// retail 825CBDE8: console command "tsmshownormals".
void ConsoleCmd_tsmshownormals(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bShowNormals = _wtoi(pArgs) != 0;
}

// retail 825CBE28: console command "tsmmulti".
void ConsoleCmd_tsmmulti(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_nMulti = _wtoi(pArgs);
    pTSM->CreateShaders();
}

// retail 825CBE68: console command "tsmtransition" (format L"%d %f" at 820D64A0). The map index is not range checked.
void ConsoleCmd_tsmtransition(void* pObject, wchar_t* pArgs)
{
    int nMap;
    float fTransition;
    swscanf(pArgs, L"%d %f", &nMap, &fTransition);
    (&((cTSMShadows*)pObject)->m_fTransition)[nMap] = fTransition;
}

// retail 825CBEC0: console command "tsmmultidepthbias" (format L"%d %f"). The map index is not range checked.
void ConsoleCmd_tsmmultidepthbias(void* pObject, wchar_t* pArgs)
{
    int nMap;
    float fBias;
    swscanf(pArgs, L"%d %f", &nMap, &fBias);
    ((cTSMShadows*)pObject)->m_afMultiDepthBias[nMap] = fBias;
}

// retail 825CBF18: console command "tsmdebugmap".
void ConsoleCmd_tsmdebugmap(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_nDebugMap = _wtoi(pArgs);
}

// retail 825CBF50: console command "tsmmap" (format L"%d %f %d %f" at 820D64AC: map, distance, filter, radius).
void ConsoleCmd_tsmmap(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    int nMap;
    float fDistance;
    int nFilter;
    float fRadius;
    swscanf(pArgs, L"%d %f %d %f", &nMap, &fDistance, &nFilter, &fRadius);
    pTSM->m_afMapDistance[nMap] = fDistance;
    pTSM->m_anFilter[nMap] = nFilter;
    pTSM->m_afMapRadius[nMap] = fRadius;
}

// retail 825CBFD8: console command "tsmmultifarobj".
void ConsoleCmd_tsmmultifarobj(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bMultiFarObj = _wtoi(pArgs) != 0;
}

// retail 825CC018: console command "tsmmultihalfupdate".
void ConsoleCmd_tsmmultihalfupdate(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bMultiHalfUpdate = _wtoi(pArgs) != 0;
}

// retail 825CC058: console command "tsmforcenearclip".
void ConsoleCmd_tsmforcenearclip(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_fForceNearClip = (float)_wtof(pArgs);
}

// retail 825CC090: console command "tsmmulticombined".
void ConsoleCmd_tsmmulticombined(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bMultiCombined = _wtoi(pArgs) != 0;
}

// retail 825CC0D0: console command "tsmoldblend".
void ConsoleCmd_tsmoldblend(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bOldBlend = _wtoi(pArgs) != 0;
}

// retail 825CC110: console command "tsmblur".
void ConsoleCmd_tsmblur(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bBlur = _wtoi(pArgs) != 0;
}

// retail 825CC150: console command "tsmquantcam".
void ConsoleCmd_tsmquantcam(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_nQuantCam = _wtoi(pArgs);
}

// retail 825CC188: console command "tsmearlyout".
void ConsoleCmd_tsmearlyout(void* pObject, wchar_t* pArgs)
{
    cTSMShadows* pTSM = (cTSMShadows*)pObject;
    pTSM->m_bEarlyOut = _wtoi(pArgs) != 0;
    pTSM->CreateShaders();
}

// retail 825CC1D8: console command "tsmnightmode".
void ConsoleCmd_tsmnightmode(void* pObject, wchar_t* pArgs)
{
    ((cTSMShadows*)pObject)->m_bNightMode = _wtoi(pArgs) != 0;
}

extern char g_Unknown_82D82F48[]; // retail 82D82F48 (PROVISIONAL name; table pointer at +0x14)

// retail 825BFA18 (vtable 820D9668 slot 1, PROVISIONAL name): caches two table-selected entries of this object's own slot array at +0x3C/+0x40.
void cTSMShader_Slot1_825BFA18(char* pThis)
{
    int* pTable = *(int**)(g_Unknown_82D82F48 + 0x14);
    *(int*)(pThis + 0x3C) = ((int*)pThis)[*pTable + 0x49];
    *(int*)(pThis + 0x40) = ((int*)pThis)[*pTable + 0x4D];
}

#include "fundamental/Memory.h"

// retail 825B0180: PROVISIONAL name; frees the 16 vertex/pixel shader blob pairs, stopping at the first empty pair.
void cTSMShadows_FreeShaderPairs_825B0180(void** pPairs)
{
    for (unsigned i = 0; i < 0x10; i++, pPairs += 2)
    {
        if (pPairs[0] == 0 && pPairs[1] == 0)
            return;
        if (pPairs[0] != 0)
        {
            Fun_Runtime::cMemoryBlock block(pPairs[0], (Fun_Runtime::eMemCtorType)2);
            block.Deallocate();
        }
        if (pPairs[1] != 0)
        {
            Fun_Runtime::cMemoryBlock block(pPairs[1], (Fun_Runtime::eMemCtorType)2);
            block.Deallocate();
        }
    }
}
