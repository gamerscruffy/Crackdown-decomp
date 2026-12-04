// z:\rtw\depts\prog\libraries\shared\gamerenderer\cTestRenderer.h (PARTIAL: only the members cLODClump.cpp uses; cTestRenderer.cpp is a separate module)
#ifndef CTESTRENDERER_H
#define CTESTRENDERER_H

#include "fundamental/cVectorip.h"

namespace GameRenderer
{
class cLODClump;

struct cLODClumpListChange // Burn: cTestRenderer::cLODClumpListChange, 8 bytes
{
    cLODClump* m_pClump; // +0
    int m_Op;            // +4 Burn eListChangeOp: 0 = add
};

class cTestRenderer
{
public:
    void RemoveRenderable(cLODClump* pLODClump); // retail 823B50E0 (Burn name by behaviour)
    void RemoveLODClump(cLODClump* pLODClump);   // retail 823B5848 PROVISIONAL name (Burn's, next to RemoveRenderable): cGameBase::TermClump calls it

    unsigned char m_Unknown0000[0x2060];
    Fun_Runtime::cVectorip<cLODClump*, 256> m_ClumpList2060;   // +0x2060 (Burn: one of the cVectorip<cLODClump*,512> lists)
    unsigned char m_Unknown2870[0x9DA0 - 0x2870]; // size of the list above not verified
    Fun_Runtime::cVectorip<cLODClumpListChange, 3000> m_LODClumpListChanges; // Burn name; capacity from Burn; // +0x9DA0 8-byte entries {clump, op}; PROVISIONAL
};

extern cTestRenderer* g_pTestRenderer; // retail 82DE2704
} // namespace GameRenderer

#endif
