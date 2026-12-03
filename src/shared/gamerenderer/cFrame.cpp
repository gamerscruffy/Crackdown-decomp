// z:\rtw\depts\prog\libraries\shared\gamerenderer\cframe.cpp (Burn: cFrame.obj holds the cFrameData methods)
// Retail 823A14A8..823A15A8.
#include "gamerenderer/cFrameData.h"
#include "gamerenderer/cMorphBufferManager.h"

namespace GameRenderer
{
// retail 823A14A8
bool cFrameData::ShareMorphVertexBuffer(cFrameData* pOther, cClump* pOtherClump, bool bCreate, float fPriority)
{
    if (m_pMorphVertexBuffer != 0)
    {
        m_pMorphVertexBuffer->m_fPriority = fPriority;
        return false;
    }
    if (bCreate && m_pMesh[0] != 0)
    {
        const char* pVertexData = RetMeshVertexData(); // ORIGINAL BUG: not checked for 0 here (8224BF70 does)
        cMorphVertexBuffer* pBuffer =
            g_pMorphBufferManager->AllocateBuffer(*(const sMeshVertexBuffer* const*)(pVertexData + 0x14), fPriority); // TODO typed member
        if (pBuffer != 0)
        {
            pOther->m_pMorphVertexBuffer = m_pMorphVertexBuffer; // retail copies this frame's (still null) pointer first
            pBuffer->m_pOwner[pBuffer->m_nOwnerCount] = this;
            m_pMorphVertexBuffer = pBuffer;
            ++pBuffer->m_nOwnerCount;
            pBuffer->m_pOwner[pBuffer->m_nOwnerCount] = pOther;
            pOther->m_pMorphVertexBuffer = pBuffer;
            ++pBuffer->m_nOwnerCount;
            return true;
        }
    }
    return false;
}

// retail 823A15A8
void cFrameData::Term()
{
    m_pClump = 0;
    for (int i = 0; i < 4; ++i)
    {
        m_pMesh[i] = 0;
    }
    m_nNodeIndex = 0;
    m_nFlags = 0;
    m_pUnknown58 = 0;
    if (m_pMorphVertexBuffer != 0)
    {
        m_pMorphVertexBuffer->RemoveOwner(this);
    }
    m_Transform.Set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
}
} // namespace GameRenderer
