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
