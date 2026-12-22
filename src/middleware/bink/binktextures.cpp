// \Rtw\Depts\Prog\Libraries\Middleware\Bink\binktextures.cpp (raw-offset pass)
#include <xtl.h>
#include <xgraphics.h>
#include "fundamental/Memory.h"

extern void* XUIFE_Video_Alloc_82625C08(unsigned nSize, unsigned nAlign, unsigned char bContiguous);
extern void sub_826AE1C0(void* pTex, int a, int b, int c, int* pOut1, int* pOut2, int* pOut3, int* pOut4); // LockSurface
extern void sub_826ACB80(void* pTex, unsigned nBase, unsigned nMip);

// retail 82283818: PROVISIONAL name; allocates a Bink frame texture header plus its GPU memory
int BinkTextures_Create_82283818(unsigned nWidth, unsigned nHeight, int nUnused, void** ppHeader, void** ppData,
                                 unsigned* pWidthOrPitch, unsigned* pSize)
{
    D3DBaseTexture* pHeader = new(eMem_System, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\Bink\\binktextures.cpp", 0x19A) D3DTexture;
    if (pHeader != 0)
    {
        unsigned nBytes = XGSetTextureHeader(nWidth, nHeight, 1, 4, (D3DFORMAT)0x28000002, 0, 0, -1, 0,
                                             (D3DTexture*)pHeader, 0, 0);
        unsigned nAligned = (nBytes + 0xFFF) & 0xFFFFF000;
        void* pData = XUIFE_Video_Alloc_82625C08(nAligned, 0x1000, 1);
        if (pData != 0)
        {
            XGOffsetResourceAddress(pHeader, pData);
            *pWidthOrPitch = nWidth;
            *ppHeader = pHeader;
            *ppData = pData;
            *pSize = nAligned;
            int a, b, c, d;
            sub_826AE1C0(pHeader, 0, 0, 0, &d, &b, &c, &a);
            *pWidthOrPitch = b;
            sub_826ACB80(pHeader, *(unsigned*)((char*)pHeader + 0x20) & 0xFFFFF000, *(unsigned*)((char*)pHeader + 0x30) & 0xFFFFF000);
            return 1;
        }
        Fun_Runtime::cMemoryBlock block(pHeader, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return 0;
}
