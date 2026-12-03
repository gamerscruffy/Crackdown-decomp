// z:\rtw\depts\prog\libraries\shared\gamerenderer\cmorphbuffermanager.h (path assumed from cmorphbuffermanager.cpp)
// Layout from retail: created by 82322F28 with new(0x6A90), constructor 823BBD50. Two contiguous blocks (one per
// g_nMorphBufferIndex) hold the morphed vertices of every cMorphVertexBuffer at the same offset.
#ifndef CMORPHBUFFERMANAGER_H
#define CMORPHBUFFERMANAGER_H

#include "gamerenderer/cMorphVertexBuffer.h"
#include "fundamental/cPool.h"
#include "fundamental/cVectorip.h"

namespace GameRenderer
{
class cMorphBufferManager;

extern cMorphBufferManager* g_pMorphBufferManager; // retail 82DE2770
extern char g_nMorphBufferIndex;                     // retail 82DE271E PROVISIONAL name: block the renderer writes this frame
extern bool g_bMorphBuffersEvicted;                  // retail 82DE271D PROVISIONAL name: set when AllocateBuffer evicts

class cMorphBufferManager
{
public:
    enum { nMAX_BUFFERS = 200 };

    cMorphBufferManager(); // retail 823BBD50

    static void UpdateCachedMemoryFlag(sMeshVertexBuffer* pHeader); // retail 823BBEB0 PROVISIONAL name
    cMorphVertexBuffer* AllocateBuffer(const sMeshVertexBuffer* pSource, float fPriority); // retail 823BBF10 PROVISIONAL name
    void Defragment();                                                         // retail 823BC130 PROVISIONAL name
    void ReturnBuffer(cMorphVertexBuffer* pBuffer);                            // retail 823BC250 PROVISIONAL name

    unsigned int m_nBlockSize; // +0x00
    unsigned int m_nUsed;      // +0x04
    Fun_Runtime::cPool<cMorphVertexBuffer, nMAX_BUFFERS> m_BufferPool;     // +0x10
    Fun_Runtime::cVectorip<cMorphVertexBuffer*, nMAX_BUFFERS> m_Buffers;   // +0x6750
    unsigned char* m_pBlock[2]; // +0x6A80
};
} // namespace GameRenderer

#endif // CMORPHBUFFERMANAGER_H
