// z:\rtw\depts\prog\libraries\shared\fundamental\cHashTable.h (path from the 2006/2007 Release builds)
// Chained hash table: 1 << Bits buckets (cQList) sharing one node pool of NumNodes entries. Names and layout
// are Burn's (Fun_Runtime::cHashTable<K, D, Bits, NumNodes, Hash, Equal>; <char*, ..., 10, 1024, cstrhash,
// cstrequal> is 0xc030 bytes there and in retail). Only what retail's cClass.cpp uses is defined so far.
#ifndef CHASHTABLE_H
#define CHASHTABLE_H

#include "cQList.h"
#include <string.h>
#include <new>

namespace Fun_Runtime
{

// 32-bit FNV-1 over the bytes of a C string (Burn's name). Inlined into every user.
struct cstrhash
{
    unsigned int operator()(const char* pString) const
    {
        unsigned int nHash = 2166136261u;
        for (const unsigned char* p = (const unsigned char*)pString; *p != 0; ++p)
        {
            nHash = (nHash * 16777619u) ^ *p;
        }
        return nHash;
    }
};

// Burn's name. strcmp is the compiler intrinsic (inlined byte loop) in retail.
struct cstrequal
{
    bool operator()(const char* a, const char* b) const { return strcmp(a, b) == 0; }
};

template <class K, class D, int Bits, unsigned int NumNodes, class Hash, class Equal>
class cHashTable
{
public:
    struct HashNode
    {
        HashNode(unsigned int nOrig, unsigned int nReduced, const K& index, const D& data)
            : nOrigHashedValue(nOrig), nReducedHashValue(nReduced), IndexValue(index), DataValue(data) {}

        unsigned int nOrigHashedValue;  // +0x00 full hash
        unsigned int nReducedHashValue; // +0x04 bucket index
        K IndexValue;                   // +0x08
        D DataValue;                    // +0x0c
    };
    typedef cQList<HashNode, 1, 0> ListType;
    typedef typename ListType::QLNode QLNode;

    // Walks the buckets in order. Burn's type name; members provisional. Only operator!= tests the node.
    class iterator
    {
    public:
        iterator(cHashTable* pTable, QLNode* pNode, unsigned int nList)
            : m_pTable(pTable), m_pNode(pNode), m_nList(nList) {}

        HashNode& operator*() const { return m_pNode->Data(); }
        HashNode* operator->() const { return &m_pNode->Data(); }
        bool operator!=(const iterator& other) const { return m_pNode != other.m_pNode; }

        __forceinline iterator& operator++()
        {
            m_pNode = m_pNode->GetTail();
            if (m_pNode == 0)
            {
                while (++m_nList < m_pTable->m_nNumLists)
                {
                    m_pNode = m_pTable->m_aLists[m_nList].GetHead();
                    if (m_pNode != 0)
                    {
                        break;
                    }
                }
            }
            return *this;
        }

    // Postfix form (retail 8239BCC8 for the GUID table: hands back the old position through a hidden pointer).
    __declspec(noinline) iterator operator++(int)
    {
        iterator old = *this;
        ++*this;
        return old;
    }

    private:
        cHashTable* m_pTable;
        QLNode* m_pNode;
        unsigned int m_nList;
    };

    // e.g. retail 823835A8 (leaf, no .pdata) for cClass's name table, `this` folded to its static.
    cHashTable()
    {
        m_nNumLists = 1 << Bits;
        m_nMask = (1 << Bits) - 1;
        for (unsigned int i = 0; i < m_nNumLists; ++i)
        {
            m_aLists[i].SetPool(&m_Pool);
        }
    }

    __declspec(noinline) iterator begin() // out of line in retail (8239B4F0 for the GUID table)
    {
        for (unsigned int i = 0; i < m_nNumLists; ++i)
        {
            QLNode* pNode = m_aLists[i].GetHead();
            if (pNode != 0)
            {
                return iterator(this, pNode, i);
            }
        }
        return iterator(this, 0, 0);
    }
    iterator end() { return iterator(this, 0, 0); }

    // e.g. retail 82383698 (cClass's name table). An existing key gets the new data; a new key goes at the
    // head of its bucket. If the pool is full the entry is silently dropped.
    __declspec(noinline) void Insert(const K& index, const D& data) // retail never inlines it (one out-of-line copy per table type)
    {
        unsigned int nHash = Hash()(index);
        unsigned int nReduced = nHash & m_nMask;
        for (QLNode* pNode = m_aLists[nReduced].GetHead(); pNode != 0; pNode = pNode->GetTail())
        {
            HashNode& node = pNode->Data();
            if (node.nOrigHashedValue == nHash && Equal()(node.IndexValue, index))
            {
                node.DataValue = data;
                return;
            }
        }
        new (m_aLists[nReduced].AddHead()) HashNode(nHash, nReduced, index, data);
    }

    // Insert's body again, for the one caller retail inlines it into (GOM::cProtoRegistrar's constructor, 82393670).
    __forceinline void InsertInline(const K& index, const D& data)
    {
        unsigned int nHash = Hash()(index);
        unsigned int nReduced = nHash & m_nMask;
        for (QLNode* pNode = m_aLists[nReduced].GetHead(); pNode != 0; pNode = pNode->GetTail())
        {
            HashNode& node = pNode->Data();
            if (node.nOrigHashedValue == nHash && Equal()(node.IndexValue, index))
            {
                node.DataValue = data;
                return;
            }
        }
        new (m_aLists[nReduced].AddHead()) HashNode(nHash, nReduced, index, data);
    }

    // e.g. retail 8239B740 (GUID-keyed) / 8239BB48 (name-keyed). Removes the entry with this key. ORIGINAL BUG: the
    // loop keeps walking from the removed node, whose links RemoveNode has cleared, so it ends there (harmless: keys
    // are unique).
    __declspec(noinline) void Erase(const K& index) // out of line in retail too (8239B740, 8239BB48)
    {
        unsigned int nHash = Hash()(index);
        unsigned int nReduced = nHash & m_nMask;
        for (QLNode* pNode = m_aLists[nReduced].GetHead(); pNode != 0; pNode = pNode->GetTail())
        {
            if (pNode->Data().nOrigHashedValue == nHash && Equal()(pNode->Data().IndexValue, index))
            {
                m_aLists[nReduced].RemoveNode(pNode);
            }
        }
    }

    // Burn's find(unsigned int): the data of the first entry with this full hash value, whatever its key (inlined in
    // retail's spawn code 823926E0). 0 if there is none.
    D* find(unsigned int nHash)
    {
        for (QLNode* pNode = m_aLists[nHash & m_nMask].GetHead(); pNode != 0; pNode = pNode->GetTail())
        {
            if (pNode->Data().nOrigHashedValue == nHash)
            {
                return &pNode->Data().DataValue;
            }
        }
        return 0;
    }

    // Inlined (cClass::RetClass(const char*)). 0 if the key is absent.
    __forceinline D* find(const K& index)
    {
        unsigned int nHash = Hash()(index);
        for (QLNode* pNode = m_aLists[nHash & m_nMask].GetHead(); pNode != 0; pNode = pNode->GetTail())
        {
            if (pNode->Data().nOrigHashedValue == nHash && Equal()(pNode->Data().IndexValue, index))
            {
                return &pNode->Data().DataValue;
            }
        }
        return 0;
    }

    cPool<QLNode, NumNodes> m_Pool;     // +0x0000
    ListType m_aLists[1 << Bits];       // +0x7020 for <.., 10, 1024, ..>
    unsigned int m_nNumLists;           // +0xc020
    unsigned int m_nMask;               // +0xc024
};

} // namespace Fun_Runtime

#endif // CHASHTABLE_H
