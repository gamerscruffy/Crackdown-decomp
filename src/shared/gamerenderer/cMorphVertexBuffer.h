// z:\rtw\depts\prog\libraries\shared\gamerenderer\cmorphvertexbuffer.h
// Layout from retail: cMorphBufferManager's pool objects (0x80 bytes), filled by 823BBF10 and 823BC3A8.
#ifndef CMORPHVERTEXBUFFER_H
#define CMORPHVERTEXBUFFER_H

#include <xtl.h>

namespace GameRenderer
{
class cFrameData;

// PROVISIONAL name: the vertex buffer a mesh's resource holds (and cMorphVertexBuffer places over its blocks):
// a D3D header plus the vertex layout (8224C390 copies one into another, m_nStride * m_nVertexCount bytes).
struct sMeshVertexBuffer
{
    D3DVertexBuffer m_VB;           // +0x00
    unsigned short m_nStride;       // +0x20
    unsigned char m_nUnknown22;     // +0x22
    unsigned char m_nUnknown23;     // +0x23
    unsigned int m_nVertexCount;    // +0x24
    const unsigned char* m_pVertexDescriptor; // +0x28 TODO type: AllocateBuffer reads the vertex size at +9
};

class cMorphVertexBuffer
{
public:
    void CreateVertexBuffer();            // retail 823BC3A8 PROVISIONAL name
    void RemoveOwner(cFrameData* pFrame); // retail 823BC498 PROVISIONAL name

    sMeshVertexBuffer m_Headers[2];         // +0x00 one per g_nMorphBufferIndex
    sMeshVertexBuffer* m_pVertexBuffer[2];  // +0x58 &m_Headers[i] once created
    unsigned int m_nOffset[2];                     // +0x60 byte offset into cMorphBufferManager::m_pBlock[i]
    float m_fPriority;                             // +0x68 lowest is evicted first
    unsigned int m_nSize;                          // +0x6C bytes used in each block
    cFrameData* m_pOwner[2];                       // +0x70 frames whose m_pMorphVertexBuffer is this
    char m_nOwnerCount;                            // +0x78 (retail sign-extends it to index m_pOwner)
    bool m_bDirty;                                 // +0x79 PROVISIONAL: cleared once the other block's copy is taken
    unsigned char m_Unknown7A[0x80 - 0x7A];
};
} // namespace GameRenderer

#endif // CMORPHVERTEXBUFFER_H
