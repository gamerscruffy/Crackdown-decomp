// Z:\RTW\Depts\Prog\Libraries\Shared\Script/cSmallBlockAllocator.h (path from the assert string at retail 82075DE8)
// Fixed-size block pool. One instance per pooled type (12 retail users of Init 821E37B0, e.g. the AI event pool
// 82BACF90). The pool memory is one block; freed blocks form a singly linked free list through their first word.
// Allocate/Free/Init are shared by every instance; member names are PROVISIONAL (layout from retail code).
#ifndef SCRIPT_CSMALLBLOCKALLOCATOR_H
#define SCRIPT_CSMALLBLOCKALLOCATOR_H

#include "fundamental/Memory.h"

class cSmallBlockAllocator
{
public:
    __declspec(noinline) void* Allocate(unsigned int nSize); // retail 82140960 (retail callers seen call it out of line): pops the free list, else falls back to FunMalloc (line 0x5B)
    __declspec(noinline) void Free(void* pBlock); // retail 821409C0 (retail callers never inline it): pushes onto the free list, else cMemoryBlock::Deallocate
    // PROVISIONAL name. Inline variant seen in cTeam::RemoveEntity 8216D500, RemoveEnemy 8216EEE0 and
    // AddEnemyWithPosition 8216EA30: the same free-list pop as Allocate, but the fallback is an inlined
    // AllocateNormalForced (16-byte aligned) instead of FunMalloc with the file/line.
    __forceinline void* AllocateInline(unsigned int nSize)
    {
        m_nLiveBlocks++;
        if (m_pFreeList != 0 && nSize <= m_nBlockSize)
        {
            void* pBlock = m_pFreeList;
            m_pFreeList = *(void**)m_pFreeList;
            return pBlock;
        }
        return Fun_Runtime::AllocateNormalForced(nSize, 16, m_MemType);
    }
    void Init();                        // retail 821E37B0 (not decompiled yet): allocates the pool, threads the free list

    char* m_pPool;                 // +0x00 pool memory
    void* m_pFreeList;             // +0x04 head of the free list
    eMemType m_MemType;            // +0x08 memory type of the pool and of the fallback allocation
    unsigned int m_nPoolBytes;     // +0x0C
    unsigned int m_nBlockSize;     // +0x10
    unsigned int m_nBlockCount;    // +0x14
    unsigned int m_nLiveBlocks;    // +0x18 incremented by Allocate, decremented by Free
};

#endif // SCRIPT_CSMALLBLOCKALLOCATOR_H
