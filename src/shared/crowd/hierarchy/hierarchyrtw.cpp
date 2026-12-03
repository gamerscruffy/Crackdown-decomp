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
