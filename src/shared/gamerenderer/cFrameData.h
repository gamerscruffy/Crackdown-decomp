// z:\rtw\depts\prog\libraries\shared\gamerenderer\cFrameData.h (path assumed from the class name; Burn's cFrameData is 0x60 as well but laid out differently from +0x50)
// Layout from retail: the constructor inlined into the frame pool's GetOne (823BE9D0) and cClump::Init (8239F6A8).
#ifndef CFRAMEDATA_H
#define CFRAMEDATA_H

#include "fundamental/Matrix.h"

namespace GameRenderer
{
class cClump;
class cMorphVertexBuffer;

class cFrameData
{
public:
    cFrameData() : m_nNodeIndex(0), m_nFlags(0), m_pMorphVertexBuffer(0), m_pUnknown58(0)
    {
        for (int i = 0; i < 4; ++i)
        {
            m_pMesh[i] = 0;
        }
        m_nFlags = (m_nFlags & ~eFlag_Bit3) | eFlag_Bit3;
    }

    void Term(); // retail 823A15A8 (Burn: cFrameData::Term)
    // retail 823A14A8 PROVISIONAL name. Gives this frame and pOther one morph vertex buffer (or refreshes the
    // priority of the one this frame has); pOtherClump is passed but not read.
    bool ShareMorphVertexBuffer(cFrameData* pOther, cClump* pOtherClump, bool bCreate, float fPriority);

    // TODO typed member: m_pMesh[0]'s 16-byte aligned resource header; flag 0x200000 means a vertex data block at
    // the header's +0x1C offset, whose +0x14 is the mesh's sMeshVertexBuffer. Inlined into 823A14A8 and 8224BF70.
    const char* RetMeshVertexData() const
    {
        const unsigned int* pHeader = (const unsigned int*)(((unsigned int)m_pMesh[0] + 0x7F) & ~0xF);
        return (pHeader[0] & 0x200000) != 0 ? (const char*)pHeader + pHeader[7] : 0;
    }

    enum eFlags
    {
        eFlag_Bit3 = 1 << 3, // PROVISIONAL: starts set; cClump::Init sets it when the node's type byte (+0x6C) is 0
    };

    Fun_Runtime::Mtx m_Transform;     // +0x00 (the constructor writes the identity)
    void* m_pMesh[4];                 // +0x40 Burn: Renderer::RuffianMesh::Mesh* m_pMesh[4]
    cMorphVertexBuffer* m_pMorphVertexBuffer; // +0x50 owned by g_pMorphBufferManager (cMorphVertexBuffer::m_pOwner)
    cClump* m_pClump;                 // +0x54 set by cClump::Init (never by the constructor; Burn has it at +0x50)
    void* m_pUnknown58;               // +0x58 (Burn: damage levels / flags) cleared by the constructor and Init
    unsigned char m_nNodeIndex;       // +0x5C Burn: m_nNodeIndex
    unsigned char m_nFlags;           // +0x5D see eFlags
    unsigned char m_Unknown5E[2];
};
} // namespace GameRenderer

#endif // CFRAMEDATA_H
