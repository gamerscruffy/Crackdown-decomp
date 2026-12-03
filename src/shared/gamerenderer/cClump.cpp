// z:\rtw\depts\prog\libraries\shared\gamerenderer\cClump.cpp
// Retail 8239F4E0..823A0A48 (+ 823B7C88/823B7D08 further on). PARTIAL: only the functions written so far.
#include "gamerenderer/cClump.h"
#include "gamerenderer/cFrameManager.h"

namespace GameRenderer
{
// Burn declares these per translation unit (cClump.cpp has its own copies: retail 83076354 / 82C4309C).
static Fun_Runtime::RetVal Ret_OK;
static Fun_Runtime::RetVal Ret_FAIL(-1);

// retail 8239F630 (Burn 829889F0). Counts the node and everything below it (children and their siblings, recursively).
unsigned char CountNodesInHierarchy(cClumpInfo* pInfo, unsigned char nRootNode)
{
    unsigned char nCount = 1;
    for (unsigned char nChild = pInfo->m_pNodes[nRootNode].m_nFirstChild; nChild != 0xFF; nChild = pInfo->m_pNodes[nChild].m_nNextSibling)
    {
        nCount += CountNodesInHierarchy(pInfo, nChild);
    }
    return nCount;
}

// retail 8239F6A8
Fun_Runtime::RetVal cClump::Init(cClumpInfo* pInfo, unsigned char nRootNode)
{
    m_pClumpInfo = pInfo;
    m_Unknown2F8[0] = 0;
    m_Unknown2F8[1] = 0;
    m_Unknown2F8[2] = 0;
    m_Unknown2F8[3] = 0;
    m_nLODMask = 0;
    m_eFadeOverrideType = 0;
    m_nFadeAlpha = 0xFF;
    m_bVisible = true;
    if (pInfo->m_nNumNodes > 130)
    {
        pInfo->m_nNumNodes = 130; // ORIGINAL BUG (quirk): clamps the shared clump info itself, not just this clump's frame count
    }
    m_nRootNode = nRootNode;
    unsigned char nNumFrames = (unsigned char)m_pClumpInfo->m_nNumNodes;
    if (nRootNode != 0)
    {
        nNumFrames = CountNodesInHierarchy(m_pClumpInfo, nRootNode);
    }
    if (!g_pFrameManager->SetupClump(this, nNumFrames))
    {
        return Ret_FAIL;
    }
    unsigned char nNode = nRootNode;
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        cFrameData* pFrame = m_Frames[i];
        pFrame->m_nNodeIndex = nNode;
        pFrame->m_pClump = this;
        pFrame->m_Transform = m_pClumpInfo->m_pNodes[nNode].m_OrigTransform;
        ++nNode;
        pFrame->m_nFlags = 0;
        pFrame->m_pUnknown58 = 0;
        pFrame->m_nFlags = (pFrame->m_nFlags & ~cFrameData::eFlag_Bit3) | ((m_pClumpInfo->m_pNodes[i + nRootNode].m_nType == 0) ? cFrameData::eFlag_Bit3 : 0);
    }
    m_byte324 = 0;
    m_byte325 = 0;
    m_byte326 = 0xFF;
    m_byte327 = 0;
    return Ret_OK;
}
} // namespace GameRenderer
