// z:\rtw\depts\prog\libraries\shared\fundamental\cQPool.h (path from the 2006/2007 Release builds; that
// cPoolBase/cPool live in it is assumed from the name)
// Fixed-capacity object pool. Class, member and method names and layouts are Burn's (Fun_Runtime::cPoolBase<T>
// size 0x20, cPool<T, N> = cPoolBase + m_dAvailable[N] + 16-aligned m_dObjects). Only what retail's
// cHashTable uses is defined so far. The free list is a ring: GetOne takes from m_nGetI, ReturnOne puts back
// at m_nPutI.
#ifndef CQPOOL_H
#define CQPOOL_H

namespace Fun_Runtime
{

// Burn: polymorphic owner notified when its pool goes away (cQList overrides it). Size 4 (vtable only).
class cPoolParentBase
{
public:
    cPoolParentBase() {}
    virtual void PoolBeingDestroyed() {}
};

template <class T>
class cPoolBase
{
public:
    // Retail inlines this into every pool constructor (e.g. the cHashTable constructor 823835A8):
    // the counters are cleared, then each free-list slot points at its object. m_pOwner is left alone.
    cPoolBase(unsigned int nCapacity, void** pAvailable, unsigned char* pObjects)
    {
        m_nUsedCount = 0;
        m_nGetI = 0;
        m_nPutI = 0;
        m_nCapacity = nCapacity;
        m_pAvailable = pAvailable;
        m_pObjects = pObjects;
        for (unsigned int i = 0; i < nCapacity; ++i)
        {
            m_pAvailable[i] = m_pObjects + i * sizeof(T);
        }
    }
    virtual ~cPoolBase() {}

    unsigned int RetCapacity() const { return m_nCapacity; }
    unsigned int RetUsed() const { return m_nUsedCount; }
    unsigned int RetAvailable() const { return m_nCapacity - m_nUsedCount; }

    // Inlined into cQList::AddHead (retail 82713328). Returns 0 when the pool is full; the used count
    // is bumped before the slot is checked.
    T* GetOne()
    {
        if (m_nUsedCount >= m_nCapacity)
        {
            return 0;
        }
        T* pOne = (T*)m_pAvailable[m_nGetI];
        m_pAvailable[m_nGetI] = 0;
        if (++m_nGetI >= m_nCapacity)
        {
            m_nGetI = 0;
        }
        ++m_nUsedCount;
        return pOne;
    }

    // Inlined into cQList::RemoveNode (e.g. in retail 8239B740): the slot goes back at m_nPutI.
    __forceinline void ReturnOne(T* pOne)
    {
        m_pAvailable[m_nPutI] = pOne;
        ++m_nPutI;
        --m_nUsedCount;
        if (m_nPutI >= m_nCapacity)
        {
            m_nPutI = 0;
        }
    }

    void SetOwner(cPoolParentBase* pOwner) { m_pOwner = pOwner; }

    unsigned int m_nCapacity;       // +0x04
    unsigned int m_nUsedCount;      // +0x08
    unsigned int m_nGetI;           // +0x0c
    unsigned int m_nPutI;           // +0x10
    void** m_pAvailable;            // +0x14
    unsigned char* m_pObjects;      // +0x18
    cPoolParentBase* m_pOwner;      // +0x1c
};

template <class T, unsigned int N>
class cPool : public cPoolBase<T>
{
public:
    cPool() : cPoolBase<T>(N, m_dAvailable, m_dObjects) {}
    virtual ~cPool() {}

    void* m_dAvailable[N];                                     // +0x20
    __declspec(align(16)) unsigned char m_dObjects[N * sizeof(T)]; // +0x20 + 4N, 16-aligned
};

} // namespace Fun_Runtime

#endif // CQPOOL_H
