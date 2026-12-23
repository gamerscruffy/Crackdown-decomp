// cObjColLoader1.cpp - owner evidenced by the retail path string
// z:\rtw\depts\prog\libraries\shared\physics\cObjColLoader1.cpp
#include <stddef.h>

void* operator new(size_t nSize);
void* operator new(size_t nSize, int eMemType, const char* pFile, int nLine);

extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength);
extern int sub_8254A6F8(void* pStream, void* pBuffer, int nLength); // retail 8254A6F8 (stream read + endian swap, PROVISIONAL)
extern void sub_82297678(void* pObj); // retail 82297678
extern void sub_824E52E8(void* pThis, void* pStream, void* pDst); // retail 824E52E8
extern void sub_821F3B68(void* pList, void* pItem); // retail 821F3B68
extern float g_fOne_820722DC; // retail 820722DC

// PROVISIONAL name: reads one collision object record from the stream and registers it in pOut+0x104. retail 824E5550
void cObjColLoader1_ReadObject_824E5550(void* pThis, void* pStream, char* pOut)
{
    char* p = (char*)operator new(0x120, 5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cObjColLoader1.cpp", 0x68);
    if (p)
    {
        sub_82297678(p + 0x50);
        *(short*)(p + 0xA4) = 0;
        *(short*)(p + 0xA6) = 0;
        *(unsigned char*)(p + 0xA8) = 0;
        *(unsigned char*)(p + 0xA9) = 0;
        *(unsigned char*)(p + 0xAA) = 0;
        *(unsigned char*)(p + 0xAB) = 0;
        *(int*)(p + 0xA0) = 0;
    }
    char* pBody = p;
    for (int n = 0; n < 8; n++)
    {
        ((unsigned __int64*)p)[n] = 0;
    }
    RwStreamRead_8254AAF8(pStream, p, 0x40);
    sub_8254A6F8(pStream, p + 0x40, 4);
    char* pSub = p + 0xB0;
    sub_824E52E8(pThis, pStream, pSub);
    sub_8254A6F8(pStream, p + 0x50, 0x50);
    char* pHdr = p + 0xA0;
    sub_8254A6F8(pStream, pHdr, 4);
    unsigned short* pW = (unsigned short*)(pHdr + 4);
    if (RwStreamRead_8254AAF8(pStream, pW, 2))
    {
        *pW = (unsigned short)((*pW << 8) | (*pW >> 8));
    }
    pW = (unsigned short*)(pHdr + 6);
    if (RwStreamRead_8254AAF8(pStream, pW, 2))
    {
        *pW = (unsigned short)((*pW << 8) | (*pW >> 8));
    }
    RwStreamRead_8254AAF8(pStream, pHdr + 8, 4);
    unsigned int* pCount = (unsigned int*)(p + 0xAC);
    sub_8254A6F8(pStream, pCount, 4);
    char** ppItem = (char**)(p + 0xB4);
    for (unsigned int i = 0; i < *pCount; i++)
    {
        float fOne = g_fOne_820722DC;
        float* pItem = (float*)operator new(0x20);
        if (pItem)
        {
            pItem[0] = fOne;
            pItem[1] = fOne;
            pItem[2] = fOne;
            pItem[4] = fOne;
            pItem[5] = fOne;
            pItem[6] = fOne;
        }
        *ppItem = (char*)pItem;
        sub_8254A6F8(pStream, pItem, 0x20);
        ppItem++;
    }
    *(char**)(*(char**)pSub + 8) = pHdr;
    unsigned char bFlag = 0;
    RwStreamRead_8254AAF8(pStream, &bFlag, 1);
    sub_821F3B68(pOut + 0x104, &pBody);
}
