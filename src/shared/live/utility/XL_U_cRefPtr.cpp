// Reference-counted pointer helpers (PROVISIONAL file and type names; the original class is unidentified).
// The pointer object holds the target at +4; the target has a virtual destructor, a strong count at +4
// and a weak count at +8.

#include "fundamental/Memory.h"
#include "fundamental/cRandGen.h"
#include <new>
#include <string.h>

class cRefTarget // PROVISIONAL name
{
public:
    virtual ~cRefTarget();
    int m_nRefs;     // +0x04
    int m_nWeakRefs; // +0x08
};

struct sRefPtr // PROVISIONAL name
{
    void* m_pUnknown00;
    cRefTarget* m_pTarget; // +0x04
};

// retail 8245B9B8: PROVISIONAL name; drops a strong reference
void RefPtr_Release_8245B9B8(sRefPtr* pThis)
{
    if (pThis->m_pTarget)
    {
        if (--pThis->m_pTarget->m_nRefs == 0)
        {
            if (pThis->m_pTarget)
            {
                delete pThis->m_pTarget;
                pThis->m_pTarget = 0;
            }
            pThis->m_pTarget = 0;
        }
    }
}

// retail 8245B938: PROVISIONAL name; drops a weak reference
void RefPtr_ReleaseWeak_8245B938(sRefPtr* pThis)
{
    if (pThis->m_pTarget)
    {
        if (--pThis->m_pTarget->m_nWeakRefs == 0)
        {
            if (pThis->m_pTarget)
            {
                delete pThis->m_pTarget;
                pThis->m_pTarget = 0;
            }
            pThis->m_pTarget = 0;
        }
    }
}

// retail 82459A38: PROVISIONAL name; weak-reference assignment
sRefPtr* RefPtr_AssignWeak_82459A38(sRefPtr* pThis, const sRefPtr* pOther)
{
    RefPtr_ReleaseWeak_8245B938(pThis);
    cRefTarget* pTarget = pOther->m_pTarget;
    if (pTarget)
    {
        pThis->m_pTarget = pTarget;
        pTarget->m_nWeakRefs++;
    }
    else
    {
        pThis->m_pTarget = 0;
    }
    return pThis;
}

// Variant for targets whose count lives in a virtual base (vfptr at +0, vbtable pointer at +4).
class cRefBase // PROVISIONAL name
{
public:
    virtual ~cRefBase();
    int m_nRefs; // +0x04 of the base
};

class cSharedRefTarget : public virtual cRefBase // PROVISIONAL name
{
public:
    virtual void Unknown00();
};

struct sSharedRefPtr // PROVISIONAL name
{
    void* m_pUnknown00;
    cSharedRefTarget* m_pTarget; // +0x04
};

// retail 8245B890: PROVISIONAL name; drops a reference held in the virtual base
void SharedRefPtr_Release_8245B890(sSharedRefPtr* pThis)
{
    if (pThis->m_pTarget)
    {
        if (--pThis->m_pTarget->m_nRefs == 0)
        {
            if (pThis->m_pTarget)
            {
                delete static_cast<cRefBase*>(pThis->m_pTarget);
                pThis->m_pTarget = 0;
            }
            pThis->m_pTarget = 0;
        }
    }
}

// retail 82458E90: PROVISIONAL name; assignment for the variant above
sSharedRefPtr* SharedRefPtr_Assign_82458E90(sSharedRefPtr* pThis, const sSharedRefPtr* pOther)
{
    SharedRefPtr_Release_8245B890(pThis);
    cSharedRefTarget* pTarget = pOther->m_pTarget;
    if (pTarget)
    {
        pThis->m_pTarget = pTarget;
        pTarget->m_nRefs++;
    }
    else
    {
        pThis->m_pTarget = 0;
    }
    return pThis;
}

struct sUnknown8242BAB0 // PROVISIONAL name
{
    __int64 m_nUnknown00;
    sRefPtr m_Unknown08;
    int m_nUnknown10;
    sSharedRefPtr m_Unknown14;
    bool m_bUnknown1C;
};

// retail 8242BAB0: PROVISIONAL name; assignment of a statistics record
sUnknown8242BAB0* Assign_8242BAB0(sUnknown8242BAB0* pThis, const sUnknown8242BAB0* pOther)
{
    pThis->m_nUnknown00 = pOther->m_nUnknown00;
    RefPtr_AssignWeak_82459A38(&pThis->m_Unknown08, &pOther->m_Unknown08);
    pThis->m_nUnknown10 = pOther->m_nUnknown10;
    SharedRefPtr_Assign_82458E90(&pThis->m_Unknown14, &pOther->m_Unknown14);
    pThis->m_bUnknown1C = pOther->m_bUnknown1C;
    return pThis;
}

extern char Vtbl_820E5958[];
extern void VectorTidy_8267E1E0(void* pThis);
extern void ContainerClear_8245A0A8(void* pContainer);

// retail 82459D38: PROVISIONAL name; deleting destructor (vector at +8)
char* DeletingDtor_82459D38(char* pThis, unsigned flags)
{
    VectorTidy_8267E1E0(pThis + 8);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8245A038: PROVISIONAL name; deleting destructor (container at +4)
char* DeletingDtor_8245A038(char* pThis, unsigned flags)
{
    ContainerClear_8245A0A8(pThis + 4);
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 824586A8: PROVISIONAL name; fills a range of strong references
void RefPtr_Fill_824586A8(sRefPtr* pFirst, sRefPtr* pLast, const sRefPtr* pValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        RefPtr_Release_8245B9B8(pFirst);
        cRefTarget* pTarget = pValue->m_pTarget;
        if (pTarget)
        {
            pFirst->m_pTarget = pTarget;
            pTarget->m_nRefs++;
        }
        else
        {
            pFirst->m_pTarget = 0;
        }
    }
}

// retail 82458370: PROVISIONAL name; fills a range of weak references
void RefPtr_FillWeak_82458370(sRefPtr* pFirst, sRefPtr* pLast, const sRefPtr* pValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        RefPtr_AssignWeak_82459A38(pFirst, pValue);
    }
}

// retail 82458638: PROVISIONAL name; fills a range of the virtual-base variant
void SharedRefPtr_Fill_82458638(sSharedRefPtr* pFirst, sSharedRefPtr* pLast, const sSharedRefPtr* pValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        SharedRefPtr_Assign_82458E90(pFirst, pValue);
    }
}

// retail 82459FC0: PROVISIONAL name; deleting destructor of an object holding a cRandGen at +4
char* DeletingDtor_82459FC0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    ((cRandGen*)(pThis + 4))->~cRandGen();
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// PROVISIONAL name: points a weak reference at a new target
sRefPtr* RefPtr_SetWeak_82458F00(sRefPtr* pThis, cRefTarget* pTarget)
{
    RefPtr_ReleaseWeak_8245B938(pThis);
    pThis->m_pTarget = pTarget;
    if (pTarget)
        ++pTarget->m_nWeakRefs;
    return pThis;
}

static __forceinline void FreeRefNode(void* p)
{
    Fun_Runtime::cMemoryBlock block(p, (Fun_Runtime::eMemCtorType)0);
    block.Deallocate();
}

// PROVISIONAL names: the reference holders stored as std::map values; only their destructors are seen here.
class cRefValue
{
public:
    virtual __forceinline ~cRefValue() { RefPtr_Release_8245B9B8((sRefPtr*)this); }
    cRefTarget* m_pTarget;
};

class cWeakRefValue
{
public:
    virtual __forceinline ~cWeakRefValue() { RefPtr_ReleaseWeak_8245B938((sRefPtr*)this); }
    cRefTarget* m_pTarget;
};

struct sTreeNode_8244DEF8
{
    sTreeNode_8244DEF8* m_pLeft;
    sTreeNode_8244DEF8* m_pParent;
    sTreeNode_8244DEF8* m_pRight;
    int m_nKey;           // +0x0C
    cRefValue m_Value;
    char m_nColor;
    bool m_bIsNil;    // +0x19
};

// PROVISIONAL name: std::map subtree erase
void RefTree_Erase_8244DEF8(void* pTree, sTreeNode_8244DEF8* pRoot)
{
    for (sTreeNode_8244DEF8* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        RefTree_Erase_8244DEF8(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        pRoot->m_Value.~cRefValue();
        if (pRoot)
            FreeRefNode(pRoot);
    }
}

struct sTreeNode_8244FF90
{
    sTreeNode_8244FF90* m_pLeft;
    sTreeNode_8244FF90* m_pParent;
    sTreeNode_8244FF90* m_pRight;
    int m_Key[3];           // +0x0C
    cRefValue m_Value;
    char m_nColor;
    bool m_bIsNil;    // +0x21
};

// PROVISIONAL name: std::map subtree erase
void RefTree_Erase_8244FF90(void* pTree, sTreeNode_8244FF90* pRoot)
{
    for (sTreeNode_8244FF90* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        RefTree_Erase_8244FF90(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        pRoot->m_Value.~cRefValue();
        if (pRoot)
            FreeRefNode(pRoot);
    }
}

struct sTreeNode_824501A8
{
    sTreeNode_824501A8* m_pLeft;
    sTreeNode_824501A8* m_pParent;
    sTreeNode_824501A8* m_pRight;
    char m_Key[0x4C];           // +0x0C
    cWeakRefValue m_Value;
    char m_nColor;
    bool m_bIsNil;    // +0x61
};

// PROVISIONAL name: std::map subtree erase
void RefTree_Erase_824501A8(void* pTree, sTreeNode_824501A8* pRoot)
{
    for (sTreeNode_824501A8* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        RefTree_Erase_824501A8(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        pRoot->m_Value.~cWeakRefValue();
        if (pRoot)
            FreeRefNode(pRoot);
    }
}

struct sRefListNode // PROVISIONAL name
{
    sRefListNode* m_pNext;
    sRefListNode* m_pPrev;
    int m_Key[2];      // +0x08
    cRefValue m_Value; // +0x10
};

struct sRefList // PROVISIONAL name: std::list
{
    int m_nUnknown00;
    sRefListNode* m_pHead;
    int m_nSize;
};

struct sRefListIterator
{
    sRefListIterator(sRefListNode* pNode) : m_pNode(pNode) {}
    sRefListNode* m_pNode;
};

// PROVISIONAL name: std::list clear and head release
void RefList_Destroy_824474C0(sRefList* pThis)
{
    sRefListNode* pNode = pThis->m_pHead->m_pNext;
    pThis->m_pHead->m_pNext = pThis->m_pHead;
    pThis->m_pHead->m_pPrev = pThis->m_pHead;
    pThis->m_nSize = 0;
    while (pNode != pThis->m_pHead)
    {
        sRefListNode* pNext = pNode->m_pNext;
        pNode->m_Value.~cRefValue();
        FreeRefNode(pNode);
        pNode = pNext;
    }
    if (pThis->m_pHead)
        FreeRefNode(pThis->m_pHead);
    pThis->m_pHead = 0;
}

// PROVISIONAL name: std::list erase
sRefListIterator RefList_Erase_82447568(sRefList* pThis, const sRefListIterator& where)
{
    sRefListNode* pNode = where.m_pNode;
    sRefListNode* pNext = pNode->m_pNext;
    if (pNode != pThis->m_pHead)
    {
        pNode->m_pPrev->m_pNext = pNode->m_pNext;
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
        pNode->m_Value.~cRefValue();
        FreeRefNode(pNode);
        --pThis->m_nSize;
    }
    return sRefListIterator(pNext);
}

// PROVISIONAL name: destroys a range of 0xD4-byte records whose destructor lives in a virtual base
class cRangeRecord : public virtual cRefBase // PROVISIONAL name
{
public:
    __forceinline cRangeRecord(const cRangeRecord& other)
        : m_b4(other.m_b4), m_b5(other.m_b5)
    {
        memcpy(m_Data, other.m_Data, sizeof(m_Data));
        m_bCA = other.m_bCA;
    }
    __forceinline cRangeRecord& operator=(const cRangeRecord& other)
    {
        m_b4 = other.m_b4;
        m_b5 = other.m_b5;
        memcpy(m_Data, other.m_Data, sizeof(m_Data));
        m_bCA = other.m_bCA;
        return *this;
    }
    bool m_b4;          // +0x04
    bool m_b5;          // +0x05
    char m_Data[0xC4];  // +0x06
    bool m_bCA;         // +0xCA
};


// PROVISIONAL name: copy-constructs one record in place
cRangeRecord* RangeRecord_Construct_82456F58(cRangeRecord* pDest, const cRangeRecord& src)
{
    return new (pDest) cRangeRecord(src);
}

// PROVISIONAL name: uninitialized_fill_n
cRangeRecord* RangeRecords_FillN_824518C8(void* pThis, cRangeRecord* pDest, unsigned int nCount, const cRangeRecord& src)
{
    cRangeRecord* pEnd = pDest + nCount;
    for (; nCount; --nCount, ++pDest)
        new (pDest) cRangeRecord(src);
    return pEnd;
}

struct sPairIterator // PROVISIONAL name
{
    sPairIterator() {}
    sPairIterator(const sPairIterator& o) : m_n0(o.m_n0), m_n4(o.m_n4) {}
    int m_n0;
    int m_n4;
};

extern sPairIterator* sub_82453F80(sPairIterator* pThis, int nOffset);

// PROVISIONAL name: iterator operator+
sPairIterator PairIterator_Add_82451238(const sPairIterator& it, int nOffset)
{
    sPairIterator temp;
    temp.m_n0 = it.m_n0;
    temp.m_n4 = it.m_n4;
    return *sub_82453F80(&temp, nOffset);
}

extern void CallVirt0Range(int a, unsigned* b, unsigned* e); // retail 82452E40

struct sWeakRefVector // PROVISIONAL name: std::vector<cWeakRefValue>
{
    int m_nUnknown00;
    sRefPtr* m_pFirst;
    sRefPtr* m_pLast;
};

struct sWeakRefIterator
{
    sWeakRefIterator(sRefPtr* p) : m_p(p) {}
    sRefPtr* m_p;
};

// PROVISIONAL name: vector erase(first, last)
sWeakRefIterator WeakRefVector_Erase_8244E458(sWeakRefVector* pThis, sRefPtr* pFirst, sRefPtr* pLast)
{
    if (pFirst != pLast)
    {
        sRefPtr* pDest = pFirst;
        for (sRefPtr* pSrc = pLast; pSrc != pThis->m_pLast; ++pSrc, ++pDest)
        {
            RefPtr_ReleaseWeak_8245B938(pDest);
            cRefTarget* pTarget = pSrc->m_pTarget;
            if (pTarget)
            {
                pDest->m_pTarget = pTarget;
                pTarget->m_nWeakRefs++;
            }
            else
            {
                pDest->m_pTarget = 0;
            }
        }
        CallVirt0Range((int)pThis, (unsigned*)pDest, (unsigned*)pThis->m_pLast);
        pThis->m_pLast = pDest;
    }
    return sWeakRefIterator(pFirst);
}

// PROVISIONAL names: std::copy, std::fill and std::uninitialized_copy over the 0xD4 records
cRangeRecord* RangeRecords_Copy_82458118(cRangeRecord* pFirst, cRangeRecord* pLast, cRangeRecord* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

void RangeRecords_Fill_82458558(cRangeRecord* pFirst, cRangeRecord* pLast, const cRangeRecord& value)
{
    for (; pFirst != pLast; ++pFirst)
        *pFirst = value;
}

cRangeRecord* RangeRecords_UninitializedCopy_8245ACD8(cRangeRecord* pFirst, cRangeRecord* pLast, cRangeRecord* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) cRangeRecord(*pFirst);
    return pDest;
}

struct sNode_82457088
{
    sNode_82457088* m_pLeft;
    sNode_82457088* m_pParent;
    sNode_82457088* m_pRight;
    int m_Key[3];       // +0x0C
    cRefValue m_Value;  // +0x18
    int m_Unknown20[2]; // +0x20
    char m_nColor;
    bool m_bIsNil;      // +0x29
};

// PROVISIONAL name: std::map subtree erase
void RefTree_Erase_82457088(void* pTree, sNode_82457088* pRoot)
{
    for (sNode_82457088* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        RefTree_Erase_82457088(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        pRoot->m_Value.~cRefValue();
        if (pRoot)
            FreeRefNode(pRoot);
    }
}

// PROVISIONAL name: same layout as XL_cPeerAddress
class cPeerValue
{
public:
    virtual __forceinline ~cPeerValue()
    {
        if (m_bValid)
            m_bValid = false;
    }
    bool m_bValid;        // +0x04
    char m_Data[0x38 - 5];
};

struct sPeerVector // PROVISIONAL name
{
    int m_nUnknown00;
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
};

struct sPeerEntry // PROVISIONAL name
{
    cPeerValue m_Peer;
    sPeerVector m_List; // +0x38
};

struct sNode_8245AC18
{
    sNode_8245AC18* m_pLeft;
    sNode_8245AC18* m_pParent;
    sNode_8245AC18* m_pRight;
    sPeerEntry m_Value; // +0x0C
    char m_nColor;
    bool m_bIsNil;      // +0x59
};

// PROVISIONAL name: std::map subtree erase
void PeerTree_Erase_8245AC18(void* pTree, sNode_8245AC18* pRoot)
{
    for (sNode_8245AC18* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)
    {
        PeerTree_Erase_8245AC18(pTree, pNode->m_pRight);
        pNode = pNode->m_pLeft;
        sPeerVector& list = pRoot->m_Value.m_List;
        if (list.m_pFirst)
            FreeRefNode(list.m_pFirst);
        list.m_pFirst = 0;
        list.m_pLast = 0;
        list.m_pEnd = 0;
        pRoot->m_Value.m_Peer.~cPeerValue();
        if (pRoot)
            FreeRefNode(pRoot);
    }
}

extern sPairIterator PairIterator_CopyRefs_8245AD90(sPairIterator first, sPairIterator last, sPairIterator dest, char tag, char tag2);
extern sPairIterator PairIterator_CopyRefsBackward_8245AEB0(sPairIterator first, sPairIterator last, sPairIterator dest, char tag, char tag2);

// PROVISIONAL names: std algorithm dispatch thunks over 8-byte iterators
sPairIterator PairIterator_Copy_82458188(const sPairIterator& first, const sPairIterator& last, const sPairIterator& dest)
{
    char tag = 0;
    return PairIterator_CopyRefs_8245AD90(first, last, dest, tag, tag);
}

sPairIterator PairIterator_Copy_82458210(const sPairIterator& first, const sPairIterator& last, const sPairIterator& dest)
{
    char tag = 0;
    return PairIterator_CopyRefsBackward_8245AEB0(first, last, dest, tag, tag);
}

extern char sub_827407D0(sPairIterator* pFirst, sPairIterator* pLast); // iterator inequality
extern char* sub_82450D60(sPairIterator* pIterator);                   // iterator dereference (0x20-byte elements)

// Copies one 0x20-byte element: 8 raw bytes, a weak ref at +8, a ref-counted pointer at +0xC, a word at +0x10, a shared
// ref at +0x14, a virtual-base ref-counted pointer at +0x18 and a flag byte at +0x1C.
static void CopyRefElement(char* pDst, char* pSrc)
{
    *(long long*)pDst = *(long long*)pSrc;
    RefPtr_ReleaseWeak_8245B938((sRefPtr*)(pDst + 8));
    int pObj = *(int*)(pSrc + 0xc);
    if (pObj == 0)
    {
        *(int*)(pDst + 0xc) = 0;
    }
    else
    {
        *(int*)(pDst + 0xc) = pObj;
        *(int*)(pObj + 8) = *(int*)(pObj + 8) + 1;
    }
    *(int*)(pDst + 0x10) = *(int*)(pSrc + 0x10);
    SharedRefPtr_Release_8245B890((sSharedRefPtr*)(pDst + 0x14));
    int pShared = *(int*)(pSrc + 0x18);
    if (pShared == 0)
    {
        *(int*)(pDst + 0x18) = 0;
    }
    else
    {
        *(int*)(pDst + 0x18) = pShared;
        int pCount = *(int*)(*(int*)(pShared + 4) + 4) + pShared;
        *(int*)(pCount + 8) = *(int*)(pCount + 8) + 1;
    }
    *(char*)(pDst + 0x1c) = *(char*)(pSrc + 0x1c);
}

// retail 8245AD90 - PROVISIONAL name: forward copy of ref-counted elements between pair iterators; returns the end of dest.
sPairIterator PairIterator_CopyRefs_8245AD90(sPairIterator first, sPairIterator last, sPairIterator dest, char tag, char tag2)
{
    while (sub_827407D0(&first, &last))
    {
        char* pSrc = sub_82450D60(&first);
        char* pDst = sub_82450D60(&dest);
        CopyRefElement(pDst, pSrc);
        dest.m_n4 = dest.m_n4 + 1;
        first.m_n4 = first.m_n4 + 1;
    }
    return dest;
}

// retail 8245AEB0 - PROVISIONAL name: backward copy variant (last and dest step down before each element).
sPairIterator PairIterator_CopyRefsBackward_8245AEB0(sPairIterator first, sPairIterator last, sPairIterator dest, char tag, char tag2)
{
    while (sub_827407D0(&first, &last))
    {
        last.m_n4 = last.m_n4 - 1;
        dest.m_n4 = dest.m_n4 - 1;
        char* pSrc = sub_82450D60(&last);
        char* pDst = sub_82450D60(&dest);
        CopyRefElement(pDst, pSrc);
    }
    return dest;
}

// retail 8245B0D0 - backward RefPtr-element copy; iterators passed by pointer, dest updated in place.
sPairIterator PairIterator_CopyRefsBackwardPtr_8245B0D0(sPairIterator* pFirst, sPairIterator* pLast, sPairIterator* pDest)
{
    while (sub_827407D0(pFirst, pLast))
    {
        pLast->m_n4 = pLast->m_n4 - 1;
        pDest->m_n4 = pDest->m_n4 - 1;
        char* pSrc = sub_82450D60(pLast);
        char* pDst = sub_82450D60(pDest);
        CopyRefElement(pDst, pSrc);
    }
    return *pDest;
}

// retail 8245B1B0 - forward RefPtr-element copy; iterators passed by pointer, dest updated in place.
sPairIterator PairIterator_CopyRefsPtr_8245B1B0(sPairIterator* pFirst, sPairIterator* pLast, sPairIterator* pDest)
{
    while (sub_827407D0(pFirst, pLast))
    {
        char* pSrc = sub_82450D60(pFirst);
        char* pDst = sub_82450D60(pDest);
        CopyRefElement(pDst, pSrc);
        pDest->m_n4 = pDest->m_n4 + 1;
        pFirst->m_n4 = pFirst->m_n4 + 1;
    }
    return *pDest;
}

static inline void AssignRefPtr(sRefPtr* pDst, cRefTarget* pNew)
{
    RefPtr_Release_8245B9B8(pDst);
    pDst->m_pTarget = pNew;
    if (pNew)
        pNew->m_nRefs++;
}


// retail 8245BAB8 - PROVISIONAL name: heap push (sift up) of a ref-counted pointer; ordered by the float at +8 of the target.
void RefPtr_HeapPushUp_8245BAB8(sRefPtr* pBase, int nHole, int nTop, sRefPtr* pValue)
{
    int nParent = (nHole - 1) / 2;
    while (nHole > 0)
    {
        sRefPtr* pParent = &pBase[nParent];
        float fValue = *(float*)((char*)pValue->m_pTarget + 8);
        float fParent = *(float*)((char*)pParent->m_pTarget + 8);
        if (!(fParent < fValue))
            break;
        AssignRefPtr(&pBase[nHole], pParent->m_pTarget);
        nHole = nParent;
        nParent = (nParent - 1) / 2;
    }
    AssignRefPtr(&pBase[nHole], pValue->m_pTarget);
    *(unsigned*)pValue = 0x820ACE24; // vtable (global not yet modeled)
    RefPtr_Release_8245B9B8(pValue);
}

extern char sub_824212A8(char* pCompare, sRefPtr* pLhs, sRefPtr* pRhs); // comparator
extern void sub_82699A28(sRefPtr* pA, sRefPtr* pB);                    // swap

// retail 8245D2B0 - PROVISIONAL name: median-of-three ordering of three elements (a, b, c).
void RefPtr_Sort3_8245D2B0(sRefPtr* pA, sRefPtr* pB, sRefPtr* pC, char cCompare)
{
    if (sub_824212A8(&cCompare, pB, pA))
        sub_82699A28(pB, pA);
    if (sub_824212A8(&cCompare, pC, pB))
        sub_82699A28(pC, pB);
    if (sub_824212A8(&cCompare, pB, pA))
        sub_82699A28(pB, pA);
}


// retail 824583D8 - PROVISIONAL name: backward copy of 16-byte elements (a byte at +4 and a qword at +8) between pair
// iterators; returns the new dest iterator.
sPairIterator PairIterator_CopyBackward16_824583D8(sPairIterator first, sPairIterator last, sPairIterator dest)
{
    while (sub_827407D0(&first, &last))
    {
        last.m_n4 = last.m_n4 - 1;
        dest.m_n4 = dest.m_n4 - 1;
        char* pSrc = sub_82450D60(&last);
        char* pDst = sub_82450D60(&dest);
        pDst[4] = pSrc[4];
        *(long long*)(pDst + 8) = *(long long*)(pSrc + 8);
    }
    return dest;
}

extern char sub_8241EB28(char* pElem, void* pValue);
// find-if over a pair-iterator range: advances *pFirst until the predicate matches
sPairIterator PairIterator_FindIf_82459C80(sPairIterator* pFirst, sPairIterator* pLast, void* pValue)
{
    sPairIterator cur = *pFirst;
    sPairIterator end = *pLast;
    while (sub_827407D0(&cur, &end)) {
        if (sub_8241EB28(sub_82450D60(&cur), pValue))
            break;
        cur.m_n4 = cur.m_n4 + 1;
    }
    pFirst->m_n0 = cur.m_n0; pFirst->m_n4 = cur.m_n4;
    return *pFirst;
}
