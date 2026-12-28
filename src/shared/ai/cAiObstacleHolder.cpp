#include "ai/cAiManager.h"
#include "ai/cAiObstacleHolder.h"

// retail 821616C8
bool cAiObstacleHolder::Register()
{
    if (m_pObject == 0)
    {
        cAiObstacleObject* pObject = 0;
        cAiManager* pManager = cAiManager::ms_pInstance;
        if (!pManager->m_bUnknown155 && pManager->m_pHandle != 0)
        {
            pObject = (cAiObstacleObject*)pManager->m_pObjects->Create(3, this);
        }
        m_pObject = pObject;
        return pObject != 0;
    }
    return false;
}

// retail 82161760
void cAiObstacleHolder::Unregister()
{
    cAiObstacleObject* pObject = m_pObject;
    if (pObject != 0)
    {
        cAiManager* pManager = cAiManager::ms_pInstance;
        if (!pManager->m_bUnknown155 && pManager->m_pHandle != 0)
        {
            pObject->Deactivate();
            pManager->m_pObjects->Release(3, pObject);
        }
        m_pObject = 0;
    }
}

// retail 82161FB8
void cAiObstacleHolder::Virtual_00()
{
    if (m_pObject == 0)
    {
        cAiManager* pManager = cAiManager::ms_pInstance;
        m_pObject = (!pManager->m_bUnknown155 && pManager->m_pHandle != 0)
                        ? (cAiObstacleObject*)pManager->m_pObjects->Create(2, this)
                        : 0;
    }
}

// retail 82162028
void cAiObstacleHolder::Virtual_04()
{
    cAiObstacleObject* pObject = m_pObject;
    if (pObject != 0)
    {
        cAiManager* pManager = cAiManager::ms_pInstance;
        if (!pManager->m_bUnknown155 && pManager->m_pHandle != 0)
        {
            pObject->v8();
            pManager->m_pObjects->Release(2, pObject);
        }
        m_pObject = 0;
    }
}

// retail 82162098
void cAiObstacleHolder::Activate()
{
    if (m_pObject != 0)
    {
        cAiManager* pManager = cAiManager::ms_pInstance;
        if (!pManager->m_bUnknown155 && pManager->m_pHandle != 0)
        {
            bool bAdded = pManager->m_pHandle->Add(m_pObject) == 1;
            if (bAdded)
            {
                ++pManager->m_nNumObstacles;
            }
        }
    }
}

// retail 82162110 PROVISIONAL name: the counterpart of Activate
void cAiObstacleHolder::Unknown82162110()
{
    cAiObstacleObject* pObject = m_pObject;
    if (pObject == 0)
        return;
    cAiManager* pManager = cAiManager::ms_pInstance;
    if (pManager->m_bUnknown155)
        return;
    cAiKynapseHandle* pHandle = pManager->m_pHandle;
    if (pHandle == 0)
        return;
    if (*(unsigned int*)((char*)pObject + 0x28) == 0)
        return;
    --pManager->m_nNumObstacles;
    *((unsigned char*)pObject + 0x88) = 0;
    pHandle->Remove(pObject);
}
