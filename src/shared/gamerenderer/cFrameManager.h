// z:\rtw\depts\prog\libraries\shared\gamerenderer\cFrameManager.h (Burn: GameRenderer::cFrameManager, there with a 2048 entry pool; CD1's holds 40000)
// Layout from retail InitFrames (823B7BC0): allocation 0x3D0920 = the pool itself (vtable 820A4150 at +0).
#ifndef CFRAMEMANAGER_H
#define CFRAMEMANAGER_H

#include "gamerenderer/cFrameData.h"
#include "fundamental/cPool.h"

namespace GameRenderer
{
class cClump;

class cFrameManager
{
public:
    bool SetupClump(cClump* pClump, unsigned int nNumFrames); // retail 823B7C88 (Burn name)
    bool AddExtraFrame(cClump* pClump);                       // retail 823B7D08 (Burn name)
    void ShutDownClump(cClump* pClump);                       // Burn name; inlined into cClump::Term (823A0218)

    Fun_Runtime::cPool<cFrameData, 40000> m_FramePool; // +0x00 Burn: m_FramePool
};

extern cFrameManager* g_pFrameManager; // retail 82DE26C4 (Burn: g_pFrameManager is not listed; name PROVISIONAL)

void InitFrames(); // retail 823B7BC0 (Burn takes nNumFrames; retail's pool size is fixed)
} // namespace GameRenderer

#endif // CFRAMEMANAGER_H
