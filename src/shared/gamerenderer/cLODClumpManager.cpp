// z:\rtw\depts\prog\libraries\shared\gamerenderer\cLODClumpManager.cpp
// Retail 823B7D88..823B7F84 (cLODClumpManager.cpp; 823B7C88/823B7D08 before it are cClump's bone matrix pool).
// Pool instances it pulls in: 823BE900 cPoolBase<cLODClump>::ReturnOne, 823BECE0 cPool<cLODClump, 2000>::Reset
// (the pool's deleting destructor is 823BEB78, vtable 820A40F4).
#include "gamerenderer/cLODClumpManager.h"
#include "fundamental/Memory.h"

namespace GameRenderer
{
cLODClumpManager* g_pLODClumpManager; // retail 82D83F48

static unsigned int s_nLODClumpsRequested; // retail 835AA710 (PROVISIONAL name: only ever incremented by RetLODClumpToUse)

// retail 823B7D88
cLODClump* cLODClumpManager::RetLODClumpToUse()
{
    // retail never touches `this`: it reloads the global (RULE-EXCEPTION: bytes show g_pLODClumpManager is used here)
    cLODClumpManager* pManager = g_pLODClumpManager;
    pManager->m_bIsCreatingLODClump = true;
    ++s_nLODClumpsRequested;
    cLODClump* pLODClump = pManager->m_LODClumpPool.GetOne();
    pManager->m_bIsCreatingLODClump = false;
    return pLODClump;
}

// retail 823B7E60
void cLODClumpManager::StopUsingLODClump(cLODClump* pLODClump)
{
    // retail never touches `this` here either (see RetLODClumpToUse)
    cLODClumpManager* pManager = g_pLODClumpManager;
    pManager->m_bIsDestroyingLODClump = true;
    pLODClump->Reset();
    pManager->m_LODClumpPool.ReturnOne(pLODClump);
    pManager->m_bIsDestroyingLODClump = false;
}

// retail 823B7EC0
void InitLODClumps()
{
    g_pLODClumpManager = new (eMem_Scene_Graph, __FILE__, 93) cLODClumpManager;
}
} // namespace GameRenderer

extern unsigned int g_nUnknown83071034; // retail 83071034
extern unsigned int g_nUnknown8307100C; // retail 8307100C

// retail 823B2AB0 (PROVISIONAL name): vtable 820A40F4 slot 19; maps the event id to the state at +0xE4
void cLODClumpManager_OnEvent_823B2AB0(char* pThis, const unsigned int* pEvent)
{
    if (*pEvent == g_nUnknown83071034)
        *(int*)(pThis + 0xE4) = 1;
    else if (*pEvent == g_nUnknown8307100C)
        *(int*)(pThis + 0xE4) = 2;
}
