// z:\rtw\depts\prog\libraries\shared\fundamental\cRandManager.cpp
#include "cRandManager.h"
#include "cRandGen.h"
#include "Memory.h"

cRandManager* g_pRandManager = 0; // retail 82DE2648

// retail 823780A8. The list constructor is inlined; the critical section and count are set up after the
// new's null check, so they are not part of the constructor.
void cRandManager::Create()
{
    ASSERT(g_pRandManager == 0); // line 24 (Release only)
    g_pRandManager = new(eMem_Game, __FILE__, 25) cRandManager;
    InitializeCriticalSection(&g_pRandManager->m_Lock);
    g_pRandManager->m_nNumGens = 0;
}

// retail 82378150. Called on g_pRandManager but works through the global, not `this`.
void cRandManager::Register(cRandGen* pGen)
{
    cRandManager* pMgr = g_pRandManager;
    EnterCriticalSection(&pMgr->m_Lock);
    pMgr->m_Gens.push_back(pGen);
    ++pMgr->m_nNumGens;
    LeaveCriticalSection(&pMgr->m_Lock);
}

// retail 823781C0
void cRandManager::Unregister(cRandGen* pGen)
{
    cRandManager* pMgr = g_pRandManager;
    EnterCriticalSection(&pMgr->m_Lock);
    for (std::list<cRandGen*, Fun_Runtime::cAllocator<cRandGen*, eMem_Game> >::iterator it = pMgr->m_Gens.begin(); it != pMgr->m_Gens.end(); ++it)
    {
        if (*it == pGen)
        {
            pMgr->m_Gens.erase(it);
            LeaveCriticalSection(&pMgr->m_Lock);
            // ORIGINAL BUG: the count is decremented after the lock is released, so it races with a
            // concurrent Register/Unregister (Register increments it inside the lock).
            --pMgr->m_nNumGens;
            return;
        }
    }
    LeaveCriticalSection(&pMgr->m_Lock);
}
