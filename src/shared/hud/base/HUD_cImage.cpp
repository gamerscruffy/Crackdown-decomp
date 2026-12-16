// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cImage.h
// Lazy accessors for the HUD image shader singletons (function-local static style guards). PROVISIONAL class names from
// the "game:\HUD\*.fx" shader each instance loads.
#include "fundamental/Memory.h"
#include "hud/base/HUD_cImage.h"

extern void sub_823D15D8(void* pThis);
extern void sub_825AFEE8(void* pThis, int nId, void* pPixel, void* pVertex, void* pExtra, const char* pPixelName, const char* pVertexName, const char* pFxName, void* pUnused);

static const char kImageHeader[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cImage.h";

namespace
{
struct sShaderObj
{
    void* m_pVTable;
    char m_Pad[0x8 - 4];
    char m_Pixel[0x3c - 8];
    char m_Vertex[4];
    char m_Extra[4];
};

template <int kSlot>
static __forceinline void* InitImageShader(void* pMem, void* pVTable, const char* pFx)
{
    sShaderObj* p = (sShaderObj*)pMem;
    sub_823D15D8(p);
    p->m_pVTable = pVTable;
    if (kSlot == 0) g_pSingleton_82DE2808 = p;
    else if (kSlot == 1) g_pSingleton_82DE280C = p;
    else if (kSlot == 2) g_pSingleton_82DE2810 = p;
    else if (kSlot == 3) g_pSingleton_82DE2814 = p;
    else g_pSingleton_82DE2818 = p;
    sub_825AFEE8(p, (int)p / 4, p->m_Pad, p->m_Vertex, p->m_Extra, "PixelShader", "VertexShader", pFx, (void*)0);
    return p;
}
}

// retail 82404860
void* HUD_cImage_GetInstance()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, kImageHeader, 0x154) char[0xd8]) ? InitImageShader<0>(pMem, (void*)0x820A7C74, "game:\\HUD\\Image.fx") : 0;
    return s_pInstance;
}

// retail 82404960
void* HUD_cColourImage_GetInstance()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, kImageHeader, 0x154) char[0x78]) ? InitImageShader<1>(pMem, (void*)0x820A7CA4, "game:\\HUD\\ColourImage.fx") : 0;
    return s_pInstance;
}

// retail 82404A60
void* HUD_cMaskImage_GetInstance()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, kImageHeader, 0x154) char[0xd8]) ? InitImageShader<2>(pMem, (void*)0x820A7D34, "game:\\HUD\\Mask.fx") : 0;
    return s_pInstance;
}

// retail 82404B60
void* HUD_cDynamicImage_GetInstance()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, kImageHeader, 0x154) char[0x110]) ? InitImageShader<3>(pMem, (void*)0x820A7E84, "game:\\HUD\\DynamicImage.fx") : 0;
    return s_pInstance;
}

// retail 82404C60
void* HUD_cDynamicImageArc_GetInstance()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, kImageHeader, 0x154) char[0xa8]) ? InitImageShader<4>(pMem, (void*)0x820A7EB4, "game:\\HUD\\DynamicImageArc.fx") : 0;
    return s_pInstance;
}
