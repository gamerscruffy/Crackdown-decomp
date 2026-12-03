// z:\rtw\depts\prog\libraries\shared\fundamental\cQList.h (path from every build, retail included)
// Doubly-linked list whose nodes come from a cPool. Names and layouts are Burn's
// (Fun_Runtime::cQList<T, 1, 0> size 0x14, cQNode<T> = two links + the data). In a node, m_pHead links
// towards the list head (previous) and m_pTail towards the tail (next). Only what retail's cHashTable uses
// is defined so far.
#ifndef CQLIST_H
#define CQLIST_H

#include "cQPool.h"

namespace Fun_Runtime
{

template <class T>
class cQNode
{
public:
    cQNode* GetHead() { return m_pHead; }
    cQNode* GetTail() { return m_pTail; }
    T& Data() { return TheData; }
    const T& Data() const { return TheData; }

    cQNode* m_pHead;    // +0x00 previous
    cQNode* m_pTail;    // +0x04 next
    T TheData;          // +0x08
};

// The two trailing template parameters are Burn's; their meaning is unknown (every retail use seen is <T, 1, 0>).
template <class T, int A = 1, int B = 0>
class cQList : public cPoolParentBase
{
public:
    typedef cQNode<T> QLNode;
    typedef cPoolBase<QLNode> PoolType;

    // Inlined into the cHashTable constructor (retail 823835A8, vtable 820A1900).
    cQList() : m_pPool(0), m_pHead(0), m_pTail(0), m_Count(0) {}
    ~cQList() {}

    virtual void PoolBeingDestroyed() { m_pPool = 0; } // body not yet checked against retail

    QLNode* GetHead() { return m_pHead; }
    QLNode* GetTail() { return m_pTail; }
    unsigned int GetCount() const { return m_Count; }

    // Inlined into the cHashTable constructor: the pool learns its owner (the last list wins).
    void SetPool(PoolType* pPool)
    {
        m_pPool = pPool;
        pPool->SetOwner(this);
    }

    // Inlined into AddHead.
    void LinkNodeHead(QLNode* pNode)
    {
        if (m_pHead == 0)
        {
            m_pHead = pNode;
            pNode->m_pHead = 0;
            m_pHead->m_pTail = 0;
            m_pTail = m_pHead;
        }
        else
        {
            pNode->m_pHead = 0;
            pNode->m_pTail = m_pHead;
            m_pHead->m_pHead = pNode;
            m_pHead = pNode;
        }
        ++m_Count;
    }

    // retail 82713328 (leaf, no .pdata; one body shared by every instantiation with a 0x18-byte node).
    // Returns 0 when the pool is full.
    T* AddHead()
    {
        QLNode* pNode = m_pPool->GetOneRaw();
        if (pNode == 0)
        {
            return 0;
        }
        LinkNodeHead(pNode);
        return &pNode->TheData;
    }

    // retail 8246DEF8 (leaf, one body per node size): appends at the tail. Returns 0 when the pool is full.
    __declspec(noinline) T* AddTail()
    {
        QLNode* pNode = m_pPool->GetOneRaw();
        if (pNode == 0)
        {
            return 0;
        }
        if (m_pTail == 0)
        {
            m_pTail = pNode;
            pNode->m_pHead = 0;
            m_pTail->m_pTail = 0;
            m_pHead = m_pTail;
        }
        else
        {
            pNode->m_pHead = m_pTail;
            pNode->m_pTail = 0;
            m_pTail->m_pTail = pNode;
            m_pTail = pNode;
        }
        ++m_Count;
        return &pNode->TheData;
    }

    // retail 8236AE88 (leaf): gives every node back to the pool and empties the list.
    __declspec(noinline) void Clear()
    {
        QLNode* pNode = m_pHead;
        while (pNode != 0)
        {
            QLNode* pNext = pNode->m_pTail;
            m_pPool->ReturnOneInline(pNode);
            pNode = pNext;
        }
        m_Count = 0;
        m_pTail = 0;
        m_pHead = 0;
    }

    // Inlined into cHashTable::Erase (retail 8239B740): unlinks the node and gives it back to the pool.
    __forceinline void RemoveNode(QLNode* pNode)
    {
        if (m_pTail == pNode)
        {
            m_pTail = pNode->m_pHead;
        }
        if (m_pHead == pNode)
        {
            m_pHead = pNode->m_pTail;
        }
        if (pNode->m_pHead != 0)
        {
            pNode->m_pHead->m_pTail = pNode->m_pTail;
        }
        if (pNode->m_pTail != 0)
        {
            pNode->m_pTail->m_pHead = pNode->m_pHead;
        }
        pNode->m_pTail = 0;
        pNode->m_pHead = 0;
        --m_Count;
        m_pPool->ReturnOneInline(pNode);
    }

    PoolType* m_pPool;      // +0x04
    QLNode* m_pHead;        // +0x08
    QLNode* m_pTail;        // +0x0c
    unsigned int m_Count;   // +0x10
};

} // namespace Fun_Runtime

#endif // CQLIST_H
