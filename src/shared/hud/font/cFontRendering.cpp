#include <xtl.h>
#include "fundamental/Memory.h"

// PROVISIONAL name: per-glyph-run scale record (x/y scale, user value, valid flag)
struct sFontScaleRecord { float m_fScaleX; float m_fScaleY; int m_nValue; bool m_bValid; sFontScaleRecord() : m_bValid(false) {} };

// retail 8240AAD0 (r3-r5/r7 unused)
int cFontRendering_CreateScaleRecord(float fSize, int, int, int nValue, int, sFontScaleRecord** ppOut)
{
    float fScale = fSize * 0.0625f;
    sFontScaleRecord* pRec = new((eMemType)0, "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\Hud\\Font\\cFontRendering.cpp", 0x81) sFontScaleRecord;
    // ORIGINAL BUG: pRec is written without a null check when the allocation fails
    pRec->m_fScaleX = fScale;
    pRec->m_fScaleY = fScale;
    pRec->m_nValue = nValue;
    pRec->m_bValid = true;
    *ppOut = pRec;
    return 0;
}

extern char* g_pFontRenderer_82D94CBC;   // PROVISIONAL name (retail 82D94CBC)
extern float g_fFontOrigin_820722DC;
extern void sub_824094A0(char* pRenderer, const wchar_t* pText, float* pWidth, float* pHeight, int nFlags);

// retail 8240ACD0 (PROVISIONAL name): measures a single character at the given scale; fills pOut with
// {origin x, origin y, width, height, width}. Returns E_INVALIDARG (0x80070057) on a null argument.
int cFontRendering_MeasureChar_8240ACD0(int, const float* pScale, wchar_t ch, float* pOut)
{
    if (pScale == 0 || pOut == 0)
        return 0x80070057;
    wchar_t aText[2];
    float fWidth, fHeight;
    aText[0] = ch;
    aText[1] = 0;
    *(float*)(g_pFontRenderer_82D94CBC + 0x18) = pScale[0];
    *(float*)(g_pFontRenderer_82D94CBC + 0x1C) = pScale[1];
    sub_824094A0(g_pFontRenderer_82D94CBC, aText, &fWidth, &fHeight, 0);
    pOut[2] = fWidth;
    pOut[4] = fWidth;
    pOut[0] = g_fFontOrigin_820722DC;
    pOut[1] = g_fFontOrigin_820722DC;
    pOut[3] = fHeight;
    return 0;
}

extern void* g_pFontVertexDecl_82DE2910;     // PROVISIONAL names (retail 82DE2910 / 82DE2914 / 82DE2918)
extern void* g_pFontVertexShader_82DE2914;
extern void* g_pFontPixelShader_82DE2918;
extern void D3DResource_AddRef(void* pResource);
extern int sub_825F4518(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);   // compile vertex shader
extern int sub_825F4708(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);   // compile pixel shader

// retail 82409348 (PROVISIONAL name): creates (or add-refs) the font vertex declaration (float2 pos, float2 uv) and the
// FontVertexShader / FontPixelShader from d:\HUD\Font.fx. Returns E_FAIL (0x80004005) on any failure.
int cFontRendering_CreateShaders_82409348(void* pDevice)
{
    if (g_pFontVertexDecl_82DE2910 == 0)
    {
        D3DVERTEXELEMENT9 elems[3];
        elems[0].Stream = 0; elems[0].Offset = 0; elems[0].Type = D3DDECLTYPE_FLOAT2; elems[0].Method = 0; elems[0].Usage = D3DDECLUSAGE_POSITION; elems[0].UsageIndex = 0;
        elems[1].Stream = 0; elems[1].Offset = 8; elems[1].Type = D3DDECLTYPE_FLOAT2; elems[1].Method = 0; elems[1].Usage = D3DDECLUSAGE_TEXCOORD; elems[1].UsageIndex = 0;
        elems[2].Stream = 0xFF; elems[2].Offset = 0; elems[2].Type = D3DDECLTYPE_UNUSED; elems[2].Method = 0; elems[2].Usage = 0; elems[2].UsageIndex = 0;
        g_pFontVertexDecl_82DE2910 = D3DDevice_CreateVertexDeclaration(elems);
        if (g_pFontVertexDecl_82DE2910 == 0)
            return 0x80004005;
    }
    else
        D3DResource_AddRef(g_pFontVertexDecl_82DE2910);
    if (g_pFontVertexShader_82DE2914 == 0)
    {
        if (sub_825F4518(pDevice, "d:\\HUD\\Font.fx", 0, "FontVertexShader", 0, (int*)&g_pFontVertexShader_82DE2914) < 0)
            return 0x80004005;
    }
    else
        D3DResource_AddRef(g_pFontVertexShader_82DE2914);
    if (g_pFontPixelShader_82DE2918 == 0)
    {
        if (sub_825F4708(pDevice, "d:\\HUD\\Font.fx", 0, "FontPixelShader", 0, (int*)&g_pFontPixelShader_82DE2918) < 0)
            return 0x80004005;
    }
    else
        D3DResource_AddRef(g_pFontPixelShader_82DE2918);
    return 0;
}
