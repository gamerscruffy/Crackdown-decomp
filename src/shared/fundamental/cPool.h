// z:\rtw\depts\prog\libraries\shared\fundamental\cPool.h (file name assumed from the class name)
// Fixed-size object pool with in-place storage (Burn: Fun_Runtime::cPoolBase<T> size 0x20, cPool<T, N> adds
// the free list and the objects). Free slots form a ring: GetOne takes from m_nGetI, ReturnOne puts back
// at m_nPutI.
// Retail instances (cExplosionEffect, 64):
//   8234E560  cPoolBase<T>::~cPoolBase (folded across all T, 77 callers); 8234EE60 its deleting destructor
//   82375DA8  cPoolBase<T>::ReturnOne
//   82375FA8  cPool<T, N>::Reset;  82375EB8 cPool<T, N> deleting destructor (vtable 8209DEB0)
//   GetOne and the constructors are inlined (82373048, 82373DD8).
#ifndef CPOOL_H
#define CPOOL_H

#include <string.h>
#include <new>

namespace Fun_Runtime
{

class cPoolParentBase
{
public:
    virtual void PoolBeingDestroyed() = 0;
};

template <class T>
class cPoolBase
{
public:
    cPoolBase(unsigned int nCapacity, void** pAvailable, unsigned char* pObjects)
        : m_nCapacity(nCapacity), m_nUsedCount(0), m_nGetI(0), m_nPutI(0),
          m_pAvailable(pAvailable), m_pObjects(pObjects), m_pOwner(0)
    {
    }

    // Vtable retail 82096EC8.
    virtual __declspec(noinline) ~cPoolBase() // retail calls it out of line (8234E560)
    {
        if (m_pOwner != 0)
        {
            m_pOwner->PoolBeingDestroyed();
            m_pOwner = 0;
        }
    }

    unsigned int RetCapacity() const { return m_nCapacity; }
    unsigned int RetUsed() const { return m_nUsedCount; }

    // Inlined into callers (retail 82373048). The slot is constructed before it is cleared from the ring.
    T* GetOne()
    {
        if (m_nUsedCount < m_nCapacity)
        {
            T* pObj = new (m_pAvailable[m_nGetI]) T;
            m_pAvailable[m_nGetI] = 0;
            if (++m_nGetI >= m_nCapacity)
            {
                m_nGetI = 0;
            }
            ++m_nUsedCount;
            return pObj;
        }
        return 0;
    }

    // GetOne without the placement new: cQList nodes are linked in raw (the old cQPool never constructed them; a node's payload may have no default constructor).
    T* GetOneRaw()
    {
        if (m_nUsedCount < m_nCapacity)
        {
            T* pObj = (T*)m_pAvailable[m_nGetI];
            m_pAvailable[m_nGetI] = 0;
            if (++m_nGetI >= m_nCapacity)
            {
                m_nGetI = 0;
            }
            ++m_nUsedCount;
            return pObj;
        }
        return 0;
    }

    // Out-of-line GetOne for pools whose retail instance is a function of its own (cFrameData: 823BE9D0).
    __declspec(noinline) T* GetOneOutOfLine() { return GetOne(); }

    // retail 82375DA8 (T = cExplosionEffect). Destroys through the virtual destructor.
    __declspec(noinline) void ReturnOne(T* pObj) // called out of line by Reset and 82373160
    {
        pObj->~T();
        m_pAvailable[m_nPutI] = pObj;
        ++m_nPutI;
        --m_nUsedCount;
        if (m_nPutI >= m_nCapacity)
        {
            m_nPutI = 0;
        }
    }

    // The same body inlined into cQList::RemoveNode / Clear (e.g. retail 8239B740, 8236AE88) instead of calling 82375DA8.
    __forceinline void ReturnOneInline(T* pObj)
    {
        pObj->~T();
        m_pAvailable[m_nPutI] = pObj;
        ++m_nPutI;
        --m_nUsedCount;
        if (m_nPutI >= m_nCapacity)
        {
            m_nPutI = 0;
        }
    }

    void SetOwner(cPoolParentBase* pOwner) { m_pOwner = pOwner; }

protected:
    unsigned int m_nCapacity;     // +0x04
    unsigned int m_nUsedCount;    // +0x08
    unsigned int m_nGetI;         // +0x0c
    unsigned int m_nPutI;         // +0x10
    void** m_pAvailable;          // +0x14
    unsigned char* m_pObjects;    // +0x18
    cPoolParentBase* m_pOwner;    // +0x1c
};

template <class T, unsigned int N>
class cPool : public cPoolBase<T>
{
public:
    __forceinline cPool() : cPoolBase<T>(N, m_dAvailable, m_dObjects)
    {
        for (unsigned int i = 0; i < N; ++i)
        {
            m_dAvailable[i] = &m_dObjects[i * sizeof(T)];
        }
    }

    virtual ~cPool() { Reset(); }

    // retail 82375FA8 (T = cExplosionEffect, N = 64). Every slot not on the free list is still in use and
    // is returned to the pool. The free list is read through m_dAvailable but the slot index through
    // m_pObjects, with a signed (pointer-difference) division.
    void Reset()
    {
        if (this->m_nUsedCount > 0)
        {
            bool abInUse[N];
            memset(abInUse, 1, sizeof(abInUse));
            for (unsigned int i = 0; i < N; ++i)
            {
                if (m_dAvailable[i] != 0)
                {
                    abInUse[(T*)m_dAvailable[i] - (T*)this->m_pObjects] = false;
                }
            }
            for (unsigned int i = 0; i < N; ++i)
            {
                if (abInUse[i])
                {
                    this->ReturnOne((T*)&m_dObjects[i * sizeof(T)]);
                }
            }
        }
    }

private:
    void* m_dAvailable[N];                                       // +0x20
    __declspec(align(16)) unsigned char m_dObjects[N * sizeof(T)]; // +0x120 for N = 64
};

} // namespace Fun_Runtime

#endif // CPOOL_H
