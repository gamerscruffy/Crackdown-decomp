// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cImage.h
// Lazy accessors for the HUD image shader singletons (function-local static style guards). PROVISIONAL class names from
// the "game:\HUD\*.fx" shader each instance loads.
#include <xtl.h>
#include "fundamental/Memory.h"
#include "hud/base/HUD_cImage.h"

extern void* HUDImage_Ctor_823D15D8(void* pThis);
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
    HUDImage_Ctor_823D15D8(p);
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

#include <string.h>
extern void* cAllocator_Allocate_82403990(void* pAllocator, unsigned int nCount);
extern char* g_pTexturePacks_82DE4FA0;

// retail 823D2248 - PROVISIONAL name: image manager ctor (empty std::map plus the "hudtextures.tpk" texture pack lookup).
void* sub_823D2248(void* pThis)
{
    char* p = (char*)pThis;
    char** pHead = (char**)cAllocator_Allocate_82403990(p + 1, 1);
    if (pHead) pHead[0] = 0;
    if (pHead + 1) pHead[1] = 0;
    if (pHead + 2) pHead[2] = 0;
    char* pNode = (char*)pHead;
    pNode[0x49] = 0;
    pNode[0x48] = 1;
    *(char**)(p + 4) = pNode;
    pNode[0x49] = 1;
    (*(char***)(p + 4))[1] = *(char**)(p + 4);
    (*(char***)(p + 4))[0] = *(char**)(p + 4);
    (*(char***)(p + 4))[2] = *(char**)(p + 4);
    *(int*)(p + 8) = 0;
    *(void**)(p + 0xC) = 0;
    void* pTextures = 0;
    for (char* pPack = g_pTexturePacks_82DE4FA0; pPack != 0; pPack = *(char**)(pPack + 4))
    {
        const char* szName = *(const char**)(pPack + 0xC);
        if (szName != 0 && strcmp(szName, "hudtextures.tpk") == 0)
        {
            typedef void* (*tGet)(void*);
            pTextures = (*(tGet**)pPack)[0x28 / 4](pPack);
            break;
        }
    }
    *(void**)(p + 0xC) = pTextures;
    return p;
}

// retail 823D15D8: base ctor shared by the HUD image shader objects (vertex declaration: float3 pos, colour, float2 uv)
void* HUDImage_Ctor_823D15D8(void* pThis)
{
    int* p = (int*)pThis;
    p[0x2C / 4] = 0;
    p[0x30 / 4] = 0;
    p[0x34 / 4] = 0;
    p[0x38 / 4] = 0;
    p[0x3C / 4] = 0;
    p[0x40 / 4] = 0;
    p[0x44 / 4] = 0;
    p[0x48 / 4] = 0;
    p[0x4C / 4] = 0;
    p[0x50 / 4] = 0;
    p[0x54 / 4] = 0;
    p[0] = 0x820A7C44;
    D3DVERTEXELEMENT9 elems[4];
    elems[0].Stream = 0; elems[0].Offset = 0;    elems[0].Type = D3DDECLTYPE_FLOAT3;  elems[0].Method = 0; elems[0].Usage = D3DDECLUSAGE_POSITION; elems[0].UsageIndex = 0;
    elems[1].Stream = 0; elems[1].Offset = 0xC;  elems[1].Type = D3DDECLTYPE_D3DCOLOR; elems[1].Method = 0; elems[1].Usage = D3DDECLUSAGE_COLOR;    elems[1].UsageIndex = 0;
    elems[2].Stream = 0; elems[2].Offset = 0x10; elems[2].Type = D3DDECLTYPE_FLOAT2;  elems[2].Method = 0; elems[2].Usage = D3DDECLUSAGE_TEXCOORD; elems[2].UsageIndex = 0;
    elems[3].Stream = 0xFF; elems[3].Offset = 0; elems[3].Type = D3DDECLTYPE_UNUSED; elems[3].Method = 0; elems[3].Usage = 0; elems[3].UsageIndex = 0;
    p[0x58 / 4] = (int)D3DDevice_CreateVertexDeclaration(elems);
    return pThis;
}

extern char g_Device_82D07F98[];
extern void D3DResource_Release(void* pResource);
extern void D3DDevice_SetVertexShader(void* pDevice, void* pShader);
extern void D3DDevice_SetPixelShader(void* pDevice, void* pShader);

// retail 823D1838 - PROVISIONAL name: releases the three D3D resources held at +0x5C (vertex buffer; also clears the device's
// bound-VB state), +0x60 (vertex shader) and +0x64 (pixel shader); the shaders are unbound from the device first.
__declspec(noinline) void HUDImage_ReleaseResources_823D1838(void* pThis)
{
    char* p = (char*)pThis;
    if (*(void**)(p + 0x5C) != 0)
    {
        char* pDev = *(char**)(g_Device_82D07F98 + 4);
        *(void**)(pDev + 0x2D14) = *(void**)(p + 0x5C);
        *(unsigned long long*)(pDev + 0x10) |= 0x80000ULL << 0;
        D3DResource_Release(*(void**)(p + 0x5C));
        *(void**)(p + 0x5C) = 0;
    }
    if (*(void**)(p + 0x60) != 0)
    {
        D3DDevice_SetVertexShader(*(void**)(g_Device_82D07F98 + 4), *(void**)(p + 0x60));
        D3DResource_Release(*(void**)(p + 0x60));
        *(void**)(p + 0x60) = 0;
    }
    if (*(void**)(p + 0x64) != 0)
    {
        D3DDevice_SetPixelShader(*(void**)(g_Device_82D07F98 + 4), *(void**)(p + 0x64));
        D3DResource_Release(*(void**)(p + 0x64));
        *(void**)(p + 0x64) = 0;
    }
}

// retail 823D2728 - PROVISIONAL name: uploads the object's two pixel shader constant blocks (+0x88: 4 registers from c0, +0x68: 2 registers from c16).
void HUDImage_SetPixelConstants_823D2728(void* pThis)
{
    char* p = (char*)pThis;
    D3DDevice* pDevice = *(D3DDevice**)(g_Device_82D07F98 + 4);
    pDevice->SetPixelShaderConstantF(0, (const float*)(p + 0x88), 4);
    pDevice->SetPixelShaderConstantF(0x10, (const float*)(p + 0x68), 2);
}

// retail 823D3650 - PROVISIONAL name: uploads vertex constants (+0x70 -> c0..c3, +0xB0 -> c4..c7), one pixel constant (+0xF0 -> c0) and a pixel shader bool (+0x100).
void HUDImage_SetConstants_823D3650(void* pThis)
{
    char* p = (char*)pThis;
    D3DDevice* pDevice = *(D3DDevice**)(g_Device_82D07F98 + 4);
    pDevice->SetVertexShaderConstantF(0, (const float*)(p + 0x70), 4);
    pDevice->SetVertexShaderConstantF(4, (const float*)(p + 0xB0), 4);
    pDevice->SetPixelShaderConstantF(0, (const float*)(p + 0xF0), 1);
    pDevice->SetPixelShaderConstantB(0, (const BOOL*)(p + 0x100), 1);
}

extern int sub_823D0FD0(void* pThis, int nA, int nB); // retail 823D0FD0

// retail 823FC500 - PROVISIONAL name: sums the counts of the three sub-batches (+0x2F0, +0x18C, +0x28) while the object is enabled; each later batch starts after the earlier count (24 bytes per entry).
int HUDImage_CountBatches_823FC500(char* pThis, int nA, int nB)
{
    if (pThis[0xC] == 0)
        return 0;
    int nCount = sub_823D0FD0(pThis + 0x2F0, nA, nB);
    int nTotal = sub_823D0FD0(pThis + 0x18C, nA, nB + nCount * 24) + nCount;
    return sub_823D0FD0(pThis + 0x28, nA, nB + nTotal * 24) + nTotal;
}
