// Z:\RTW\Depts\Prog\Libraries\Shared\Crowd/Render/objectRender.cpp
#include "fundamental/Memory.h"
#include <xtl.h>
#include <xgraphics.h>

struct sObjectRenderBuf { void* pData; unsigned int nCount; };

// retail 82332930: PROVISIONAL name; create vertex (stride 0x1C) and 16-bit index buffer headers over already loaded data
void objectRender_FixupBuffers_82332930(char* pThis)
{
    sObjectRenderBuf* pVerts = *(sObjectRenderBuf**)(pThis + 8);
    sObjectRenderBuf* pIdx = *(sObjectRenderBuf**)(pThis + 0xC);
    void* pVData = pVerts->pData;
    unsigned int nVerts = pVerts->nCount;
    void* pIData = pIdx->pData;
    unsigned int nIdx = pIdx->nCount;

    IDirect3DVertexBuffer9* pVB = (IDirect3DVertexBuffer9*)new ((eMemType)0x2F, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Render/objectRender.cpp", 0x472) char[0x20];
    XGSetVertexBufferHeader(nVerts * 0x1C, 0, (D3DPOOL)0, 0, pVB);
    XGOffsetResourceAddress(pVB, pVData);
    *(void**)(*(char**)(pThis + 8)) = pVB;

    IDirect3DIndexBuffer9* pIB = (IDirect3DIndexBuffer9*)new ((eMemType)0x2F, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Crowd/Render/objectRender.cpp", 0x493) char[0x20];
    XGSetIndexBufferHeader(nIdx * 2, 0, D3DFMT_INDEX16, D3DPOOL_MANAGED, 0, pIB);
    XGOffsetResourceAddress(pIB, pIData);
    *(void**)(*(char**)(pThis + 0xC)) = pIB;
}

struct sShaderMacro { const char* pName; const char* pDef; };
extern int sub_825F4518(void* pDevice, const char* pFile, sShaderMacro* pMacros, const char* pEntry, int b, int* pOut);
extern int sub_825F4708(void* pDevice, const char* pFile, sShaderMacro* pMacros, const char* pEntry, int b, int* pOut);

// retail 8233B428 (PROVISIONAL name): compiles the NGD object vertex and pixel shaders from ObjectShader_NGD.fx. The
// caller's null-terminated macro list is copied and COMPILE_VS / COMPILE_PS appended as the last real entry.
int objectRender_CompileNGDShaders_8233B428(int, const sShaderMacro* pMacros, int, int, int* pOutVS, int* pOutPS)
{
    sShaderMacro list[8];
    int n = 0;
    while (pMacros && (pMacros->pDef || pMacros->pName))
    {
        list[n++] = *pMacros;
        ++pMacros;
    }
    void* pDevice = *(void**)(0x83058B00 + 0xB0);
    list[n].pName = "COMPILE_VS";
    list[n].pDef = 0;
    list[n + 1].pName = 0;
    list[n + 1].pDef = 0;
    sub_825F4518(pDevice, "game:\\crowd\\shaders\\ObjectShader_NGD.fx", list, "vsMain", 0, pOutVS);
    list[n].pName = "COMPILE_PS";
    sub_825F4708(pDevice, "game:\\crowd\\shaders\\ObjectShader_NGD.fx", list, "psMain", 0, pOutPS);
    return 1;
}

extern void D3DResource_Release(void* pResource);  // retail 826ACD08
// retail 8233B520 (PROVISIONAL name): creates the vertex declaration of the object shader
extern IDirect3DVertexDeclaration9* g_pUnknown83058CB0; // retail 83058CB0
void objectRender_CreateVertexDecl_8233B520()
{
    D3DVERTEXELEMENT9 aElements[] = {
        { 0, 0x00, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
        { 0, 0x0C, (DWORD)0x2A2187, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0 },
        { 0, 0x10, (DWORD)0x2A2187, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0 },
        { 0, 0x14, (DWORD)0x2A2187, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BINORMAL, 0 },
        { 0, 0x18, D3DDECLTYPE_FLOAT16_2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
        D3DDECL_END()
    };
    g_pUnknown83058CB0 = D3DDevice_CreateVertexDeclaration(aElements);
}
extern char g_ObjectRenderMacros_82BAA1A0[];       // retail 82BAA1A0 (0x50-byte macro lists, one per shader permutation)

// retail 8233B2A0 (PROVISIONAL name): (re)builds the two NGD object shader pairs (vs +0x1E8[2], ps +0x1F0[2] of the object-render
// state at 83058B00) and fills the default light/colour constants (+0x80..+0xAC, +0x1C0, +0x1D0).
void objectRender_InitShaders_8233B2A0()
{
    char* pState = (char*)0x83058B00;
    memset(pState + 0x1E8, 0, 8);
    memset(pState + 0x1F0, 0, 8);
    *(int*)(pState + 0xB0) = *(int*)(0x82D07F98 + 4);
    int** pVS = (int**)(pState + 0x1E8);
    char* pMacros = g_ObjectRenderMacros_82BAA1A0;
    for (int i = 0; i < 2; ++i)
    {
        int** pPS = pVS + 2;
        if (*pVS)
            D3DResource_Release(*pVS);
        if (*pPS)
            D3DResource_Release(*pPS);
        *pVS = 0;
        *pPS = 0;
        if (i >= 2)
        {
            *pVS = 0;
            *pPS = 0;
        }
        else
            objectRender_CompileNGDShaders_8233B428(0x82096824, (const sShaderMacro*)pMacros, 0x8209681C, 0x82096814, (int*)pVS, (int*)pPS);
        ++pVS;
        pMacros += 0x50;
    }
    objectRender_CreateVertexDecl_8233B520();
    *(float*)(pState + 0x80) = *(float*)0x820EDBE0;
    *(float*)(pState + 0x84) = *(float*)0x820EDBE8;
    *(float*)(pState + 0x88) = *(float*)(0x8207047C + 0x1E60);
    float fOne = *(float*)(0x8207047C + 0x1E50);
    *(float*)(pState + 0x8C) = fOne;
    float fHalf = *(float*)0x8207047C;
    *(float*)(pState + 0x90) = fHalf;
    *(float*)(pState + 0x94) = fHalf;
    *(float*)(pState + 0x98) = fHalf;
    *(float*)(pState + 0x9C) = fOne;
    *(float*)(pState + 0xA0) = fOne;
    *(float*)(pState + 0xA4) = fOne;
    *(float*)(pState + 0xA8) = fOne;
    *(float*)(pState + 0xAC) = fOne;
    float f1C0 = *(float*)0x82BA9090;
    *(float*)(pState + 0x1C0) = f1C0;
    *(float*)(pState + 0x1C4) = f1C0;
    *(float*)(pState + 0x1C8) = f1C0;
    *(float*)(pState + 0x1CC) = f1C0;
    float f1D0 = *(float*)0x820EDCE4;
    *(float*)(pState + 0x1D0) = f1D0;
    *(float*)(pState + 0x1D4) = f1D0;
    *(float*)(pState + 0x1D8) = f1D0;
    *(float*)(pState + 0x1DC) = f1D0;
}
