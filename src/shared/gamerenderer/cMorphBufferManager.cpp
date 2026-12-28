// z:\rtw\depts\prog\libraries\shared\gamerenderer\cmorphbuffermanager.cpp
// Retail 823BBD50..823BC250. The buffer pool's GetOne is 823BEAC0 (vtable 820A4154); the sorts are std::sort
// instances 823BF478 (by priority) and 823BF5F8 (by offset in the current block).
#include "gamerenderer/cMorphBufferManager.h"
#include "gamerenderer/cFrameData.h"
#include "damage/cDamageMorphManager.h"
#include "fundamental/Memory.h"
#include <xgraphics.h>
#include <algorithm>

// Kernel export (xboxkrnl ordinal 196, import thunk retail 82742560); not declared by the XDK headers.
extern "C" DWORD __stdcall MmQueryAddressProtect(void* pAddress);
// retail 82939148 (core/HandSmall6.cpp; owner not identified yet): releases a vertex buffer header's resource.
void ReleaseExtraIfSet(char* p);

namespace GameRenderer
{
cMorphBufferManager* g_pMorphBufferManager; // retail 82DE2770
char g_nMorphBufferIndex;                   // retail 82DE271E
bool g_bMorphBuffersEvicted;                // retail 82DE271D

static bool LowerPriority(const cMorphVertexBuffer* pA, const cMorphVertexBuffer* pB)
{
    return pA->m_fPriority < pB->m_fPriority;
}

static bool LowerOffset(const cMorphVertexBuffer* pA, const cMorphVertexBuffer* pB)
{
    return pA->m_nOffset[g_nMorphBufferIndex] < pB->m_nOffset[g_nMorphBufferIndex];
}

// retail 823BBD50
cMorphBufferManager::cMorphBufferManager()
    : m_nBlockSize(0x280000), m_nUsed(0)
{
    for (int i = 0; i < 2; ++i)
    {
        m_pBlock[i] = (unsigned char*)Fun_Runtime::FunMalloc_Contiguous(m_nBlockSize, 0x80, eMem_Morph_Buffers,
                                                                         PAGE_READWRITE, Fun_Runtime::eMemCtorType_None,
                                                                         __FILE__, __LINE__);
    }
}

// retail 823BBEB0: blocks whose pages are cached get D3DUSAGE_CPU_CACHED_MEMORY.
void cMorphBufferManager::UpdateCachedMemoryFlag(sMeshVertexBuffer* pHeader)
{
    void* pAddress = (void*)(pHeader->m_VB.Format.BaseAddress << 2);
    if (pAddress != 0)
    {
        if ((MmQueryAddressProtect(pAddress) & (PAGE_NOCACHE | PAGE_WRITECOMBINE)) != 0)
        {
            pHeader->m_VB.Common &= ~D3DCOMMON_CPU_CACHED_MEMORY;
        }
        else
        {
            pHeader->m_VB.Common |= D3DCOMMON_CPU_CACHED_MEMORY;
        }
    }
}

// retail 823BBF10. Reads the global, not this. When the block is full, the lowest-priority buffers below
// fPriority are evicted until the new one fits.
cMorphVertexBuffer* cMorphBufferManager::AllocateBuffer(const sMeshVertexBuffer* pSource, float fPriority)
{
    cMorphBufferManager* pManager = g_pMorphBufferManager;
    unsigned int nSize = (pSource->m_pVertexDescriptor[9] * pSource->m_nVertexCount + 0x10) & ~0xF;
    cMorphVertexBuffer* pBuffer = 0;

    if (nSize + pManager->m_nUsed < pManager->m_nBlockSize)
    {
        if (pManager->m_Buffers.size() >= nMAX_BUFFERS)
        {
            return 0;
        }
        pBuffer = pManager->m_BufferPool.GetOneOutOfLine();
        if (pBuffer == 0)
        {
            return 0;
        }
        pBuffer->m_fPriority = fPriority;
        pBuffer->m_nSize = nSize;
        pManager->m_Buffers.push_back(pBuffer);
        for (int i = 0; i < 2; ++i)
        {
            pBuffer->m_pVertexBuffer[i] = 0;
            pBuffer->m_nOffset[i] = pManager->m_nUsed;
        }
        pManager->m_nUsed += nSize;
        return pBuffer;
    }

    std::sort(pManager->m_Buffers.begin(), pManager->m_Buffers.end(), LowerPriority);
    unsigned int nFree = pManager->m_nBlockSize - pManager->m_nUsed;
    unsigned int nCount = 0;
    for (; nCount < pManager->m_Buffers.size(); ++nCount)
    {
        if (nFree >= nSize)
        {
            break;
        }
        cMorphVertexBuffer* pOld = pManager->m_Buffers.begin()[nCount];
        if (pOld->m_fPriority >= fPriority)
        {
            break;
        }
        nFree += pOld->m_nSize;
    }
    if (nFree >= nSize)
    {
        // ORIGINAL BUG: evicts nCount + 1 buffers, one more than the nCount that freed enough space.
        for (unsigned int i = 0; i <= nCount; ++i)
        {
            pManager->ReturnBuffer(*pManager->m_Buffers.begin());
            g_bMorphBuffersEvicted = true;
        }
        if (pManager->m_Buffers.size() == nMAX_BUFFERS)
        {
            return 0;
        }
        pBuffer = pManager->m_BufferPool.GetOneOutOfLine();
        pBuffer->m_fPriority = fPriority;
        pBuffer->m_nSize = nSize;
        for (int i = 0; i < 2; ++i)
        {
            pBuffer->m_pVertexBuffer[i] = 0;
            pBuffer->m_nOffset[i] = pManager->m_nUsed;
        }
        pManager->m_nUsed += nSize;
        pManager->m_Buffers.push_back(pBuffer);
    }
    return pBuffer;
}

// retail 823BC130. Reads the global, not this. Packs the current block's buffers to the front in offset order;
// a moved buffer gets a new header and takes its vertices from the other block.
void cMorphBufferManager::Defragment()
{
    cMorphBufferManager* pManager = g_pMorphBufferManager;
    std::sort(pManager->m_Buffers.begin(), pManager->m_Buffers.end(), LowerOffset);
    unsigned int nOffset = 0;
    for (cMorphVertexBuffer** it = pManager->m_Buffers.begin(); it != pManager->m_Buffers.end(); ++it)
    {
        cMorphVertexBuffer* pBuffer = *it;
        if (pBuffer->m_nOffset[g_nMorphBufferIndex] != nOffset)
        {
            sMeshVertexBuffer* pHeader = pBuffer->m_pVertexBuffer[g_nMorphBufferIndex];
            if (pHeader != 0)
            {
                XGSetVertexBufferHeader(pBuffer->m_nSize, 0, D3DPOOL_MANAGED,
                                        (UINT)(g_pMorphBufferManager->m_pBlock[g_nMorphBufferIndex] + nOffset), &pHeader->m_VB);
                UpdateCachedMemoryFlag(pHeader);
                Damage::CopyMorphVertexBuffer(pBuffer->m_pVertexBuffer[g_nMorphBufferIndex],
                                              pBuffer->m_pVertexBuffer[1 - g_nMorphBufferIndex]);
                pBuffer->m_bDirty = false;
            }
            pBuffer->m_nOffset[g_nMorphBufferIndex] = nOffset;
        }
        nOffset += pBuffer->m_nSize;
    }
    pManager->m_nUsed = nOffset;
}

// retail 823BC250
void cMorphBufferManager::ReturnBuffer(cMorphVertexBuffer* pBuffer)
{
    for (int i = 0; i < 2; ++i)
    {
        sMeshVertexBuffer* pHeader = pBuffer->m_pVertexBuffer[i];
        if (pHeader != 0)
        {
            if (pHeader->m_VB.Common != 0)
            {
                ReleaseExtraIfSet(reinterpret_cast<char*>(pHeader));
                pHeader->m_VB.Common = 0;
                pHeader->m_VB.Format.BaseAddress = 0;
            }
            pHeader->m_nVertexCount = 0;
            pHeader->m_pVertexDescriptor = 0;
        }
        pBuffer->m_pVertexBuffer[i] = 0;
        pBuffer->m_nOffset[i] = 0;
    }
    cMorphVertexBuffer** it = std::find(m_Buffers.begin(), m_Buffers.end(), pBuffer);
    if (it != m_Buffers.end())
    {
        m_Buffers.erase(it);
    }
    m_nUsed -= pBuffer->m_nSize;
    if (pBuffer->m_pOwner[0] != 0)
    {
        pBuffer->m_pOwner[0]->m_pMorphVertexBuffer = 0;
    }
    if (pBuffer->m_pOwner[1] != 0)
    {
        pBuffer->m_pOwner[1]->m_pMorphVertexBuffer = 0;
    }
    m_BufferPool.ReturnOneInline(pBuffer);
}
} // namespace GameRenderer

#include <xtl.h>

struct sMorphMatrix823A1438 { __vector4 r[4]; };
extern int g_nUnknown_82DE2708;

// retail 823A1438 (PROVISIONAL name; vtable 820A4154 slot 14): copies the four vectors at +0x40 into the current frame's slot and flags it.
void cMorphBufferManager_Slot14_823A1438(char* pThis)
{
    char* pObject = *(char**)(pThis + 0x38);
    if (pObject != 0)
    {
        *(sMorphMatrix823A1438*)(pObject + g_nUnknown_82DE2708 * 0x340 + 0x10) = *(sMorphMatrix823A1438*)(pThis + 0x40);
        *(int*)(pObject + 0x6B8) |= 0x10000;
    }
}

// retail 823BEAC0: PROVISIONAL name; takes the next buffer record from the ring pool and default-initialises it.
void* cMorphBufferManager_PoolAlloc_823BEAC0(unsigned* pPool)
{
    if (pPool[2] >= pPool[1])
        return 0;
    char* p = ((char**)pPool[5])[pPool[3]];
    if (p != 0)
    {
        *(int*)(p + 0x6C) = 0;
        p[0x78] = 0;
        *(int*)(p + 0x58) = 0;
        *(int*)(p + 0x5C) = 0;
        *(int*)(p + 0x60) = 0;
        *(int*)(p + 0x64) = 0;
        *(float*)(p + 0x68) = 0.0f;
        *(int*)(p + 0x70) = 0;
        *(int*)(p + 0x74) = 0;
        p[0x79] = 0;
        p[0x7A] = 0;
    }
    ((char**)pPool[5])[pPool[3]] = 0;
    pPool[3]++;
    if (pPool[3] >= pPool[1])
        pPool[3] = 0;
    pPool[2]++;
    return p;
}
