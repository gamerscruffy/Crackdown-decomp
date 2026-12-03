// z:\rtw\depts\prog\libraries\shared\damage\cDamageMorphManager.cpp
// Retail 8224BA58 / 8224BBB8 (PARTIAL: see cDamageMorphManager.h for what is not written).
#include "damage/cDamageMorphManager.h"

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
    m_fMorphAnimTime = 0.0f;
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
        float fLerp = 0.0f;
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
} // namespace Damage
