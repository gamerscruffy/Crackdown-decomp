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
