// z:\rtw\depts\prog\libraries\shared\rwlegacy\src\plcore\bastream.cpp (partial, in address order)
#include "rwlegacy/src/plcore/bastream.h"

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

extern int sub_8254A370(RwChunkHeaderInfo* pInfo); // retail 8254A370, declared only (isComplex query)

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
