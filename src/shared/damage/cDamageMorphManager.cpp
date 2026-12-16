// z:\rtw\depts\prog\libraries\shared\damage\cDamageMorphManager.cpp
// Retail 8224BA58..8224C1F0 (PARTIAL: see cDamageMorphManager.h for what is not written).
#include "damage/cDamageMorphManager.h"
#include "gamerenderer/cClump.h"
#include "gamerenderer/cMorphBufferManager.h"
#include "fundamental/cNumbers.h"

namespace Damage
{
Fun_Runtime::cPoolBase<cMorphSectionList::QLNode>* cDamageMorphManager::ms_pMorphSectionPool; // retail 82DE23F8

// inlined into retail 8239F4E0
cDamageMorphManager::cDamageMorphManager()
{
    m_MorphSections.SetPool(ms_pMorphSectionPool);
    ClearMorphSections();
}

// retail 8224BA58
void cDamageMorphManager::CopyMorphDamageInfo(cDamageMorphManager& other)
{
    for (int i = 0; i < 30; ++i)
    {
        m_apSectionSource[i] = other.m_apSectionSource[i];
    }
    if (m_MorphSections.GetCount() != other.m_MorphSections.GetCount())
    {
        m_MorphSections.Clear();
        for (unsigned int i = 0; i < other.m_MorphSections.GetCount(); ++i)
        {
            if (m_MorphSections.AddTail() == 0)
            {
                // pool exhausted: reset both managers
                ClearMorphSections();
                other.ClearMorphSections();
                return;
            }
        }
    }
    Fun_Runtime::cQNode<cMorphSection>* pDst = m_MorphSections.GetHead();
    Fun_Runtime::cQNode<cMorphSection>* pSrc = other.m_MorphSections.GetHead();
    for (unsigned int i = 0; i < other.m_MorphSections.GetCount(); ++i)
    {
        pDst->TheData = pSrc->TheData;
        pDst = pDst->GetTail();
        pSrc = pSrc->GetTail();
    }
    m_fMorphAnimTime = other.m_fMorphAnimTime;
}

// retail 8224BBB8
void cDamageMorphManager::ClearMorphSections()
{
    for (int i = 0; i < 30; ++i)
    {
        m_apSectionSource[i] = 0;
    }
    m_MorphSections.Clear();
    m_fMorphAnimTime = Fun_Runtime::g_Numbers.m_f0;
}

// retail 8224BE78
bool cDamageMorphManager::SetupMorphVertexBuffers(GameRenderer::cClump* pClump, GameRenderer::cClump* pOtherClump, float fPriority)
{
    bool bAny = false;
    for (cMorphSectionList::QLNode* pNode = m_MorphSections.GetHead(); pNode != 0; pNode = pNode->m_pTail)
    {
        const cMorphSection& section = pNode->Data();
        if (section.m_fDamage > 0.0f)
        {
            unsigned char nIndex = section.m_nFrameIndex;
            if (nIndex != 0xFF)
            {
                nIndex -= pClump->m_nRootNode;
            }
            GameRenderer::cFrameData* pFrame = pClump->RetPtrFrame(nIndex);
            GameRenderer::cFrameData* pOther = pOtherClump->RetPtrFrame(nIndex);
            if (nIndex != 0xFF && pFrame != 0 && pFrame->ShareMorphVertexBuffer(pOther, pOtherClump, m_bDirty, fPriority))
            {
                bAny = true;
            }
        }
    }
    return bAny;
}

// retail 8224BF70. Sections are grouped per frame in list order, one group per source slot.
void cDamageMorphManager::UpdateMorphVertexBuffers(GameRenderer::cClump* pClump)
{
    if (m_MorphSections.GetCount() == 0)
    {
        return;
    }
    cMorphSectionList::QLNode* pNode = m_MorphSections.GetHead();
    if (!m_bDirty)
    {
        for (; pNode != 0; pNode = pNode->m_pTail)
        {
            // ORIGINAL BUG: a section whose frame is out of range reads through a null frame.
            GameRenderer::cMorphVertexBuffer* pBuffer =
                pClump->RetPtrFrame(pNode->Data().m_nFrameIndex - pClump->m_nRootNode)->m_pMorphVertexBuffer;
            if (pBuffer != 0 && pBuffer->m_bDirty)
            {
                pBuffer->CreateVertexBuffer();
                CopyMorphVertexBuffer(pBuffer->m_pVertexBuffer[GameRenderer::g_nMorphBufferIndex],
                                      pBuffer->m_pVertexBuffer[1 - GameRenderer::g_nMorphBufferIndex]);
                pBuffer->m_bDirty = false;
            }
        }
        return;
    }

    unsigned int nVisited = 0;
    for (unsigned char nSlot = 0; nSlot < 30; ++nSlot)
    {
        sMorphAnimSource* pSource = m_apSectionSource[nSlot];
        if (pSource == 0)
        {
            break;
        }
        float afDamage[512];
        unsigned char nNumSections = 0;
        bool bChanged = false;
        cMorphSection* pSection = &pNode->Data();
        unsigned char nFrameIndex = pSection->m_nFrameIndex;
        while (nVisited < m_MorphSections.GetCount() && pSection->m_nFrameIndex == nFrameIndex)
        {
            afDamage[nNumSections++] = pSection->m_fDamage;
            if (bChanged || pSection->m_bDirty)
            {
                bChanged = true;
            }
            pSection->m_bDirty = false;
            pNode = pNode->m_pTail;
            ++nVisited;
            if (pNode != 0)
            {
                pSection = &pNode->Data();
            }
        }
        GameRenderer::cFrameData* pFrame = pClump->RetPtrFrame(nFrameIndex - pClump->m_nRootNode);
        if (nFrameIndex != 0xFF && pFrame != 0 && bChanged && pFrame->m_pMorphVertexBuffer != 0)
        {
            const char* pVertexData = pFrame->RetMeshVertexData();
            if (pVertexData != 0)
            {
                GameRenderer::sMeshVertexBuffer* pMeshVB = *(GameRenderer::sMeshVertexBuffer* const*)(pVertexData + 0x14); // TODO typed member
                pFrame->m_pMorphVertexBuffer->CreateVertexBuffer();
                CopyMorphVertexBuffer(pFrame->m_pMorphVertexBuffer->m_pVertexBuffer[GameRenderer::g_nMorphBufferIndex], pMeshVB);
                ApplyMorphSections(pFrame->m_pMorphVertexBuffer->m_pVertexBuffer[GameRenderer::g_nMorphBufferIndex], pMeshVB,
                                   pSource, afDamage, nNumSections);
                pFrame->m_pMorphVertexBuffer->m_bDirty = true;
            }
        }
    }
    m_bDirty = false;
}

// retail 8224C1F0
void cDamageMorphManager::UpdateMorphAnim()
{
    unsigned int nFirstSection = 0;
    for (unsigned int nSlot = 0; nSlot < 30; ++nSlot)
    {
        sMorphAnimSource* pSource = m_apSectionSource[nSlot];
        if (pSource == 0 || pSource->m_nNumKeys == 0)
        {
            return;
        }

        float fTime = m_fMorphAnimTime;
        unsigned int nKey0 = (unsigned int)-1;
        unsigned int nKey1 = (unsigned int)-1;
        float fLerp = Fun_Runtime::g_Numbers.m_f0;
        if (pSource->m_pKeyTimes[0] < fTime)
        {
            if (fTime < pSource->m_pKeyTimes[pSource->m_nNumKeys - 1])
            {
                for (unsigned int i = 0; i < pSource->m_nNumKeys; ++i)
                {
                    if (pSource->m_pKeyTimes[i] <= fTime && fTime < pSource->m_pKeyTimes[i + 1])
                    {
                        nKey0 = i;
                        nKey1 = i + 1;
                        break;
                    }
                }
                fLerp = (fTime - pSource->m_pKeyTimes[nKey0]) / (pSource->m_pKeyTimes[nKey1] - pSource->m_pKeyTimes[nKey0]);
            }
            else
            {
                nKey0 = nKey1 = pSource->m_nNumKeys - 1;
            }
        }
        else
        {
            nKey0 = nKey1 = 0;
        }

        for (unsigned int nSection = 0; nSection < pSource->m_nNumSections; ++nSection)
        {
            unsigned int nIndex = nFirstSection + nSection;
            if (nIndex >= m_MorphSections.GetCount())
            {
                return;
            }
            float fFrom = pSource->m_pKeyValues[pSource->m_nNumSections * nKey0 + nSection];
            float fTo = pSource->m_pKeyValues[pSource->m_nNumSections * nKey1 + nSection];
            cMorphSectionList::QLNode* pNode = m_MorphSections.GetHead();
            for (; nIndex != 0; --nIndex)
            {
                pNode = pNode->m_pTail;
            }
            pNode->Data().m_bDirty = true;
            pNode->Data().m_fDamage = (1.0f - fLerp) * fFrom + fTo * fLerp;
            m_bDirty = true;
        }
        nFirstSection += pSource->m_nNumSections;
    }
}

// retail 8224C390 PROVISIONAL name. Lock/Unlock are XDK inlines (D3D::LockResource 826AC8F0, D3D::UnlockResource 826ACB80
// after LTCG); d3d9ltcg.lib is not linked by tools/build.py yet, so this stays functional.
void CopyMorphVertexBuffer(GameRenderer::sMeshVertexBuffer* pDst, GameRenderer::sMeshVertexBuffer* pSrc)
{
    pDst->m_nVertexCount = pSrc->m_nVertexCount;
    pDst->m_nStride = pSrc->m_nStride;
    pDst->m_nUnknown22 = pSrc->m_nUnknown22;
    pDst->m_pVertexDescriptor = pSrc->m_pVertexDescriptor;
    void* pSrcData;
    void* pDstData;
    pSrc->m_VB.Lock(0, 0, &pSrcData, D3DLOCK_NOOVERWRITE);
    pDst->m_VB.Lock(0, 0, &pDstData, 0);
    memcpy(pDstData, pSrcData, pSrc->m_nStride * pSrc->m_nVertexCount);
    pSrc->m_VB.Unlock();
    pDst->m_VB.Unlock();
}
} // namespace Damage
