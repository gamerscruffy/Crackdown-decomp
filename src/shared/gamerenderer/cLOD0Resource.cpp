// z:\rtw\depts\prog\libraries\shared\gamerenderer\cLOD0Resource.cpp
// Retail 823A2518..823A2EAC. Burn: GameRenderer::cLOD0Resource : RWS::CResourceHandler (4 bytes), the handler for
// "INFO" resources (a clump's cClumpInfo + cNodeInfo table). Vtable 820A40D0: Open/Close = base 82299000,
// IsHandled 823A2E70, Load 823A2720, UnLoad 823A2DD8, deleting dtor = the shared 82598668.
// Not written: the static initialiser 82B22780 for the global instance (Burn: gcLOD0Resource) needs the base
// constructor's handler-list insert from cresourcehandler.cpp; 823A2D20 is the compiler-generated
// cNodeInfo::operator= (out of line in retail, implicit here). Burn's ReadName has no retail copy.
#include "gamerenderer/cClump.h"
#include "rws/resourcehandler.h"
#include "rwlegacy/src/plcore/bastream.h"
#include "fundamental/Memory.h"
#include <string.h>

namespace GameRenderer
{

// INFO chunk ids (PROVISIONAL names). 0x1FF02 data is a cClumpInfo laid out in place; 0x1FF01 is the older
// layout, converted into a separately allocated cClumpInfo.
static const unsigned int kLOD0InfoChunkOld = 0x1FF01;
static const unsigned int kLOD0InfoChunk = 0x1FF02;

// Node record of the 0x1FF01 layout (PROVISIONAL name): cNodeInfo's layout up to +0x6C, then a 16-bit type.
struct cNodeInfoOld
{
    Fun_Runtime::Mtx m_OrigTransform; // +0x00
    __vector4 m_vBoundsMin;           // +0x40
    __vector4 m_vBoundsMax;           // +0x50
    char* name;                       // +0x60 stream offset into the string table until Load fixes it up
    unsigned int nHashName;           // +0x64
    unsigned char m_nNodeIndex;       // +0x68
    unsigned char m_nParent;          // +0x69
    unsigned char m_nFirstChild;      // +0x6A
    unsigned char m_nNextSibling;     // +0x6B
    unsigned short m_nType;           // +0x6C written by CalculateNodeType
    unsigned char m_nHandleIndex;     // +0x6E
    unsigned char m_nCollisionModelIndex; // +0x6F
};

// Header of the 0x1FF01 layout (PROVISIONAL name), 0x30 bytes, followed by the node records and the names.
struct cClumpInfoOld
{
    __vector4 m_vBoundsMin;     // +0x00
    __vector4 m_vBoundsMax;     // +0x10
    unsigned int m_nNumNodes;   // +0x20
    cNodeInfoOld* m_pNodes;     // +0x24
    unsigned int m_nType;       // +0x28
    unsigned int m_nUnknown2C;  // +0x2C never read
};

class cLOD0Resource : public RWS::CResourceHandler
{
public:
    virtual void* Load(const char* psName, const char* psType, const char* psResourcePath, RwStream* pStream,
                       unsigned int uiStreamSize, unsigned int& uiResourceSize);
    virtual bool UnLoad(const char* pStrType, void* pResource, unsigned int nSize);
    virtual bool IsHandled(const char* psType);
};

// retail 82DE26C8 (PROVISIONAL name: bytes of cClumpInfo/cNodeInfo the old-layout conversion allocated; only
// ever added to). It sits right after g_pFrameManager (82DE26C4), so it may be cFrameManager.cpp's instead.
static unsigned int s_nConvertedInfoBytes;

// retail 823A2518 (Burn name). Node type from the node's name.
void CalculateNodeType(cNodeInfoOld* pNode)
{
    unsigned short nType;
    if (strstr(pNode->name, "DMG_") != 0)
    {
        nType = 1;
    }
    else if (strstr(pNode->name, "HANDLE") != 0)
    {
        if (strstr(pNode->name, "_L") != 0)
            nType = 4;
        else if (strstr(pNode->name, "_M") != 0)
            nType = 3;
        else
            nType = 2;
    }
    else if (strstr(pNode->name, "EXHAUSTFUME") != 0)
        nType = 5;
    else if (strstr(pNode->name, "BREACH") != 0)
        nType = 16;
    else if (strstr(pNode->name, "BULBPOINT") != 0)
        nType = 7;
    else if (strstr(pNode->name, "generic_door") != 0)
        nType = 8;
    else if (strstr(pNode->name, "normal_door") != 0)
        nType = 9;
    else if (strstr(pNode->name, "short_door") != 0)
        nType = 10;
    else if (strstr(pNode->name, "big_door") != 0)
        nType = 11;
    else if (strstr(pNode->name, "huge_door") != 0)
        nType = 12;
    else if (strstr(pNode->name, "female_door") != 0)
        nType = 13;
    else if (strstr(pNode->name, "MUZZLE") != 0)
        nType = 14;
    else if (strstr(pNode->name, "HINGE") != 0)
        nType = 15;
    else
        nType = 0;
    pNode->m_nType = nType;
}

// Burn lists a second CalculateNodeType in this object; this one (for in-place 0x1FF02 nodes, which carry their
// type already) is inlined into retail's Load. Only breach and light nodes are retyped.
inline void CalculateNodeType(cNodeInfo* pNode)
{
    if (strstr(pNode->name, "BREACH") != 0)
        pNode->m_nType = 16;
    else if (strstr(pNode->name, "BULBPOINT") != 0 || strstr(pNode->name, "PROPLIGHT") != 0)
        pNode->m_nType = 7;
}

// retail 823A2720
void* cLOD0Resource::Load(const char* psName, const char* psType, const char* psResourcePath, RwStream* pStream,
                          unsigned int uiStreamSize, unsigned int& uiResourceSize)
{
    RwChunkHeaderInfo chunkInfo;
    RwStreamReadChunkHeaderInfo(pStream, &chunkInfo);

    if (chunkInfo.type == kLOD0InfoChunk)
    {
        cClumpInfo* pInfo = (cClumpInfo*)Fun_Runtime::FunMalloc(chunkInfo.length, 0, eMem_Scene_Graph, false,
                                                                Fun_Runtime::eMemCtorType_None, __FILE__, 77);
        RwStreamRead(pStream, pInfo, chunkInfo.length);
        pInfo->m_nType = kLOD0InfoChunk;
        RwMemNative32(&pInfo->m_nNumNodes, sizeof(pInfo->m_nNumNodes));
        RwMemNative32(&pInfo->m_nNumPartNames, sizeof(pInfo->m_nNumPartNames));
        RwMemNative32(&pInfo->m_nNumMarkerNodes, sizeof(pInfo->m_nNumMarkerNodes));
        RwMemNative32(&pInfo->m_aPartNameIndex, sizeof(pInfo->m_aPartNameIndex));
        RwMemNative32(&pInfo->m_aMarkerNodeSetup, sizeof(pInfo->m_aMarkerNodeSetup));
        RwMemNative32(&pInfo->m_aMarkerNodeData, sizeof(pInfo->m_aMarkerNodeData));

        // The tables are stored as offsets from the start of the data.
        unsigned char* pBase = reinterpret_cast<unsigned char*>(pInfo);
        if (pInfo->m_nNumPartNames == 0)
            pInfo->m_aPartNameIndex = 0;
        else
            pInfo->m_aPartNameIndex = pBase + reinterpret_cast<unsigned int>(pInfo->m_aPartNameIndex);

        if (pInfo->m_nNumMarkerNodes == 0)
        {
            pInfo->m_aMarkerNodeSetup = 0;
            pInfo->m_aMarkerNodeData = 0;
        }
        else
        {
            pInfo->m_aMarkerNodeSetup = reinterpret_cast<tMarkerSetup*>(
                pBase + reinterpret_cast<unsigned int>(pInfo->m_aMarkerNodeSetup));
            pInfo->m_aMarkerNodeData = pBase + reinterpret_cast<unsigned int>(pInfo->m_aMarkerNodeData);
        }

        unsigned int nNumNodes = pInfo->m_nNumNodes;
        if (nNumNodes == 0)
        {
            pInfo->m_pNodes = 0;
        }
        else
        {
            pInfo->m_pNodes = reinterpret_cast<cNodeInfo*>(pInfo + 1);
            // The names follow the node table; each name is an offset into them.
            char* pNames = reinterpret_cast<char*>(pInfo->m_pNodes + nNumNodes);
            for (unsigned int i = 0; i < pInfo->m_nNumNodes; ++i)
            {
                cNodeInfo* pNode = &pInfo->m_pNodes[i];
                RwMemNative32(pNode, 0x68); // everything up to the byte fields
                pNode->name = pNames + reinterpret_cast<unsigned int>(pNode->name);
                CalculateNodeType(pNode);
            }
        }
        RwMemNative32(pInfo, 0x20); // the bounds
        return pInfo;
    }

    if (chunkInfo.type == kLOD0InfoChunkOld)
    {
        cClumpInfoOld* pOld = (cClumpInfoOld*)Fun_Runtime::FunMalloc(chunkInfo.length, 0, eMem_Scene_Graph, false,
                                                                     Fun_Runtime::eMemCtorType_None, __FILE__, 147);
        RwStreamRead(pStream, pOld, chunkInfo.length);
        pOld->m_nType = kLOD0InfoChunkOld;
        RwMemNative32(&pOld->m_nNumNodes, sizeof(pOld->m_nNumNodes));

        cClumpInfo* pInfo = new (eMem_Scene_Graph, __FILE__, 154) cClumpInfo;
        pInfo->m_nNumNodes = pOld->m_nNumNodes;
        s_nConvertedInfoBytes += sizeof(cClumpInfo);
        pInfo->m_nNumPartNames = 0;
        pInfo->m_nNumMarkerNodes = 0;
        pInfo->m_aPartNameIndex = 0;
        pInfo->m_aMarkerNodeSetup = 0;
        pInfo->m_nType = pOld->m_nType;
        pInfo->m_aMarkerNodeData = 0;

        unsigned int nNumNodes = pOld->m_nNumNodes;
        if (nNumNodes == 0)
        {
            pInfo->m_pNodes = 0;
        }
        else
        {
            pInfo->m_pNodes = new (eMem_Scene_Graph, __FILE__, 167) cNodeInfo[nNumNodes];
            pOld->m_pNodes = reinterpret_cast<cNodeInfoOld*>(pOld + 1);
            s_nConvertedInfoBytes += nNumNodes * sizeof(cNodeInfo);
            char* pNames = reinterpret_cast<char*>(pOld->m_pNodes + nNumNodes);
            for (unsigned int i = 0; i < pOld->m_nNumNodes; ++i)
            {
                cNodeInfoOld* pOldNode = &pOld->m_pNodes[i];
                RwMemNative32(pOldNode, 0x68); // everything up to the byte fields
                pOldNode->name = pNames + reinterpret_cast<unsigned int>(pOldNode->name);
                CalculateNodeType(pOldNode);
                // Retail copies the whole record through cNodeInfo::operator= (823A2D20), then narrows the type.
                pInfo->m_pNodes[i] = reinterpret_cast<const cNodeInfo&>(*pOldNode);
                pInfo->m_pNodes[i].m_nType = (unsigned char)pOldNode->m_nType;
            }
        }
        RwMemNative32(pOld, 0x20); // the bounds
        pInfo->m_vBoundsMin = pOld->m_vBoundsMin;
        pInfo->m_vBoundsMax = pOld->m_vBoundsMax;
        // ORIGINAL BUG: pOld stays allocated for the node names, but UnLoad never frees it.
        return pInfo;
    }

    return 0;
}

// retail 823A2DD8
bool cLOD0Resource::UnLoad(const char* pStrType, void* pResource, unsigned int nSize)
{
    cClumpInfo* pInfo = static_cast<cClumpInfo*>(pResource);
    if (pInfo->m_nType == kLOD0InfoChunk)
    {
        Fun_Runtime::FunFree(pInfo, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
    }
    else if (pInfo->m_nType == kLOD0InfoChunkOld)
    {
        if (pInfo->m_pNodes != 0)
        {
            delete[] pInfo->m_pNodes;
            pInfo->m_pNodes = 0;
        }
        delete pInfo;
    }
    return true;
}

// retail 823A2E70 (leaf, no .pdata)
bool cLOD0Resource::IsHandled(const char* psType)
{
    return strcmp(psType, "INFO") == 0;
}

} // namespace GameRenderer
