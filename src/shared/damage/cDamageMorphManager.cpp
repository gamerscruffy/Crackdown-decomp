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
} // namespace Damage
