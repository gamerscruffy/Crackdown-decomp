// z:\rtw\depts\prog\libraries\shared\gamerenderer\cClump.cpp
// Retail 8239F4E0..823A0A48 (+ 823B7C88/823B7D08 further on). PARTIAL: only the functions written so far.
#include "gamerenderer/cClump.h"
#include "gamerenderer/cFrameManager.h"
#include "gameobjectmanager/cGameBase.h"
#include "gamerenderer/cMorphBufferManager.h"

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

// retail 8239FE60. LOD 0 also gives up the frames' morph vertex buffers.
void cClump::ShutdownGraphics(unsigned char nLOD)
{
    if (nLOD == 0)
    {
        for (unsigned int i = 0; i < m_nNumFrames; ++i)
        {
            m_Frames[i]->m_pMesh[0] = 0;
            if ((int)m_Frames[i]->m_pMorphVertexBuffer != 0)
            {
                m_Frames[i]->m_pMorphVertexBuffer->RemoveOwner(m_Frames[i]);
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < m_nNumFrames; ++i)
        {
            m_Frames[i]->m_pMesh[nLOD] = 0;
        }
    }
    m_Unknown2F8[nLOD] = 0;
    m_nLODMask &= ~(1 << nLOD);
    m_Unknown2E8[nLOD] = 0;
    m_MorphManager.ClearMorphSections();
}

// retail 8239FFB8, PROVISIONAL name, declared only: walks a mesh's command buffer, counting the draw
// packets that need alpha blending and those that do not.
void CountAlphaPackets(void* pMesh, int* pnAlpha, int* pnOpaque);

// retail 823A00A8 (PROVISIONAL name): caches in each frame's flags which of its meshes have alpha or
// opaque packets (meshes 0, 2 and 3; mesh 1 is not looked at).
void cClump::SetupAlphaFlags()
{
    for (unsigned int i = 0; i < m_nNumFrames; i++)
    {
        cFrameData* pFrame = m_Frames[i];
        if (!pFrame)
            continue;

        int nAlpha = 0;
        int nOpaque = 0;
        if (pFrame->m_pMesh[0])
            CountAlphaPackets(pFrame->m_pMesh[0], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x01) | (nAlpha > 0 ? 0x01 : 0);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x02) | (nOpaque > 0 ? 0x02 : 0);

        nAlpha = 0;
        nOpaque = 0;
        if (pFrame->m_pMesh[2])
            CountAlphaPackets(pFrame->m_pMesh[2], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x20) | (nOpaque > 0 ? 0x20 : 0);

        nAlpha = 0;
        nOpaque = 0;
        if (pFrame->m_pMesh[3])
            CountAlphaPackets(pFrame->m_pMesh[3], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x40) | (nOpaque > 0 ? 0x40 : 0);
    }
}

// retail 823A0218
void cClump::Term()
{
    m_Unknown30C = 0;
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2E8[i] = 0;
    }
    m_pClumpInfo = 0;
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2F8[i] = 0;
    }
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        m_Frames[i]->Term();
    }
    g_pFrameManager->ShutDownClump(this);
    m_pAnimEvents = 0;
    m_nUnknownD4 = 0;
    m_Unknown308 = 0;
    m_nNumFrames = 0;
    m_nLODMask = 0;
    m_eFadeOverrideType = 0;
    m_nFadeAlpha = 0xFF;
    m_bVisible = false;
    m_byte324 = 0;
    m_byte325 = 0;
    m_byte326 = 0xFF;
    m_byte327 = 0;
}

// retail 823A0918
void cClump::CopyGraphicsFrom(cClump& other)
{
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2F8[i] = other.m_Unknown2F8[i];
        m_Unknown2E8[i] = other.m_Unknown2E8[i];
    }
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        cFrameData* pDst = m_Frames[i];
        cFrameData* pSrc = other.m_Frames[i];
        for (int j = 0; j < 4; ++j)
        {
            pDst->m_pMesh[j] = pSrc->m_pMesh[j];
        }
        pDst->m_nFlags = pSrc->m_nFlags;
        pDst->m_pUnknown58 = pSrc->m_pUnknown58;
    }
    m_bVisible = other.m_bVisible;
    m_eFadeOverrideType = other.m_eFadeOverrideType;
    m_nFadeAlpha = other.m_nFadeAlpha;
    m_MorphManager.CopyMorphDamageInfo(other.m_MorphManager);
    m_nLODMask = other.m_nLODMask;
}

// No retail copy: inlined into cLODClump::SetMorphAnimTime (823A3DC0).
void cClump::SetMorphAnimTime(float fTime)
{
    m_MorphManager.SetMorphAnimTime(fTime);
}

// retail 823A0DC0: advances the animation and reports the span of time passed, lowest first.
void cClump::SetAnimTime(float fTime, cGameBase* pGameBase)
{
    char* pAnim = reinterpret_cast<char*>(m_Unknown308);
    if (pAnim)
    {
        float fFrom = *reinterpret_cast<float*>(pAnim + 0x20);
        SignedDelta(pAnim, fTime);
        typedef void (*tApply)(void*);
        (*reinterpret_cast<tApply*>(*reinterpret_cast<char**>(pAnim + 8) + 4))(pAnim);
        Unknown82A02150(&m_nUnknownD4);
        float fTo = *reinterpret_cast<float*>(pAnim + 0x20);
        if (fFrom > fTo)
        {
            float fSwap = fFrom;
            fFrom = fTo;
            fTo = fSwap;
        }
        Unknown823A0E60(fFrom, fTo, pGameBase);
    }
}

// retail 823A0E60: raises every event the span (fFrom, fTo] passes over.
void cClump::Unknown823A0E60(float fFrom, float fTo, cGameBase* pGameBase)
{
    sAnimEventList* pList = m_pAnimEvents;
    if (!pList || !pGameBase || !pList->m_nCount)
    {
        return;
    }
    unsigned char i = 0;
    do
    {
        const sAnimEvent& event = pList->m_aEvents[i];
        float fTime = event.m_fTime;
        bool bFire = fTime > fFrom && fTime <= fTo;
        if (!bFire && fTo < fFrom && fTime < fFrom)
        {
            // The playing time wrapped round: the anim's duration hangs off +0x1C of the interpolator.
            char* pAnim = reinterpret_cast<char*>(m_Unknown308);
            float fDuration = *reinterpret_cast<float*>(*reinterpret_cast<char**>(pAnim + 0x1C) + 0x20);
            bFire = fTime <= fTo - fDuration;
        }
        if (!bFire)
        {
            bFire = fTime < 0.0001f && fFrom < 0.0001f && fTo - fFrom > 0.0f;
        }
        if (bFire)
        {
            pGameBase->Virtual_144(event.m_nType);
        }
    } while (++i < pList->m_nCount);
}
} // namespace GameRenderer
