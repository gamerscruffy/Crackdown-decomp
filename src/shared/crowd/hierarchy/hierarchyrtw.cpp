// z:\rtw\depts\prog\libraries\shared\crowd\hierarchy\hierarchyrtw.cpp (PARTIAL: only HierarchyFixupPANMB so far;
// retail's other hierarchy functions 8233A8F0..82340008 are todo)
#include "crowd/hierarchy/hierarchyrtw.h"
#include "fundamental/Memory.h"
#include <xtl.h>
#include <string.h>

// Burn name. Retail has no separate copy: it is inlined into cCrowdAnimResourceHandler::Load (82346368).
void HierarchyFixupPANMB(void* pResource)
{
    sHierarchyBaseAnim* pAnim = (sHierarchyBaseAnim*)pResource;
    pAnim->m_pData += (unsigned int)pResource;
    pAnim->m_ppAnims = (unsigned char**)((unsigned char*)pAnim->m_ppAnims + (unsigned int)pResource);
    for (unsigned int i = 0; i < pAnim->m_nNumAnims; ++i)
    {
        pAnim->m_ppAnims[i] += (unsigned int)pResource;
    }
}

namespace
{
// Relocates the buffer tables, then counts the vertices each bone weights (the counts are never read).
template <class Vertex>
__forceinline void FixupSkin(sHierarchySkin* pSkin)
{
    unsigned int nBase = (unsigned int)pSkin;
    pSkin->m_pVertices = (sHierarchyBufferRef*)(nBase + (unsigned int)pSkin->m_pVertices);
    pSkin->m_pIndices = (sHierarchyBufferRef*)(nBase + (unsigned int)pSkin->m_pIndices);
    for (unsigned int i = 0; i < pSkin->m_nNumVertexBuffers; ++i)
        pSkin->m_pVertices[i].m_pResource = (unsigned char*)pSkin->m_pVertices[i].m_pResource + nBase;
    for (unsigned int i = 0; i < pSkin->m_nNumIndexBuffers; ++i)
        pSkin->m_pIndices[i].m_pResource = (unsigned char*)pSkin->m_pIndices[i].m_pResource + nBase;

    unsigned int nHighestBone = 0;
    int aWeighted[100] = { 0 };
    for (unsigned int i = 0; i < pSkin->m_nNumVertexBuffers; ++i)
    {
        const Vertex* pVertex = (const Vertex*)pSkin->m_pVertices[i].m_pResource;
        for (int n = 0; n < (int)pSkin->m_pVertices[i].m_nCount; ++n, ++pVertex)
        {
            unsigned int aBones[4];
            for (int k = 0; k < 4; ++k)
            {
                aBones[k] = pVertex->m_aBones[k] / 3;
                if (nHighestBone < aBones[k])
                    nHighestBone = aBones[k];
            }
            if (pVertex->m_aWeights[2])
                ++aWeighted[aBones[2]];
            if (pVertex->m_aWeights[3])
                ++aWeighted[aBones[3]];
        }
    }
}
}

extern unsigned int sub_8233A8F0(void* pResource); // retail 8233A8F0
extern void* XMMatrixInverse(void* pRet, void* pDet, unsigned __int64 a0, unsigned __int64 a1, unsigned __int64 a2,
                             unsigned __int64 a3, unsigned __int64 a4, unsigned __int64 a5, unsigned __int64 a6,
                             unsigned __int64 a7);
extern const float g_aConsts_820722CC[]; // retail 820722CC

// retail 8233FBE8: relocates the skeleton's tables, resets the w column of each bone matrix, then stores the inverse of
// every bone matrix into a freshly allocated block (pResource+8, stride 0x40; the block header is 0x18 bytes).
void HierarchyFixupPSKL(void* pResource)
{
    unsigned int* pSkel = (unsigned int*)pResource;
    unsigned int nBase = (unsigned int)pResource;
    pSkel[3] = nBase + pSkel[3];
    pSkel[1] = nBase + pSkel[1];
    unsigned int nCount = pSkel[0];
    if (nCount != 0)
    {
        float* pBone = (float*)(pSkel[1] + 0xC);
        for (unsigned int i = 0; i < nCount; ++i, pBone += 0x10)
        {
            pBone[0] = g_aConsts_820722CC[4];
            pBone[4] = g_aConsts_820722CC[4];
            pBone[8] = g_aConsts_820722CC[4];
            pBone[12] = g_aConsts_820722CC[0];
            nCount = pSkel[0];
        }
    }
    pSkel[4] = sub_8233A8F0(pResource);

    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(pSkel[0] << 6, 0x10, (eMemType)0x2F, 0x53));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    pSkel[2] = (unsigned int)block.MemoryUser() + 0x18;
    for (unsigned int i = 0; i < pSkel[0]; ++i)
    {
        unsigned __int64* q = (unsigned __int64*)(pSkel[1] + i * 0x40);
        __vector4 vDet;
        __vector4 vInv[4];
        __vector4* pInv = (__vector4*)XMMatrixInverse(vInv, &vDet, q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7]);
        __vector4* pDst = (__vector4*)(pSkel[2] + i * 0x40);
        pDst[0] = pInv[0];
        pDst[1] = pInv[1];
        pDst[2] = pInv[2];
        pDst[3] = pInv[3];
    }
}

// retail 8233FE40
void HierarchyFixupPSKN_Common(void* pResource)
{
    FixupSkin<sHierarchySkinVertex>((sHierarchySkin*)pResource);
}

// retail 82340008
void HierarchyFixupPSKN_Reduced(void* pResource)
{
    FixupSkin<sHierarchySkinVertexReduced>((sHierarchySkin*)pResource);
}

extern __vector4 g_vUnknown8305DE90; // retail 8305DE90 (added to every root position)

// retail 8233FD90: relocates a PANM resource (+0x08 positions, +0x0C track table and its +0x06 entries), then adds
// the global offset to the positions belonging to track 1's keys, up to the key at the last time (+0x04).
void* HierarchyFixupPANM(void* pResource)
{
    char* p = (char*)pResource;
    *(char**)(p + 8) = p + *(int*)(p + 8);
    *(char**)(p + 0xC) = p + *(int*)(p + 0xC);
    for (int i = 0; i < *(unsigned short*)(p + 6); ++i)
        (*(char***)(p + 0xC))[i] += (int)p;
    __vector4* pPosition = *(__vector4**)(p + 8);
    const char* pKey = (*(char***)(p + 0xC))[1] + 8;
    bool bMore;
    do
    {
        bMore = *(const unsigned short*)pKey != *(const unsigned short*)(p + 4);
        pKey += 10;
        *pPosition = __vaddfp(*pPosition, g_vUnknown8305DE90);
        ++pPosition;
    } while (bMore);
    return pResource;
}
