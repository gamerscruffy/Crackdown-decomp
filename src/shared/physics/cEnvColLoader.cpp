// cEnvColLoader.cpp - owner evidenced by the retail path string
// z:\rtw\depts\prog\libraries\shared\physics\cEnvColLoader.cpp (operator new at line 0x6A inside 824E4D10)
#include <stddef.h>
#include <string.h>
#include "core/cBlockAllocator.h"

void* operator new(size_t nSize, int eMemType, const char* pFile, int nLine);

extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength);
extern int sub_8254A6F8(void* pStream, void* pBuffer, int nLength); // retail 8254A6F8 (stream read + endian swap, PROVISIONAL)
extern void* RwStreamReadInt16(void* pStream, void* pBuffer, unsigned int nSize); // retail 82549xxx (16-bit swapping read)
extern char* sub_8247EE90(char* pMem, float fValue, int nArg); // retail 8247EE90 (hkMeshShape-derived ctor, class unnamed)
extern void cPlayer_ClearList(void* pList);                     // retail label for the list-clear helper
extern void sub_824F0B18(void* pList, void* ppItem);            // retail 824F0B18 (list push_back)
extern float g_f82BA1CCC;
extern float g_f82070470;
extern char g_Unknown83098750[]; // retail 83098750

typedef char* (*tAllocRaw)(void* pAlloc, int nSize, int nTag);

// PROVISIONAL name: reads one environment collision mesh (counts, vertex/index buffers, per-chunk records) from the stream. retail 824E4D10
char* cEnvColLoader_ReadMesh_824E4D10(void* pReserved, int* pVersion, void* pStream, int nUnused)
{
    char* pMesh = (char*)operator new(0x34, 5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cEnvColLoader.cpp", 0x6A);
    if (pMesh)
    {
        *(int*)(pMesh + 0x24) = 0;
        *(int*)(pMesh + 0x28) = 0;
        *(int*)(pMesh + 0x2C) = 0;
        *(int*)(pMesh + 0x14) = 0;
        *(int*)(pMesh + 0x18) = 0;
        *(int*)(pMesh + 0x1C) = 0;
        *(int*)(pMesh + 0x8) = 0;
        *(int*)(pMesh + 0xC) = 0;
        *(int*)(pMesh + 0x10) = 0;
        *(int*)(pMesh + 0x30) = 0;
        *(short*)(pMesh + 2) = 0;
        *(short*)(pMesh + 4) = 0;
    }
    int* pNumVerts = (int*)(pMesh + 0x8);
    sub_8254A6F8(pStream, pNumVerts, 4);
    int* pNumB = (int*)(pMesh + 0xC);
    sub_8254A6F8(pStream, pNumB, 4);
    int* pNumChunks = (int*)(pMesh + 0x10);
    sub_8254A6F8(pStream, pNumChunks, 4);
    unsigned int nVerts = *(unsigned int*)pNumVerts;
    if (nVerts < 0xFFFF)
    {
        *(short*)pMesh = 1;
        *(short*)(pMesh + 4) = 0xC;
        *(short*)(pMesh + 2) = 6;
    }
    else
    {
        *(short*)pMesh = 2;
        *(short*)(pMesh + 4) = 0xC;
        *(short*)(pMesh + 2) = 0xC;
    }
    *(char**)(pMesh + 0x14) = (*(tAllocRaw**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, (nVerts + nVerts * 2) << 2, 0x11);
    char* pBuf;
    if (*(unsigned short*)pMesh == 1)
    {
        unsigned int nB = *(unsigned int*)pNumB;
        unsigned int nC = *(unsigned int*)pNumChunks;
        pBuf = (*(tAllocRaw**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, (nB + nB * 2 + nC * 8) << 1, 0x11);
        *(char**)(pMesh + 0x18) = pBuf;
    }
    else
    {
        unsigned int nB = *(unsigned int*)pNumB;
        pBuf = (*(tAllocRaw**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, (nB + nB * 2) << 2, 0x11);
        *(char**)(pMesh + 0x1C) = pBuf;
    }
    sub_8254A6F8(pStream, *(void**)(pMesh + 0x14), *(unsigned short*)(pMesh + 4) * *(int*)pNumVerts);
    typedef char* (*tAlloc)(void*, int, int);
    char* pShapeMem = (*(tAlloc**)g_pBlockAllocator_82D1AEE8)[0x10 / 4](g_pBlockAllocator_82D1AEE8, 0x70, 0x24);
    *(short*)(pShapeMem + 4) = 0x70;
    char* pShape = sub_8247EE90(pShapeMem, g_f82BA1CCC, 0xC);
    *(char**)(pMesh + 0x30) = pShape;
    *(float*)(pShape + 0x30) = g_f82070470;
    cPlayer_ClearList(pMesh + 0x20);
    int nSize = 0;
    for (unsigned int i = 0; i < *(unsigned int*)pNumChunks; i++)
    {
        sub_8254A6F8(pStream, &nSize, 4);
        int nBytes = *(unsigned short*)(pMesh + 2) * nSize;
        if (*(unsigned short*)pMesh == 1)
            RwStreamReadInt16(pStream, pBuf, nBytes);
        else
            sub_8254A6F8(pStream, pBuf, nBytes);
        char aDesc[0x40];
        char* pD = aDesc;
        *(int*)(pD + 0x20) = 0;       // +0x80
        *(int*)(pD + 0x28) = 0;       // +0x88
        *(int*)(pD + 0x2C) = 1;       // +0x8C
        *(int*)(pD + 0x24) = 0;       // +0x84
        *(int*)(pD + 0x1C) = 0;       // +0x7C
        *(char**)(pD + 0x0) = *(char**)(pMesh + 0x14);   // +0x60
        *(int*)(pD + 0x4) = *(unsigned short*)(pMesh + 4);
        *(int*)(pD + 0x14) = *(unsigned short*)(pMesh + 2);
        *(int*)(pD + 0x8) = *(int*)pNumVerts;
        *(char**)(pD + 0xC) = pBuf;
        *(unsigned char*)(pD + 0x10) = (unsigned char)*(unsigned short*)pMesh;
        *(unsigned char*)(pD + 0x11) = 1;
        *(int*)(pD + 0x18) = nSize;
        if (*(unsigned int*)((char*)pVersion + 4) >= 0xCA)
        {
            char* pExtra = (*(tAllocRaw**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, nSize, 0x11);
            RwStreamRead_8254AAF8(pStream, pExtra, nSize);
            sub_824F0B18(pMesh + 0x20, &pExtra);
            *(int*)(pD + 0x20) = 1;
            *(char**)(pD + 0x24) = g_Unknown83098750;
            *(int*)(pD + 0x28) = 4;
            *(int*)(pD + 0x2C) = 0x20;
            *(char**)(pD + 0x1C) = pExtra;
        }
        else
        {
            *(int*)(pD + 0x1C) = 0;
            *(int*)(pD + 0x24) = 0;
        }
        typedef void (*tAddChunk)(void* pShape, void* pDesc);
        (*(tAddChunk**)pShape)[0x30 / 4](pShape, pD);
        // retail advances the cursor by nBytes + (nBytes & 0xF)
        pBuf += (nBytes & 0xF) + nBytes;
    }
    return pMesh;
}

extern char* cEnvColLoader_ReadRecords_824E5060(void* pThis, void* pStream); // retail 824E5060
extern char* cEnvColLoader_ReadBlob_824E4C00(void* pThis, void* pVersion, void* pStream); // retail 824E4C00
extern char* sub_8295B800(char* pMem, char* pShape, char* pArg);       // retail 8295B800

extern void sub_82380BC0(void* pBlock, void* pMem, int nFlag); // cMemoryBlock::cMemoryBlock(void*, int)
extern void sub_82380C78(void* pBlock);                        // cMemoryBlock::Deallocate

// Frees a vector-like {data,count,cap,?} at pVec (data block released through cMemoryBlock), then zeroes count/cap/+0xC.
static void EcFreeVec(char* pVec)
{
    char aBlock[0x10];
    if (*(void**)(pVec + 4) != 0)
    {
        sub_82380BC0(aBlock, *(void**)(pVec + 4), 0);
        sub_82380C78(aBlock);
    }
    *(int*)(pVec + 4) = 0;
    *(int*)(pVec + 8) = 0;
    *(int*)(pVec + 0xC) = 0;
}

static void EcRelease(char* p);
extern void* cEnvColLoader_DtorBlob_824E4AD8(void* pThis, int);
extern void* cEnvColLoader_DtorRecord_824E4B60(void* pThis, int);

// PROVISIONAL name: frees the payload of a collision holder. Type 1 = single mesh (list at +0x14, shared resource at +0x1C);
// type 2/3 = record with an item vector at +0x104 whose items each hold a counted reference at +0xB0. retail 824E4910
void cEnvColLoader_FreeHolder_824E4910(void* pUnused, char* pHolder)
{
    if (pHolder == 0)
        return;
    int nType = *(int*)pHolder;
    if (nType == 1)
    {
        char* pMesh = *(char**)(pHolder + 8);
        cPlayer_ClearList(*(char**)(pMesh + 0x14) + 0x20);
        EcRelease(*(char**)(pMesh + 0x1C));
        *(int*)(pMesh + 0x1C) = 0;
        *(int*)(*(char**)(pMesh + 0x14) + 0x30) = 0;
        if (*(char**)(pMesh + 0x14) != 0)
        {
            cEnvColLoader_DtorBlob_824E4AD8(*(char**)(pMesh + 0x14), 1);
            *(int*)(pMesh + 0x14) = 0;
        }
        char aBlock[0x10];
        sub_82380BC0(aBlock, pMesh, 1);
        sub_82380C78(aBlock);
        *(int*)(pHolder + 8) = 0;
        return;
    }
    if (nType == 2 || nType == 3)
    {
        char* pRec = *(char**)(pHolder + 8);
        if (pRec == 0)
            return;
        char* pVec = pRec + 0x104;
        unsigned int i = 0;
        for (;;)
        {
            char* pData = *(char**)(pVec + 4);
            if (pData == 0)
                break;
            if (i >= (unsigned int)((*(int*)(pVec + 8) - (int)pData) >> 2))
                break;
            char* pItem = *(char**)(*(char**)(pRec + 0x108) + i * 4);
            char* pRef = *(char**)(pItem + 0xB0);
            unsigned int nRefs = *(unsigned short*)(pRef + 6);
            if (nRefs != 0)
            {
                do
                {
                    nRefs = (nRefs + 0xFFFF) & 0xFFFF;
                    EcRelease(*(char**)(pItem + 0xB0));
                } while (nRefs != 0);
            }
            i++;
            *(int*)(pItem + 0xB0) = 0;
        }
        cPlayer_ClearList(pVec);
        cEnvColLoader_DtorRecord_824E4B60(pRec, 1);
        *(int*)(pHolder + 8) = 0;
    }
}

// PROVISIONAL name: dtor of the blob record built by ReadBlob_824E4C00 (vector at +0x20). retail 824E4AD8
void* cEnvColLoader_DtorBlob_824E4AD8(void* pThis, int)
{
    char* p = (char*)pThis;
    EcFreeVec(p + 0x20);
    if (p != 0)
    {
        char aBlock[0x10];
        sub_82380BC0(aBlock, p, 1);
        sub_82380C78(aBlock);
    }
    return pThis;
}

// PROVISIONAL name: dtor of a record holding two vectors (+0x114, +0x104). retail 824E4B60
void* cEnvColLoader_DtorRecord_824E4B60(void* pThis, int)
{
    char* p = (char*)pThis;
    EcFreeVec(p + 0x114);
    EcFreeVec(p + 0x104);
    if (p != 0)
    {
        char aBlock[0x10];
        sub_82380BC0(aBlock, p, 1);
        sub_82380C78(aBlock);
    }
    return pThis;
}

extern float g_f820EDA08;
extern float g_f820722DC;
extern float g_af82C626B0[];
extern void sub_8294EAC8(void* pVec, int nCap, int nFlag); // retail 8294EAC8 (vector reserve)

// PROVISIONAL name: reads a 16-byte header and a size-prefixed blob into a freshly allocated record (blob vector at +0x20). retail 824E4C00
char* cEnvColLoader_ReadBlob_824E4C00(void* pThis, void* pVersion, void* pStream)
{
    float aHdr[4];
    aHdr[0] = g_f820EDA08;
    aHdr[1] = g_f820EDA08;
    aHdr[2] = g_f820EDA08;
    aHdr[3] = g_f820722DC;
    int nSize = 0;
    sub_8254A6F8(pStream, aHdr, 0x10);
    sub_8254A6F8(pStream, &nSize, 4);
    int nTotal = nSize + 0x30;
    typedef char* (*tAllocRaw3)(void*, int, int);
    char* pRec = (*(tAllocRaw3**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, nTotal, 0x11);
    char* pVec = pRec + 0x20;
    *(float*)(pRec + 0x10) = g_af82C626B0[4];
    *(float*)(pRec + 0x14) = g_af82C626B0[4];
    *(float*)(pRec + 0x18) = g_af82C626B0[4];
    *(float*)(pRec + 0x1C) = g_af82C626B0[4];
    int nCap = *(int*)(pVec + 8) & 0x3FFFFFFF;
    if (nCap < nTotal)
    {
        int nNew = nCap << 1;
        if (nTotal < nNew)
            nNew = nNew;
        else
            nNew = nTotal;
        sub_8294EAC8(pVec, nNew, 1);
    }
    *(int*)(pVec + 4) = nTotal;
    RwStreamRead_8254AAF8(pStream, *(void**)pVec, nSize);
    return pRec;
}

// PROVISIONAL name: reads a count and that many 12-byte records (int, two byte-swapped u16, byte, 3 pad bytes). retail 824E5060
char* cEnvColLoader_ReadRecords_824E5060(void* pThis, void* pStream)
{
    int nCount = 0;
    sub_8254A6F8(pStream, &nCount, 4);
    typedef char* (*tAllocRaw2)(void*, int, int);
    char* pRecs = (*(tAllocRaw2**)g_pBlockAllocator_82D1AEE8)[0](g_pBlockAllocator_82D1AEE8, (nCount + nCount * 2) << 2, 0x11);
    if (nCount != 0)
    {
        char* pRec = pRecs;
        for (unsigned int i = 0; i < (unsigned int)nCount; i++)
        {
            sub_8254A6F8(pStream, pRec, 4);
            unsigned short* pA = (unsigned short*)(pRec + 4);
            if (RwStreamRead_8254AAF8(pStream, pA, 2))
                *pA = (unsigned short)((*pA << 8) | (*pA >> 8));
            unsigned short* pB = (unsigned short*)(pRec + 6);
            if (RwStreamRead_8254AAF8(pStream, pB, 2))
                *pB = (unsigned short)((*pB << 8) | (*pB >> 8));
            RwStreamRead_8254AAF8(pStream, pRec + 8, 1);
            char aPad[4];
            RwStreamRead_8254AAF8(pStream, aPad, 3);
            pRec += 0xC;
        }
    }
    return pRecs;
}

// Drops one reference on a refcounted object (u16 flag at +4, u16 count at +6, vtable slot 0 deletes).
static void EcRelease(char* p)
{
    if (*(unsigned short*)(p + 4) != 0)
    {
        short n = (short)(*(short*)(p + 6) - 1);
        *(short*)(p + 6) = n;
        if (n == 0)
        {
            typedef void (*tDel)(void*, int);
            (*(tDel*)(*(char**)p))(p, 1);
        }
    }
}

// PROVISIONAL name: reads one environment collision resource (header, mesh, two sub-records) into pOut. retail 824E5180
void cEnvColLoader_ReadResource_824E5180(void* pThis, void* pStream, int* pVersion, char* pOut)
{
    if (pVersion[1] != 8)
        sub_8254A6F8(pStream, pOut, 0x10);
    else
        memset(pOut, 0, 0x10);
    *(char**)(pOut + 0x14) = cEnvColLoader_ReadMesh_824E4D10(pThis, pVersion, pStream, 0);
    *(char**)(pOut + 0x18) = cEnvColLoader_ReadRecords_824E5060(pThis, pStream);
    *(char**)(pOut + 0x10) = cEnvColLoader_ReadBlob_824E4C00(pThis, pVersion, pStream);
    char aFlag[8];
    RwStreamRead_8254AAF8(pStream, aFlag, 1);
    typedef char* (*tAlloc)(void*, int, int);
    char* pMem = (*(tAlloc**)g_pBlockAllocator_82D1AEE8)[0x10 / 4](g_pBlockAllocator_82D1AEE8, 0x14, 0x24);
    *(short*)(pMem + 4) = 0x14;
    *(char**)(pOut + 0x1C) = sub_8295B800(pMem, *(char**)(*(char**)(pOut + 0x14) + 0x30), *(char**)(pOut + 0x10));
    EcRelease(*(char**)(pOut + 0x10));
    EcRelease(*(char**)(*(char**)(pOut + 0x14) + 0x30));
}

// PROVISIONAL name: number of items (low byte) in a type 2/3 holder's record vector at record+0x108/+0x10C, else 0. retail 824E5770
unsigned char cEnvColLoader_GetItemCount_824E5770(char* pHolder)
{
    int nType = *(int*)pHolder;
    if (nType != 2 && nType != 3)
        return 0;
    char* pRec = *(char**)(pHolder + 8);
    if (pRec == 0)
        return 0;
    int nBegin = *(int*)(pRec + 0x108);
    if (nBegin == 0)
        return 0;
    return (unsigned char)((*(int*)(pRec + 0x10C) - nBegin) >> 2);
}
