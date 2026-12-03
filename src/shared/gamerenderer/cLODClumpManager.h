// z:\rtw\depts\prog\libraries\shared\gamerenderer\cLODClumpManager.h (Burn: GameRenderer::cLODClumpManager, there with a 512 entry pool; CD1's holds 2000)
// Layout from retail InitLODClumps (823B7EC0): allocation 0x374C70 = 0x10 + cPool<cLODClump, 2000> (0x1F60 + 2000 * 0x710).
#ifndef CLODCLUMPMANAGER_H
#define CLODCLUMPMANAGER_H

#include "gamerenderer/cLODClump.h"
#include "fundamental/cPool.h"

namespace GameRenderer
{
class cLODClumpManager
{
public:
    __forceinline cLODClumpManager() : m_bIsCreatingLODClump(false), m_bIsDestroyingLODClump(false) {} // inlined into InitLODClumps (pool constructor too)

    cLODClump* RetLODClumpToUse();                    // retail 823B7D88 (the pool's GetOne is inlined)
    void StopUsingLODClump(cLODClump* pLODClump);     // retail 823B7E60

    bool m_bIsCreatingLODClump;                       // +0x00 Burn: bIsCreatingLODClump
    bool m_bIsDestroyingLODClump;                     // +0x01 Burn: bIsDestroyingCreatingLODClump
    unsigned char m_Unknown02[0x10 - 0x02];
    Fun_Runtime::cPool<cLODClump, 2000> m_LODClumpPool; // +0x10 Burn: m_LODClumpPool (retail vtable 820A40F4)
};

extern cLODClumpManager* g_pLODClumpManager; // retail 82D83F48 (name from Burn)

void InitLODClumps(); // retail 823B7EC0 (Burn takes nNumLODClumps; retail's pool size is fixed)
} // namespace GameRenderer

#endif // CLODCLUMPMANAGER_H
