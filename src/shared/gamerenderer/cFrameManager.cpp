// z:\rtw\depts\prog\libraries\shared\gamerenderer\cFrameManager.cpp
// Retail 823B7BC0..823B7D88 (the frame pool's GetOne is 823BE9D0, its deleting destructor 823BEBF0, vtable 820A4150).
// ShutDownClump (Burn) has no retail function of its own: it is inlined into cClump::Term.
#include "gamerenderer/cFrameManager.h"
#include "gamerenderer/cClump.h"
#include "fundamental/Memory.h"

namespace GameRenderer
{
cFrameManager* g_pFrameManager; // retail 82DE26C4

// retail 823B7BC0
void InitFrames()
{
    g_pFrameManager = new (eMem_Scene_Graph, __FILE__, 27) cFrameManager;
}

// retail 823B7C88. Like the LOD clump manager, retail reads the global instead of using `this`.
bool cFrameManager::SetupClump(cClump* pClump, unsigned int nNumFrames)
{
    cFrameManager* pManager = g_pFrameManager;
    if (nNumFrames > pManager->m_FramePool.RetCapacity() - pManager->m_FramePool.RetUsed())
    {
        return false;
    }
    for (unsigned int i = 0; i < nNumFrames; ++i)
    {
        pClump->m_Frames[i] = pManager->m_FramePool.GetOneOutOfLine();
    }
    pClump->m_nNumFrames = (unsigned char)nNumFrames;
    return true;
}

// retail 823B7D08
bool cFrameManager::AddExtraFrame(cClump* pClump)
{
    pClump->m_Frames[pClump->m_nNumFrames] = g_pFrameManager->m_FramePool.GetOneOutOfLine();
    if (pClump->m_Frames[pClump->m_nNumFrames] != 0)
    {
        ++pClump->m_nNumFrames;
        return true;
    }
    return false;
}

// inlined into retail 823A0218 (cClump::Term). Reads the global, not this.
void cFrameManager::ShutDownClump(cClump* pClump)
{
    cFrameManager* pManager = g_pFrameManager;
    for (unsigned int i = 0; i < pClump->m_nNumFrames; ++i)
    {
        pClump->m_Frames[i]->Term();
        pManager->m_FramePool.ReturnOneInline(pClump->m_Frames[i]);
        pClump->m_Frames[i] = 0;
    }
}
} // namespace GameRenderer
