// z:\rtw\depts\prog\libraries\shared\rwlegacy\src\plcore\bastream.cpp (partial, in address order)
#include "rwlegacy/src/plcore/bastream.h"
#include "fundamental/cFile.h"

struct _rwChunkHeader
{
    unsigned int type;
    unsigned int length;
    unsigned int libraryID;
};

// retail 8254A410 (RenderWare's _rwStreamReadChunkHeader)
static unsigned int RwStreamReadChunkHeader(RwStream* pStream, unsigned int* pType, unsigned int* pLength,
                                   unsigned int* pVersion, unsigned int* pBuildNum)
{
    _rwChunkHeader header;
    if (RwStreamRead(pStream, &header, sizeof(header)) != sizeof(header))
        return 0;
    RwMemNative32(&header, sizeof(header));
    unsigned int nVersion;
    unsigned int nBuild;
    if ((header.libraryID & 0xFFFF0000) == 0)
    {
        nVersion = header.libraryID << 8;
        nBuild = 0;
    }
    else
    {
        nBuild = header.libraryID & 0xFFFF;
        nVersion = ((header.libraryID >> 14) & 0x3FF00) + 0x30000 | ((header.libraryID >> 16) & 0x3F);
    }
    if (pType)
        *pType = header.type;
    if (pLength)
        *pLength = header.length;
    if (pBuildNum)
        *pBuildNum = nBuild;
    if (pVersion)
        *pVersion = nVersion;
    return 1;
}

// retail 8254A370 (PROVISIONAL name): isComplex query - true for the chunk types that contain nested chunks.
int sub_8254A370(RwChunkHeaderInfo* pInfo)
{
    switch (pInfo->type)
    {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xB:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x12:
    case 0x14:
    case 0x1A:
        return 1;
    case 1:
    default:
        return 0;
    }
}

// retail 8254A580 (PROVISIONAL name): out-of-line RwMemNative32 - byte-swaps nSize / 4 32-bit words in place
void sub_8254A580(void* pMem, unsigned int nSize)
{
    unsigned int* pWords = (unsigned int*)pMem;
    for (unsigned int n = nSize >> 2; n != 0; --n)
    {
        unsigned int x = *pWords;
        *pWords = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
        ++pWords;
    }
}

// retail 8254A688
RwStream* RwStreamReadInt16(RwStream* pStream, void* pBuffer, unsigned int nSize)
{
    if (RwStreamRead(pStream, pBuffer, nSize) == 0)
        return 0;
    RwMemNative16(pBuffer, nSize);
    return pStream;
}

// retail 8254A778
RwStream* RwStreamReadChunkHeaderInfo(RwStream* pStream, RwChunkHeaderInfo* pInfo)
{
    unsigned int type, length, version, build;
    if (!RwStreamReadChunkHeader(pStream, &type, &length, &version, &build))
        return 0;
    pInfo->type = type;
    pInfo->length = length;
    pInfo->version = version;
    pInfo->buildNum = build;
    pInfo->isComplex = sub_8254A370(pInfo);
    return pStream;
}

#include "fundamental/Memory.h"
#include <string.h>

extern char Glob_820C7790[]; // retail 820C7790: this file's path string
extern void* g_pfnUnknown82D07E34; // retail 82D07E34: realloc callback
extern void* sub_82380E50(unsigned nSize, unsigned nAlign, int nMemType, int bZero, int nCtor, const char* szFile, int nLine);

extern char Glob_820AD1C0[]; // retail 820AD1C0: open mode string
extern void* sub_8254B530(const char* szPath, const char* szMode);
extern char Glob_82D990B0[]; // retail 82D990B0: z_stream used by compressed streams
extern void* g_pUnknown82DE3FA4; // retail 82DE3FA4: loaded file buffer
extern unsigned g_nUnknown82DE3FA8;
extern unsigned g_nUnknown82DE3FAC; // loaded file size
extern char Glob_820C6DE4[]; // retail 820C6DE4: "1.2.3"
extern int sub_826A9A18(char* pZStream, int nWindowBits, const char* pVersion, int nStreamSize); // inflateInit2_

// retail 8254A800 PROVISIONAL name: loads a whole file into memory and starts inflating it. Returns pStream, or 0.
void* RwStreamLoadFile_8254A800(void* pStream, int nUnused, const wchar_t* pPath)
{
    Fun_Runtime::cFile file;
    void* pResult = 0;
    if (file.Open(pPath, 0x80000000, 0, Fun_Runtime::eByteOrder_Native))
    {
        unsigned* p = (unsigned*)pStream;
        DWORD nRead = 0;
        pResult = pStream;
        p[3] = 0;
        unsigned nSize = (unsigned)file.GetSize();
        g_pUnknown82DE3FA4 = sub_82380E50(nSize, 0, 0x47, 0, 0, Glob_820C7790, 0x180);
        nRead = 0;
        ReadFile(file.m_Handle, g_pUnknown82DE3FA4, nSize, &nRead, 0);
        g_nUnknown82DE3FAC = nSize;
        unsigned* pZ = (unsigned*)Glob_82D990B0;
        g_nUnknown82DE3FA8 = 0;
        pZ[8] = 0;
        pZ[9] = 0;
        pZ[0] = (unsigned)g_pUnknown82DE3FA4;
        pZ[10] = 0;
        pZ[1] = nSize;
        sub_826A9A18(Glob_82D990B0, 0xf, Glob_820C6DE4, 0x38);
        file.Close();
    }
    return pResult;
}


// retail 8254A928 PROVISIONAL name: initialises a stream of the given type from its source data.
// Returns the stream, or 0 on failure.
void* RwStreamInit_8254A928(void* pStream, int nUnused, int nType, int nUnused2, void* pData)
{
    unsigned* p = (unsigned*)pStream;
    unsigned* pSrc = (unsigned*)pData;
    if (p == 0)
        return 0;

    p[0] = nType;
    p[1] = 1;
    p[8] = 1;
    switch (nType)
    {
    case 1:
        if (pSrc[2] == (unsigned)-1)
            return 0;
        p[3] = (unsigned)pSrc;
        return pStream;
    case 2:
    {
        void* pFile = sub_8254B530((const char*)pData, Glob_820AD1C0);
        if (pFile == 0)
            return 0;
        p[3] = (unsigned)pFile;
        return pStream;
    }
    case 3:
        p[3] = 0;
        p[4] = pSrc[1];
        p[5] = pSrc[0];
        return pStream;
    case 4:
        memcpy(&p[3], pData, 0x14);
        return pStream;
    case 5:
        return RwStreamLoadFile_8254A800(pStream, 1, (const wchar_t*)pData);
    }
    return 0;
}

extern char Glob_82D990B0[]; // retail 82D990B0: z_stream used by compressed streams
extern int sub_826A9C38(char* pZStream, int nFlush);

// retail 8254AA38 PROVISIONAL name: skips nBytes of a compressed stream by inflating into a scratch buffer.
unsigned RwStreamSkipInflate_8254AA38(unsigned nBytes)
{
    char aScratch[0x4000];
    if (nBytes == 0)
        return nBytes;

    unsigned nLeft = nBytes;
    while (nLeft > 0x4000)
    {
        if (*(unsigned int*)(Glob_82D990B0 + 4) != 0)
        {
            *(int*)(Glob_82D990B0 + 0x10) = 0x4000;
            *(char**)(Glob_82D990B0 + 0xC) = aScratch;
            sub_826A9C38(Glob_82D990B0, 0);
        }
        nLeft -= 0x4000;
    }
    if (nLeft != 0 && *(unsigned int*)(Glob_82D990B0 + 4) != 0)
    {
        *(char**)(Glob_82D990B0 + 0xC) = aScratch;
        *(int*)(Glob_82D990B0 + 0x10) = (int)nLeft;
        sub_826A9C38(Glob_82D990B0, 0);
    }
    return nBytes;
}

// retail 8254AAF8 PROVISIONAL name (RwStreamRead): reads nLength bytes from a file (1,2), memory (3), callback (4)
// or compressed (5) stream. Returns the number of bytes read.
unsigned RwStreamRead_8254AAF8(void* pStream, void* pBuffer, unsigned nLength)
{
    unsigned* p = (unsigned*)pStream;
    switch (p[0])
    {
    case 1:
    case 2:
    {
        void* pFile = (void*)p[3];
        char* pVtbl = *(char**)((char*)pFile + 0x38);
        unsigned nRead = (*(unsigned (**)(void*, void*, unsigned))(pVtbl + 0x30))(pFile, pBuffer, nLength);
        if (nRead != nLength)
            (*(void (**)(void*))(*(char**)((char*)pFile + 0x38) + 0x44))(pFile);
        return nRead;
    }
    case 3:
    {
        unsigned nAvail = p[4] - p[3];
        if (nLength > nAvail)
            nLength = nAvail;
        memcpy(pBuffer, (char*)p[5] + p[3], nLength);
        p[3] += nLength;
        return nLength;
    }
    case 4:
        return (*(unsigned (**)(unsigned, void*, unsigned))&p[4])(p[7], pBuffer, nLength);
    case 5:
        if (pBuffer != 0 && nLength != 0)
        {
            if (*(int*)(Glob_82D990B0 + 4) != 0)
            {
                *(unsigned*)(Glob_82D990B0 + 0x10) = nLength;
                *(void**)(Glob_82D990B0 + 0xC) = pBuffer;
                sub_826A9C38(Glob_82D990B0, 0);
            }
            return nLength;
        }
        return 0;
    }
    return 0;
}

// retail 8254ADC0 PROVISIONAL name (RwStreamSkip): skips nBytes forward. Returns the stream, or 0 on failure.
void* RwStreamSkip_8254ADC0(void* pStream, unsigned nBytes)
{
    unsigned* p = (unsigned*)pStream;
    if (nBytes == 0)
        return pStream;

    switch (p[0])
    {
    case 1:
    case 2:
    {
        char* pFile = (char*)p[3];
        if (*(int*)(pFile + 0x18) != 0)
        {
            *(int*)(pFile + 0x28) = 4;
            *(int*)(pFile + 0x20) = 3;
        }
        (*(void (**)(char*, unsigned, int))(*(char**)(pFile + 0x38) + 0x38))(pFile, nBytes, 2);
        return pStream;
    }
    case 3:
        if (p[3] + nBytes <= p[4])
        {
            p[3] += nBytes;
            return pStream;
        }
        p[3] = p[4];
        break;
    case 4:
        if ((*(int (**)(unsigned))&p[6])(p[7]) != 0)
            return pStream;
        break;
    case 5:
        RwStreamSkipInflate_8254AA38(nBytes);
        return pStream;
    }
    return 0;
}

// retail 8254AC48 PROVISIONAL name (RwStreamWrite): writes nLength bytes to a file (1,2), growable memory (3) or
// callback (4) stream. Returns the stream, or 0 on failure.
void* RwStreamWrite_8254AC48(void* pStream, const void* pBuffer, unsigned nLength)
{
    unsigned* p = (unsigned*)pStream;
    switch (p[0])
    {
    case 1:
    case 2:
    {
        void* pFile = (void*)p[3];
        unsigned nWritten = (*(unsigned (**)(void*, const void*, unsigned))(*(char**)((char*)pFile + 0x38) + 0x34))(pFile, pBuffer, nLength);
        if (nWritten == nLength)
            return pStream;
        break;
    }
    case 3:
    {
        char* pData = (char*)p[5];
        if (pData == 0)
        {
            pData = (char*)sub_82380E50(0x200, 0, 3, 0, 0, Glob_820C7790, 0x324);
            p[5] = (unsigned)pData;
            if (pData == 0)
                break;
            p[4] = 0x200;
        }
        unsigned nCapacity = p[4];
        if (nLength > nCapacity - p[3])
        {
            unsigned nNewCapacity = nCapacity + 0x200;
            if (nLength > 0x1FF)
                nNewCapacity = nCapacity + nLength;
            char* pNew = (*(char* (**)(void*, unsigned))&g_pfnUnknown82D07E34)(pData, nNewCapacity);
            if (pNew == 0)
                break;
            p[5] = (unsigned)pNew;
            p[4] = nNewCapacity;
        }
        memcpy((char*)p[5] + p[3], pBuffer, nLength);
        p[3] += nLength;
        return pStream;
    }
    case 4:
        if ((*(int (**)(unsigned, const void*, unsigned))&p[5])(p[7], pBuffer, nLength) != 0)
            return pStream;
        break;
    }
    return 0;
}

extern char Glob_82D9910C[]; // retail 82D9910C: file-system lock
extern char Glob_82DE3FA4[]; // retail 82DE3FA4: inflate work buffer pointer
extern void sub_82B672C4(char* p);
extern void sub_82B672D4(char* p);
extern void sub_826AB510(char* pZStream);

// retail 8254AF00 PROVISIONAL name (RwStreamClose): closes the stream and frees it. For a memory stream that was
// not opened for read, pOut receives the buffer pointer and length.
void RwStreamClose_8254AF00(void* pStream, unsigned* pOut)
{
    unsigned* p = (unsigned*)pStream;
    switch (p[0])
    {
    case 1:
        break;
    case 2:
    {
        char* pFile = (char*)p[3];
        char* pVtbl = *(char**)(pFile + 0x38);
        sub_82B672C4(Glob_82D9910C);
        *(int*)(pFile + 0x20) = 1;
        (*(void (**)(char*))(pVtbl + 0x2C))(pFile);
        sub_82B672D4(Glob_82D9910C);
        break;
    }
    case 3:
        if (p[1] != 1 && pOut != 0)
        {
            pOut[0] = p[5];
            pOut[1] = p[3];
        }
        break;
    case 4:
        if (p[3] != 0)
            (*(void (**)(unsigned))&p[3])(p[7]);
        break;
    case 5:
        sub_826AB510(Glob_82D990B0);
        if (*(void**)Glob_82DE3FA4 != 0)
        {
            Fun_Runtime::cMemoryBlock block(*(void**)Glob_82DE3FA4, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            *(void**)Glob_82DE3FA4 = 0;
        }
        break;
    default:
        return;
    }
    Fun_Runtime::cMemoryBlock block(pStream, Fun_Runtime::eMemCtorType_None);
    block.Deallocate();
}

// retail 8254B038 PROVISIONAL name (RwStreamOpen): allocates the 0x24-byte stream object and initializes it; frees it
// again when the initialization fails.
void* RwStreamOpen_8254B038(int nAccess, int nUnused, void* pData)
{
    void* pStream = Fun_Runtime::AllocateNormalForced(0x24, 0x10, (eMemType)0x53);
    if (RwStreamInit_8254A928(pStream, 1, nAccess, 1, pData) == 0 && pStream != 0)
    {
        Fun_Runtime::cMemoryBlock block(pStream, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        return 0;
    }
    return pStream;
}
