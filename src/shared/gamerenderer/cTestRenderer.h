// z:\rtw\depts\prog\libraries\shared\gamerenderer\cTestRenderer.h (PARTIAL: only the members cLODClump.cpp uses; cTestRenderer.cpp is a separate module)
#ifndef CTESTRENDERER_H
#define CTESTRENDERER_H

#include "fundamental/cVectorip.h"
#include "rws/classfactory.h"
#include "rws/attributes.h"

namespace GameRenderer
{
class cLODClump;

struct cLODClumpListChange // Burn: cTestRenderer::cLODClumpListChange, 8 bytes
{
    cLODClump* m_pClump; // +0
    int m_Op;            // +4 Burn eListChangeOp: 0 = add
};

class cTestRenderer : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 8239F4D0 (non-virtual here: the base chain is unmodelled)
    void RemoveRenderable(cLODClump* pLODClump); // retail 823B50E0 (Burn name by behaviour)
    void RemoveLODClump(cLODClump* pLODClump);   // retail 823B5848 PROVISIONAL name (Burn's, next to RemoveRenderable): cGameBase::TermClump calls it

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 823B5B50

    char m_Unknown0018[0x24 - 0x18];
    // PROVISIONAL offset-based names (the tuning values the attribute parser reads).
    float m_fUnknown24;
    float m_fUnknown28;
    float m_fUnknown2C;
    float m_fUnknown30;
    float m_fUnknown34;
    float m_fUnknown38;
    float m_fUnknown3C;
    float m_fUnknown40;
    float m_fUnknown44;
    float m_fUnknown48;
    float m_fUnknown4C;
    float m_fUnknown50;
    float m_fUnknown54;
    float m_fUnknown58;
    float m_fUnknown5C;
    float m_fUnknown60;
    float m_fUnknown64;
    float m_fUnknown68;
    float m_fUnknown6C;
    float m_fUnknown70;
    float m_fUnknown74;
    float m_fUnknown78;
    float m_fUnknown7C;
    float m_fUnknown80;
    float m_fUnknown84;
    unsigned char m_Unknown0088[0x110 - 0x88];
    Fun_Runtime::cVectorip<cLODClump*, 256> m_ClumpList110;    // +0x110 PROVISIONAL offset name; capacity not verified
    unsigned char m_Unknown0520[0x2060 - 0x520];
    Fun_Runtime::cVectorip<cLODClump*, 256> m_ClumpList2060;   // +0x2060 (Burn: one of the cVectorip<cLODClump*,512> lists)
    unsigned char m_Unknown2870[0x9DA0 - 0x2870]; // size of the list above not verified
    Fun_Runtime::cVectorip<cLODClumpListChange, 3000> m_LODClumpListChanges; // Burn name; capacity from Burn; // +0x9DA0 8-byte entries {clump, op}; PROVISIONAL
};

extern cTestRenderer* g_pTestRenderer; // retail 82DE2704
extern unsigned char g_Unknown82BA9C65;  // retail 82BA9C65 PROVISIONAL address name (tested by RemoveRenderable)
} // namespace GameRenderer

#endif
