// PROVISIONAL file: the AI object pool declared in cAiManager.h.
#include "ai/cAiManager.h"

// retail 8215A378: hands out the first free object of a type, or 0.
void* cAiObjectPool::Create(int nType, void* pOwner)
{
    std::vector<sAiPoolSlot>& aSlots = m_aSlots[nType];
    for (std::vector<sAiPoolSlot>::iterator it = aSlots.begin(); it != aSlots.end(); ++it)
    {
        if (!it->m_bUsed)
        {
            cAiPoolObject* pObject = it->m_pObject;
            pObject->m_pOwner = pOwner;
            pObject->Reset();
            it->m_bUsed = true;
            return pObject;
        }
    }
    return 0;
}

// retail 8215A430
void cAiObjectPool::Release(int nType, void* pObject)
{
    std::vector<sAiPoolSlot>& aSlots = m_aSlots[nType];
    for (std::vector<sAiPoolSlot>::iterator it = aSlots.begin(); it != aSlots.end(); ++it)
    {
        if (it->m_pObject == pObject)
        {
            static_cast<cAiPoolObject*>(pObject)->m_pOwner = 0;
            it->m_bUsed = false;
            return;
        }
    }
}
