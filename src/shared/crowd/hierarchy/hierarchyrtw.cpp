// z:\rtw\depts\prog\libraries\shared\crowd\hierarchy\hierarchyrtw.cpp (PARTIAL: only HierarchyFixupPANMB so far;
// retail's other hierarchy functions 8233A8F0..82340008 are todo)
#include "crowd/hierarchy/hierarchyrtw.h"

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
