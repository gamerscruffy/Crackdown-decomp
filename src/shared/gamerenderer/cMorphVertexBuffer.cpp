// z:\rtw\depts\prog\libraries\shared\gamerenderer\cmorphvertexbuffer.cpp
// Retail 823BC3A8..823BC498 (823BC498 is a leaf without .pdata).
#include "gamerenderer/cMorphVertexBuffer.h"
#include "gamerenderer/cMorphBufferManager.h"
#include "gamerenderer/cFrameData.h"
#include <xgraphics.h>
#include <string.h>

namespace GameRenderer
{
// retail 823BC3A8. Gives the buffer a D3D header over its range of the current block, once per block.
void cMorphVertexBuffer::CreateVertexBuffer()
{
    if (m_pVertexBuffer[g_nMorphBufferIndex] == 0)
    {
        sMeshVertexBuffer* pHeader = &m_Headers[g_nMorphBufferIndex];
        unsigned char* pVertices = g_pMorphBufferManager->m_pBlock[g_nMorphBufferIndex] + m_nOffset[g_nMorphBufferIndex];
        pHeader->m_nVertexCount = 0;
        pHeader->m_nStride = 0;
        pHeader->m_nUnknown22 = 0;
        pHeader->m_pVertexDescriptor = 0;
        memset(&pHeader->m_VB, 0, sizeof(pHeader->m_VB));
        pHeader->m_VB.Common = D3DCOMMON_TYPE_VERTEXBUFFER;
        pHeader->m_VB.ReferenceCount = 1;
        pHeader->m_VB.BaseFlush = D3DFLUSH_INITIAL_VALUE;
        pHeader->m_VB.Format.Type = GPUCONSTANTTYPE_VERTEX;
        XGSetVertexBufferHeader(m_nSize, 0, D3DPOOL_MANAGED, (UINT)pVertices, &pHeader->m_VB);
        cMorphBufferManager::UpdateCachedMemoryFlag(pHeader);
        pHeader->m_nUnknown23 = 0;
        m_pVertexBuffer[g_nMorphBufferIndex] = pHeader;
    }
}

// retail 823BC498. Drops pFrame's reference; the last one returns the buffer to the manager.
void cMorphVertexBuffer::RemoveOwner(cFrameData* pFrame)
{
    if (m_pOwner[0] == pFrame)
    {
        m_pOwner[0] = 0;
        --m_nOwnerCount;
        pFrame->m_pMorphVertexBuffer = 0;
    }
    else if (m_pOwner[1] == pFrame)
    {
        m_pOwner[1] = 0;
        --m_nOwnerCount;
        pFrame->m_pMorphVertexBuffer = 0;
    }
    if (m_nOwnerCount == 0)
    {
        g_pMorphBufferManager->ReturnBuffer(this);
    }
}
} // namespace GameRenderer
