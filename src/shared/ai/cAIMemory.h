// z:\rtw\depts\prog\libraries\shared\ai\cAIMemory.h (path from the 2007 Release build's assert string; casing as
// there). What a cAiPlayer remembers about other entities: bounded lists of timestamped records keyed by a safe
// pointer to the entity. All class/member names are PROVISIONAL (retail has no strings for them); the shapes come
// from the record vtables 8207C0C8 / 8207C0D4 and the list members cAiPlayer +0xBA0..+0xC04 (0x14 bytes each).
#ifndef CAIMEMORY_H
#define CAIMEMORY_H

#include <xtl.h>
#include <list>
#include "fundamental/Memory.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "gamemanager/cGameManager.h"

// PROVISIONAL name, 0x18 bytes, vtable 8207C0C8: one remembered entity and when it was last seen.
// No virtual destructor (the vtable has only these three slots).
class cAIMemoryRecord
{
public:
    // retail 8213F8F8 (no .pdata; called out of line by some users, inlined by others).
    cAIMemoryRecord(cGameBase* pEntity) : m_pEntity(pEntity), m_fTime(cGameManager::ms_fGameTimerSecs) {}

    // retail 82173E70 (no .pdata): still valid if the entity lives and the record is at most fMaxAge old.
    virtual bool IsCurrent(float fMaxAge) const
    {
        return m_pEntity.m_pPtr != 0 && cGameManager::ms_fGameTimerSecs - m_fTime <= fMaxAge;
    }
    // retail 82173EA8 (no .pdata).
    virtual bool IsSameEntity(const cAIMemoryRecord& other) const { return m_pEntity.m_pPtr == other.m_pEntity.m_pPtr; }
    // retail 82173EC8 (no .pdata): a newer record of the same entity.
    virtual void Refresh(const cAIMemoryRecord& other) { m_fTime = other.m_fTime; }

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x04 (target pointer at +0x10 is the list key)
    float m_fTime;                                           // +0x14 cGameManager::ms_fGameTimerSecs when recorded
};

// PROVISIONAL names. Retail has two Remember instantiations besides the damage one, over two 0x18-byte record classes
// whose vtables fold into cAIMemoryRecord's: characters and corpses (8217A688, ctor 8213F8F8 out of line) and threat
// objects and inoperable vehicles (8217AAE0, ctor inlined).
class cAIEntityRecord : public cAIMemoryRecord
{
public:
    __declspec(noinline) cAIEntityRecord(cGameBase* pEntity) : cAIMemoryRecord(pEntity) {}
};

// PROVISIONAL name, 0x1C bytes, vtable 8207C0D4 (slots 0-2 inherited, slot 3 new): accumulated damage.
class cAIDamageRecord : public cAIEntityRecord
{
public:
    cAIDamageRecord(cGameBase* pEntity, float fDamage) : cAIEntityRecord(pEntity), m_fDamage(fDamage) {}

    // retail 82173ED8 (no .pdata).
    virtual void Refresh(const cAIDamageRecord& other)
    {
        m_fTime = other.m_fTime;
        m_fDamage += other.m_fDamage;
    }

    float m_fDamage; // +0x18
};

class cAIObjectRecord : public cAIMemoryRecord
{
public:
    __forceinline cAIObjectRecord(cGameBase* pEntity) : cAIMemoryRecord(pEntity) {}
};

// PROVISIONAL name, 0x14 bytes: an std::list of records (allocator proxy, _Myhead, _Mysize) holding at most
// m_nMaxEntries, most recently refreshed at the back. Members stay out of line in retail.
template <class T>
class cAIMemory
{
public:
    typedef std::list<T, Fun_Runtime::cAllocator<T, eMem_AI> > tList;

    // retail 8217A878 (shared by every instantiation): drops records that are no longer current.
    __declspec(noinline) void Forget()
    {
        for (typename tList::iterator it = m_List.begin(); it != m_List.end();)
        {
            if (!it->IsCurrent(m_fMaxAge))
            {
                it = m_List.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // retail 8217AA80 (cAIDamageRecord): the record of pEntity, or 0.
    __declspec(noinline) const T* Find(const Fun_Runtime::cSafeDeletable* pEntity) const
    {
        for (typename tList::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
        {
            if (it->m_pEntity.m_pPtr == pEntity)
            {
                return &*it;
            }
        }
        return 0;
    }

    // Find's inlined form (retail 8214BFF0, 8214C140).
    __forceinline const T* FindInline(const Fun_Runtime::cSafeDeletable* pEntity) const
    {
        for (typename tList::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
        {
            if (it->m_pEntity.m_pPtr == pEntity)
            {
                return &*it;
            }
        }
        return 0;
    }

    void SetParams(unsigned nMaxEntries, float fMaxAge)
    {
        m_nMaxEntries = nMaxEntries;
        m_fMaxAge = fMaxAge;
    }

    // retail 8217AAE0 (cAIMemoryRecord), 8217A930 (cAIDamageRecord): refreshes the entity's record and moves it to
    // the back, or appends a copy (dropping the oldest when full).
    __declspec(noinline) void Remember(const T& record)
    {
        for (typename tList::iterator it = m_List.begin(); it != m_List.end(); ++it)
        {
            if (it->m_pEntity.m_pPtr == record.m_pEntity.m_pPtr)
            {
                it->Refresh(record);
                m_List.splice(m_List.end(), m_List, it);
                return;
            }
        }
        if (m_List.size() >= m_nMaxEntries)
        {
            m_List.erase(m_List.begin());
        }
        m_List.push_back(record);
    }

    // retail 82173EF8 (cAIMemory<cAIDamageRecord>, out of line, called from cAiPlayer's dtor 8214ACE8): the list
    // destructor, i.e. erase the records (821751B0, called twice), free the head node and clear _Myhead (+4).
    __declspec(noinline) void DestroyList()
    {
        m_List.clear();
        m_List.clear(); // ORIGINAL BUG: the erase helper (821751B0) runs a second time on the already empty list
        m_List.~tList();
    }

    tList m_List;           // +0x00
    unsigned m_nMaxEntries; // +0x0C
    float m_fMaxAge;        // +0x10
};

#endif // CAIMEMORY_H
