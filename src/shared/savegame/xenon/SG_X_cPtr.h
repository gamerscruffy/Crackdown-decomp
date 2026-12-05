// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cPtr.h
// Reference-counting pointer of the save game library (8 bytes: vtable 820ACE24 for every T after identical-COMDAT
// folding, then the object). Release's body is retail 8245B9B8, shared by every instantiation (172 callers).
// PROVISIONAL names: cPtrTarget, Release. Only what the save game code written so far uses is modelled.
#ifndef SG_X_CPTR_H
#define SG_X_CPTR_H

namespace SaveGame
{

// Base of everything a cPtr points at: vtable, then the reference count.
class cPtrTarget
{
public:
    cPtrTarget() : m_nRefCount(0) {}
    virtual ~cPtrTarget() {}

    unsigned int m_nRefCount; // +0x04
};

template <class T>
class cPtr
{
public:
    cPtr() : m_pObject(0) {}
    explicit cPtr(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->m_nRefCount++;
    }
    cPtr(const cPtr& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->m_nRefCount++;
    }
    virtual ~cPtr() { Release(); }

    // Retail 82459B70 (folded across instantiations).
    cPtr& operator=(const cPtr& other)
    {
        Release();
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->m_nRefCount++;
        return *this;
    }

    cPtr& operator=(T* pObject)
    {
        Release();
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->m_nRefCount++;
        return *this;
    }

    T* operator->() const { return m_pObject; }
    bool operator==(const cPtr& other) const { return m_pObject == other.m_pObject; }

    // Drops this pointer's reference; deletes the object when it was the last one.
    void Release()
    {
        if (m_pObject)
        {
            m_pObject->m_nRefCount--;
            if (m_pObject->m_nRefCount == 0)
            {
                delete m_pObject;
                m_pObject = 0;
            }
        }
    }

    T* m_pObject; // +0x04
};

} // namespace SaveGame

#endif // SG_X_CPTR_H
