// Z:\RTW\Depts\Prog\Libraries\Shared\Script/cSmallBlockAllocator.h (non-template members, shared by all instances)
#include "script/cSmallBlockAllocator.h"

void* cSmallBlockAllocator::Allocate(unsigned int nSize) // retail 82140960
{
    m_nLiveBlocks++;
    void* pBlock = m_pFreeList;
    if (pBlock != 0 && nSize <= m_nBlockSize)
    {
        m_pFreeList = *(void**)pBlock;
        return pBlock;
    }
    return Fun_Runtime::FunMalloc(nSize, 0, m_MemType, false, Fun_Runtime::eMemCtorType_None,
                                  "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Script/cSmallBlockAllocator.h", 0x5B);
}

void cSmallBlockAllocator::Free(void* pBlock) // retail 821409C0
{
    if (pBlock < m_pPool || pBlock >= m_pPool + m_nPoolBytes)
    {
        if (pBlock != 0)
        {
            Fun_Runtime::cMemoryBlock block(pBlock, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    else
    {
        *(void**)pBlock = m_pFreeList;
        m_pFreeList = pBlock;
    }
    m_nLiveBlocks--;
}

// retail 821E37B0: allocates the pool and threads every block onto the free list.
void cSmallBlockAllocator::Init()
{
    m_pPool = static_cast<char*>(Fun_Runtime::AllocateNormalForced(m_nPoolBytes, 16, m_MemType));
    char* pBlock = m_pPool;
    for (unsigned int i = 0; i < m_nBlockCount - 1; ++i)
    {
        *reinterpret_cast<char**>(pBlock) = pBlock + m_nBlockSize;
        pBlock += m_nBlockSize;
    }
    *reinterpret_cast<char**>(pBlock) = 0;
    m_pFreeList = m_pPool;
}
