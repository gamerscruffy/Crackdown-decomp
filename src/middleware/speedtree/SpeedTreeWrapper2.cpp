// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Xenon\SpeedTreeWrapper.cpp (part 2; separate TU because of <xtl.h>)
#include "fundamental/Memory.h"
#include <xtl.h>
#include <xgraphics.h>

// retail 82718888: PROVISIONAL name; allocate a write-combined physical vertex buffer and its header
int SpeedTreeWrapper_CreateVB_82718888(IDirect3DVertexBuffer9** ppVB, int nCount, int nStride, eMemType memType)
{
    unsigned int nBytes = (nCount * nStride + 0x1F) & ~0x1Fu;
    void* pData = Fun_Runtime::FunMalloc_Contiguous(nBytes, 4, memType, PAGE_READWRITE | PAGE_WRITECOMBINE, (Fun_Runtime::eMemCtorType)0,
        "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Xenon\\SpeedTreeWrapper.cpp", 0xA1);
    IDirect3DVertexBuffer9* pVB = (IDirect3DVertexBuffer9*)new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Xenon\\SpeedTreeWrapper.cpp", 0xA4) char[0x20];
    *ppVB = pVB;
    XGSetVertexBufferHeader(nBytes, 0, D3DPOOL_MANAGED, 0, pVB);
    XGOffsetResourceAddress(*ppVB, pData);
    return 1;
}
