// z:\rtw\depts\prog\libraries\shared\physics\cColResourceHandler.cpp (part: collision resource header parse only so far)

#include "fundamental/cClass.h"
extern void sub_824E5E98(void* pCursor, void* pData, void* pHeader);   // type 1 payload (4-float box) loader
extern void sub_824E66E8(void* pCursor, void* pHeader, void* pObj);    // type 2 payload entry loader
extern float g_f820ED650;

static inline unsigned int ByteSwap32(unsigned int x)
{
    return (x << 24) | ((x & 0xFF00) << 8) | ((x >> 8) & 0xFF00) | (x >> 24);
}

// retail 824E4760 (PROVISIONAL name): parses a big-endian collision resource blob. pBlob+0x10 is a 4-word header
// (byte-swapped in place; word 0 = type, word 1 = flags/version) and the payload follows at +0x20.
void cColResourceHandler_ParseResource(char* pBlob)
{
    unsigned int* pHdr = (unsigned int*)(pBlob + 0x10);
    char* pPayload = pBlob + 0x20;
    void* pCursor;                        // ORIGINAL BUG: not initialised on the type 1 path before sub_824E5E98 reads it
    *(unsigned int**)(pBlob + 4) = pHdr;
    for (int i = 4; i != 0; --i)
        pHdr[4 - i] = ByteSwap32(pHdr[4 - i]);
    *(unsigned int*)pBlob = pHdr[0];

    if (pHdr[0] == 1)
    {
        float* pBox = new((eMemType)5, __FILE__, 0xC5) float[8];
        if (pBox)
        {
            pBox[0] = g_f820ED650;
            pBox[1] = g_f820ED650;
            pBox[2] = g_f820ED650;
            pBox[3] = g_f820ED650;
        }
        *(float**)(pBlob + 8) = pBox;
        sub_824E5E98(&pCursor, pPayload, pHdr);
    }
    else if (pHdr[0] == 2)
    {
        char* pObj = new((eMemType)5, __FILE__, 0xD3) char[0x124];
        if (pObj)
        {
            *(int*)(pObj + 0x108) = 0;
            *(int*)(pObj + 0x10C) = 0;
            *(int*)(pObj + 0x110) = 0;
            *(int*)(pObj + 0x118) = 0;
            *(int*)(pObj + 0x11C) = 0;
            *(int*)(pObj + 0x120) = 0;
        }
        *(char**)(pBlob + 8) = pObj;
        unsigned int* pCount = (unsigned int*)pPayload;
        if (pHdr[1] >= 0x12E && pHdr[1] < 0x131)
        {
            *(char**)(pObj + 0x100) = pPayload;
            pCount = (unsigned int*)(pPayload + 0x100);
        }
        else
            *(int*)(pObj + 0x100) = 0;
        pCursor = pCount + 1;
        unsigned int nCount = ByteSwap32(*pCount);
        while (nCount != 0)
        {
            sub_824E66E8(&pCursor, pHdr, pObj);
            --nCount;
        }
    }
    else
    {
        *(int*)(pBlob + 8) = 0;
    }
}
