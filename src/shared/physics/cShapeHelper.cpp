// cShapeHelper.cpp - owner evidenced by the retail path string
// z:\rtw\depts\prog\libraries\shared\physics\cShapeHelper.cpp
#include <stddef.h>
#include "rwlegacy/src/plcore/bastream.h"

void* operator new(size_t nSize, int eMemType, const char* pFile, int nLine);

extern int sub_8254A6F8(void* pStream, void* pBuffer, int nLength); // retail 8254A6F8 (stream read + endian swap, PROVISIONAL)
extern void sub_824E5180(void* pLoader, void* pStream, void* pHdr); // retail 824E5180
extern void cObjColLoader1_ReadObject_824E5550(void* pThis, void* pStream, char* pOut);

static const char kFile[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cShapeHelper.cpp";
extern const float g_fOne_820ED650; // retail 820ED650

// PROVISIONAL name: reads a shape chunk (type 1 = simple, type 2 = object list). retail 824E59D0
// The first four arguments are unused by retail.
char* cShapeHelper_ReadShape_824E59D0(int, int, int, int, RwStream* pStream)
{
    int loader;
    int nCount;
    int hdr[4];
    RwChunkHeaderInfo chunk;

    RwStreamReadChunkHeaderInfo(pStream, &chunk);
    hdr[0] = 0;
    hdr[1] = 0;
    hdr[2] = 0x32;
    hdr[3] = 0;
    sub_8254A6F8(pStream, &hdr[0], 4);
    sub_8254A6F8(pStream, &hdr[1], 4);
    sub_8254A6F8(pStream, &hdr[2], 4);
    sub_8254A6F8(pStream, &hdr[3], 4);
    if ((unsigned int)hdr[1] != 0x12C)
    {
        return 0;
    }
    bool bValid;
    if (hdr[0] == 1)
    {
        bValid = (hdr[1] == 8) || (hdr[1] <= 0x12E);
    }
    else if (hdr[0] > 1 && hdr[0] <= 3)
    {
        bValid = true;
    }
    else
    {
        bValid = false;
    }
    if (!bValid)
    {
        return 0;
    }
    int* pShape = (int*)operator new(0xC, 5, kFile, 0x24F);
    if (pShape)
    {
        pShape[0] = 0;
        pShape[2] = 0;
    }
    pShape[0] = hdr[0];
    if (hdr[0] == 1)
    {
        float* pData = (float*)operator new(0x20, 5, kFile, 0x255);
        if (pData)
        {
            float f = g_fOne_820ED650;
            pData[0] = f;
            pData[1] = f;
            pData[2] = f;
            pData[3] = f;
        }
        pShape[2] = (int)pData;
        sub_824E5180(&loader, pStream, hdr);
        return (char*)pShape;
    }
    if (hdr[0] == 2)
    {
        char* pList = (char*)operator new(0x124, 5, kFile, 0x263);
        if (pList)
        {
            *(int*)(pList + 0x108) = 0;
            *(int*)(pList + 0x10C) = 0;
            *(int*)(pList + 0x110) = 0;
            *(int*)(pList + 0x118) = 0;
            *(int*)(pList + 0x11C) = 0;
            *(int*)(pList + 0x120) = 0;
        }
        pShape[2] = (int)pList;
        nCount = 0;
        sub_8254A6F8(pStream, &nCount, 4);
        if (nCount != 0)
        {
            unsigned int i = 0;
            do
            {
                if ((unsigned int)hdr[1] >= 0x12C)
                {
                    cObjColLoader1_ReadObject_824E5550(&loader, pStream, pList);
                }
                i++;
            } while (i < (unsigned int)nCount);
        }
        return (char*)pShape;
    }
    // ORIGINAL BUG: type 3 chunks pass validation, allocate pShape, then fall through and return 0 (leaks pShape).
    return 0;
}
