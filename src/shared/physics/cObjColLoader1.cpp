// cObjColLoader1.cpp - owner evidenced by the retail path string
// z:\rtw\depts\prog\libraries\shared\physics\cObjColLoader1.cpp
#include <stddef.h>
#include <string.h>
#include "core/cBlockAllocator.h"

void* operator new(size_t nSize);
void* operator new(size_t nSize, int eMemType, const char* pFile, int nLine);

extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength);
extern int sub_8254A6F8(void* pStream, void* pBuffer, int nLength); // retail 8254A6F8 (stream read + endian swap, PROVISIONAL)
extern void sub_82297678(void* pObj); // retail 82297678
extern void sub_821F3B68(void* pList, void* pItem); // retail 821F3B68
extern float g_fOne_820722DC; // retail 820722DC
extern float g_af82C626B0[];

extern float g_f820ED650;
extern float g_f82BA1CCC;
extern float g_f8206F394;   // 0.1f
extern float g_f82070DD0;   // 0.3f
extern float g_f82070470;   // 0.05f
extern float g_af82C626F0[];
extern void sub_8294EB50(void* pVec, int nElem);
extern void sub_8294E7F0(void* pPool, void* p, int nBytes, int nAlign);
extern __declspec(thread) void* t_pPhysicsPool; // TLS slot 1 (offset 4)
extern char* sub_8295B450(void* pMem, __int64 nBufCount, __int64 nStride, void* pVec, float fVal);

// PROVISIONAL: reads N 16-byte entries and M 16-byte vectors, builds the shape object (0x50 B). retail 824E52E8
char* sub_824E52E8(void* pThis, void* pStream, void* pOutArg)
{
    struct tVec { char* pData; int nCount; int nCap; } vec;
    int nBuf;
    int nVec;
    float aTmp[4];
    typedef char* (*tAllocRaw3)(void*, int, int);
    typedef char* (*tAllocSlot4)(void*, int, int);

    char** ppOut = (char**)pOutArg;
    *ppOut = 0;
    sub_8254A6F8(pStream, &nBuf, 4);
    char* pBuf = (*(tAllocRaw3**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, nBuf << 4, 0x11);
    sub_8254A6F8(pStream, pBuf, nBuf << 4);
    sub_8254A6F8(pStream, &nVec, 4);
    vec.pData = 0;
    vec.nCount = 0;
    vec.nCap = 0x80000000;
    float f31 = g_f820ED650;
    aTmp[0] = f31; aTmp[1] = f31; aTmp[2] = f31; aTmp[3] = f31;
    for (unsigned int i = 0; i < (unsigned int)nVec; i++)
    {
        sub_8254A6F8(pStream, aTmp, 0x10);
        if (vec.nCount == (vec.nCap & 0x3FFFFFFF))
            sub_8294EB50(&vec, 0x10);
        memcpy(vec.pData + (vec.nCount << 4), aTmp, 0x10);
        vec.nCount++;
    }
    char* pObj = (*(tAllocSlot4**)g_pBlockAllocator_82D1AEE8)[0x10 / 4](g_pBlockAllocator_82D1AEE8, 0x50, 0x24);
    *(short*)(pObj + 4) = 0x50;
    struct { char* p; int n; } buf = { pBuf, nBuf };
    pObj = sub_8295B450(pObj, *(__int64*)&buf, (__int64)0x10 << 32, &vec, g_f82BA1CCC);
    float aMin[8];
    aMin[0] = f31; aMin[1] = f31; aMin[2] = f31; aMin[3] = f31;
    aMin[4] = f31; aMin[5] = f31; aMin[6] = f31; aMin[7] = f31;
    *ppOut = pObj;
    typedef void (*tVirt3)(void*, float*, int, float*, float);
    (*(tVirt3**)pObj)[0xC / 4](pObj, g_af82C626F0, 0, aMin, g_af82C626B0[4]);
    float d0 = aMin[4] - aMin[0];
    float d1 = aMin[5] - aMin[1];
    float d2 = aMin[6] - aMin[2];
    float fRes;
    if (d0 < g_f82070DD0 || d1 < g_f82070DD0 || d2 < g_f82070DD0)
        fRes = g_f8206F394;
    else
        fRes = g_f82070470;
    *(float*)(pObj + 0xC) = fRes;
    typedef void (*tFree)(void*, void*);
    (*(tFree**)g_pBlockAllocator_82D1AEE8)[4 / 4](g_pBlockAllocator_82D1AEE8, pBuf);
    if ((vec.nCap & 0x80000000) == 0)
        sub_8294E7F0(t_pPhysicsPool, vec.pData, vec.nCap << 4, 0x14);
    return pObj;
}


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
