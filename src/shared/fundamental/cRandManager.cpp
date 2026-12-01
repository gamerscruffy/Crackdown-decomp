// z:\rtw\depts\prog\libraries\shared\fundamental\cRandManager.cpp
#include "cRandManager.h"
#include "cRandGen.h"
#include "Memory.h"

cRandManager* g_pRandManager = 0; // retail 82DE2648

// retail 82384160: list<T*>::_Insert stays out of line (shared by 4 callers incl. Register). Stock VS2005
// <list> body (no iterator debugging), only noinline added.
template<> inline __declspec(noinline) void
std::list<cRandGen*, Fun_Runtime::cAllocator<cRandGen*, eMem_Game> >::_Insert(iterator _Where, cRandGen* const& _Val)
{
    _Nodeptr _Pnode = _Where._Mynode();
    _Nodeptr _Newnode = _Buynode(_Pnode, _Prevnode(_Pnode), _Val);
    _Incsize(1);
    _Prevnode(_Pnode) = _Newnode;
    _Nextnode(_Prevnode(_Newnode)) = _Newnode;
}

// retail 823780A8 (matched). The chained assignment keeps the new object in a register (no reload of the
// global) and stores the global in both arms of the null check. The list constructor is inlined; the critical section and count are set up after the
// new's null check, so they are not part of the constructor.
void cRandManager::Create()
{
    ASSERT(g_pRandManager == 0); // line 24 (Release only)
    cRandManager* pMgr = g_pRandManager = new(eMem_Game, __FILE__, 25) cRandManager;
    InitializeCriticalSection(&pMgr->m_Lock);
    pMgr->m_nNumGens = 0;
}

// retail 82378150. Called on g_pRandManager but works through the global, not `this`.
// Remaining diff (also Unregister): retail stores the unused `this` to its home slot (stw r3,0x84(r1)).
// Writing the bodies on `this` with real callers and no anchor makes our LTCG fold `this` to a load of
// g_pRandManager too (so the original likely used `this`), but still without the spill; kept on the global.
__declspec(noinline) void cRandManager::Register(cRandGen* pGen) // noinline: retail calls it from ~130 inlined cRandGen ctors
{
    cRandManager* pMgr = g_pRandManager;
    EnterCriticalSection(&pMgr->m_Lock);
    pMgr->m_Gens.push_back(pGen);
    ++pMgr->m_nNumGens;
    LeaveCriticalSection(&pMgr->m_Lock);
}

// retail 823781C0
__declspec(noinline) void cRandManager::Unregister(cRandGen* pGen)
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
