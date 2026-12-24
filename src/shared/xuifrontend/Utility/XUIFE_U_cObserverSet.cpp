// XUIFE_U_cObserverSet.h inlines (raw-offset pass; file tail of the new() path string is a guess, retail dump is truncated)
#include "fundamental/Memory.h"

extern char Glob_820E69F8[]; // vtable of the temporary ref holder
// The three words an entry of this type carries (passed by value).
struct sXuifeObserverData { int m_a; int m_b; int m_c; };

extern char Glob_820E68C4[]; // entry vtable
extern char Glob_820E6C4C[]; // entry virtual base table
extern char Glob_820E650C[]; // entry's virtual base vtable
extern char Glob_820E61E8[]; // construction-time vtables of the entry (written while the bases are built)
extern char Glob_820E69FC[];
extern char Glob_820E6A00[];
extern char Glob_820E58FC[];
extern char Glob_820E69A0[];
extern int g_nXuifeObserver82DE44A8; // retail 82DE44A8: entries created

// retail 82695470: constructs a 0x24-byte observer entry over a virtual ref-counted base at +0x18 (the intermediate vtable stores of each base level are kept)
void* sub_82695470(void* pMem, void* pA, sXuifeObserverData data)
{
    char* pThis = (char*)pMem;
    *(void**)(pThis + 4) = Glob_820E6C4C;
    *(int*)(pThis + 0x1C) = 0;
    *(void**)(pThis + 0x18) = Glob_820E61E8;
    *(void**)pThis = Glob_820E69FC;
    ++g_nXuifeObserver82DE44A8;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6A00;
    *(void**)pThis = Glob_820E58FC;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6A00;
    *(void**)pThis = Glob_820E69A0;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E650C;
    *(void**)(pThis + 8) = pA;
    *(sXuifeObserverData*)(pThis + 0xC) = data;
    return pMem;
}

extern void sub_82694E80(void* pList, int nHint, void* pRef);
extern void sub_82682EF0(void* pList, int nHint, void* pRef);
extern void sub_82699C70(void* pRef);

// retail 82690470: PROVISIONAL name; create an observer entry (0x24 bytes), add it to both lists of the set
void XUIFE_U_cObserverSet_Add_82690470(char* pThis, void* pA, sXuifeObserverData data)
{
    char* pMem = new ((eMemType)52, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Utility/XUIFE_U_cObserverSet.h", 0x56) char[0x24];
    char* pEntry = 0;
    if (pMem != 0)
        pEntry = (char*)sub_82695470(pMem, pA, data);
    struct sRef { void* m_pVtbl; char* m_pObj; } ref; // stack holder at +0x58
    ref.m_pObj = pEntry;
    ref.m_pVtbl = Glob_820E69F8;
    if (pEntry != 0)
    {
        char* pVBase = pEntry + *(int*)(*(int*)(pEntry + 4) + 4);
        *(int*)(pVBase + 8) = *(int*)(pVBase + 8) + 1;
    }
    char* pList2 = pThis + 0x14;
    sub_82694E80(pList2, *(int*)(pList2 + 4), &ref);
    char* pEntryHolder = pEntry;
    char* pList1 = pThis + 8;
    sub_82682EF0(pList1, *(int*)(pList1 + 4), &pEntryHolder);
    sub_82699C70(&ref);
}

extern void* sub_82699400(void* pMem, void* pA, void* pB, long long nC, int d);

// retail 82690AF0: PROVISIONAL name; same as the Add above for the second set (at +0x34), different entry type
void XUIFE_U_cObserverSet_Add2_82690AF0(char* pThis, void* pA, void* pB, long long nC)
{
    char* pSet = pThis + 0x34;
    char* pMem = new ((eMemType)52, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Utility/XUIFE_U_cObserverSet.h", 0x56) char[0x24];
    char* pEntry = 0;
    if (pMem != 0)
        pEntry = (char*)sub_82699400(pMem, pA, pB, nC, 1);
    struct sRef { void* m_pVtbl; char* m_pObj; } ref;
    ref.m_pObj = pEntry;
    ref.m_pVtbl = Glob_820E69F8;
    if (pEntry != 0)
    {
        char* pVBase = pEntry + *(int*)(*(int*)(pEntry + 4) + 4);
        *(int*)(pVBase + 8) = *(int*)(pVBase + 8) + 1;
    }
    char* pList2 = pSet + 0x14;
    sub_82694E80(pList2, *(int*)(pList2 + 4), &ref);
    char* pEntryHolder = pEntry;
    char* pList1 = pSet + 8;
    sub_82682EF0(pList1, *(int*)(pList1 + 4), &pEntryHolder);
    sub_82699C70(&ref);
}

// Add overloads taking one object: the entry (0x18 bytes) gets a fixed handler from the instantiating class.
#define XUIFE_OBSERVER_ADD_HANDLER(ADDR, CTOR, HANDLER)                                                            \
    extern void* sub_##CTOR(void* pMem, void* pA, void* pHandler, int d);                                          \
    extern char sub_##HANDLER[];                                                                                   \
    void XUIFE_U_cObserverSet_Add_##ADDR(char* pThis, void* pA)                                                    \
    {                                                                                                              \
        char* pMem = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x56) char[0x18];                                  \
        char* pEntry = 0;                                                                                          \
        if (pMem != 0)                                                                                             \
            pEntry = (char*)sub_##CTOR(pMem, pA, sub_##HANDLER, 1);                                                \
        XUIFE_OBSERVERSET_INSERT(pThis, pEntry);                                                                   \
    }

#define XUIFE_OBSERVERSET_PATH "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Utility/XUIFE_U_cObserverSet.h"

// Hold a reference while the entry goes into both lists (+0x14 and +0x8).
#define XUIFE_OBSERVERSET_INSERT(pThis, pEntry)                                                                    \
    struct sRef { void* m_pVtbl; char* m_pObj; } ref;                                                              \
    ref.m_pObj = pEntry;                                                                                           \
    ref.m_pVtbl = Glob_820E69F8;                                                                                   \
    if (pEntry != 0)                                                                                               \
    {                                                                                                              \
        char* pVBase = pEntry + *(int*)(*(int*)(pEntry + 4) + 4);                                                  \
        *(int*)(pVBase + 8) = *(int*)(pVBase + 8) + 1;                                                             \
    }                                                                                                              \
    char* pList2 = pThis + 0x14;                                                                                   \
    sub_82694E80(pList2, *(int*)(pList2 + 4), &ref);                                                               \
    char* pEntryHolder = pEntry;                                                                                   \
    char* pList1 = pThis + 8;                                                                                      \
    sub_82682EF0(pList1, *(int*)(pList1 + 4), &pEntryHolder);                                                      \
    sub_82699C70(&ref)

XUIFE_OBSERVER_ADD_HANDLER(82695578, 82697F30, 826678A0) // retail 82695578
XUIFE_OBSERVER_ADD_HANDLER(82695AA8, 82690C80, 82637EB0) // retail 82695AA8
XUIFE_OBSERVER_ADD_HANDLER(82697238, 826994D8, 8265D790) // retail 82697238
XUIFE_OBSERVER_ADD_HANDLER(826998C0, 82699BB0, 82697D80) // retail 826998C0

// retail 82697018: PROVISIONAL name; as Add_82690470 with the other entry type
void XUIFE_U_cObserverSet_Add_82697018(char* pThis, void* pA, void* pB, long long nC)
{
    char* pMem = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x56) char[0x24];
    char* pEntry = 0;
    if (pMem != 0)
        pEntry = (char*)sub_82699400(pMem, pA, pB, nC, 1);
    XUIFE_OBSERVERSET_INSERT(pThis, pEntry);
}

// Overloads with the entry constructor inlined: a 0x18-byte entry over a virtual ref-counted base at +0x10.
extern char Glob_820E6990[];          // entry vtable
extern char Glob_820E69C4[];          // entry virtual base table
extern char Glob_820E69D8[];          // entry's virtual base vtable

#define XUIFE_OBSERVER_ADD_INLINE(ADDR, HANDLER)                                                                   \
    void XUIFE_U_cObserverSet_Add_##ADDR(char* pThis, void* pA)                                                    \
    {                                                                                                              \
        char* pEntry = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x56) char[0x18];                                \
        if (pEntry != 0)                                                                                           \
        {                                                                                                          \
            *(void**)(pEntry + 4) = Glob_820E69C4;                                                                 \
            *(int*)(pEntry + 0x14) = 0;                                                                            \
            ++g_nXuifeObserver82DE44A8;                                                                            \
            *(void**)pEntry = Glob_820E6990;                                                                       \
            *(void**)(pEntry + 0x10) = Glob_820E69D8;                                                              \
            *(void**)(pEntry + 8) = pA;                                                                            \
            *(void**)(pEntry + 0xC) = HANDLER;                                                                     \
        }                                                                                                          \
        XUIFE_OBSERVERSET_INSERT(pThis, pEntry);                                                                   \
    }

extern char sub_82630B78[];
extern char sub_82641C80[];
extern char sub_82649A08[];
extern char sub_8265C040[];

XUIFE_OBSERVER_ADD_INLINE(826957E8, sub_82630B78) // retail 826957E8
XUIFE_OBSERVER_ADD_INLINE(82695E68, sub_82641C80) // retail 82695E68
XUIFE_OBSERVER_ADD_INLINE(82695FC0, sub_82649A08) // retail 82695FC0
XUIFE_OBSERVER_ADD_INLINE(826970E0, sub_8265C040) // retail 826970E0
XUIFE_OBSERVER_ADD_INLINE(82696748, 0) // retail 82696748: no handler

extern char Glob_820E619C[]; // entry vtable
extern char Glob_820E69CC[]; // entry vtable

// 0x24-byte entry over a virtual ref-counted base at +0x18, constructor inlined.
#define XUIFE_OBSERVER_ADD_DATA(ADDR, VTBL)                                                                        \
    void XUIFE_U_cObserverSet_Add_##ADDR(char* pThis, void* pA, sXuifeObserverData data)                           \
    {                                                                                                              \
        char* pEntry = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x56) char[0x24];                                \
        if (pEntry != 0)                                                                                           \
        {                                                                                                          \
            *(void**)(pEntry + 4) = Glob_820E6C4C;                                                                 \
            *(int*)(pEntry + 0x1C) = 0;                                                                            \
            ++g_nXuifeObserver82DE44A8;                                                                            \
            *(void**)pEntry = VTBL;                                                                                \
            *(void**)(pEntry + 0x18) = Glob_820E650C;                                                              \
            *(void**)(pEntry + 8) = pA;                                                                            \
            *(sXuifeObserverData*)(pEntry + 0xC) = data;                                                           \
        }                                                                                                          \
        XUIFE_OBSERVERSET_INSERT(pThis, pEntry);                                                                   \
    }

XUIFE_OBSERVER_ADD_DATA(82695B78, Glob_820E68C4) // retail 82695B78
XUIFE_OBSERVER_ADD_DATA(82696298, Glob_820E619C) // retail 82696298
XUIFE_OBSERVER_ADD_DATA(82696898, Glob_820E69CC) // retail 82696898

// Remove: build a probe entry, find the stored entry that equals it, drop that one from both lists.
extern void sub_82609990(void* pThis, void* pEntry); // removes from the list at +0x8

struct sXuifeRefNode { sXuifeRefNode* m_pNext; sXuifeRefNode* m_pPrev; void* m_pRefVtbl; char* m_pObj; };
typedef bool (*tXuifeEquals)(void* pEntry, void* pOther);

#define XUIFE_OBSERVER_HOLD(ref, pObject)                                                                          \
    struct sHold##ref { void* m_pVtbl; char* m_pObj; } ref;                                                        \
    ref.m_pObj = pObject;                                                                                          \
    ref.m_pVtbl = Glob_820E69F8;                                                                                   \
    if (ref.m_pObj != 0)                                                                                           \
    {                                                                                                              \
        char* pVBase = ref.m_pObj + *(int*)(*(int*)(ref.m_pObj + 4) + 4);                                          \
        *(int*)(pVBase + 8) = *(int*)(pVBase + 8) + 1;                                                             \
    }

// ORIGINAL BUG: with no match the list sentinel's object pointer is read and passed to sub_82609990.
#define XUIFE_OBSERVERSET_REMOVE(pThis, pProbe)                                                                    \
    XUIFE_OBSERVER_HOLD(probeRef, pProbe);                                                                         \
    sXuifeRefNode* pNode = (*(sXuifeRefNode**)(pThis + 0x18))->m_pNext;                                            \
    while (pNode != *(sXuifeRefNode**)(pThis + 0x18))                                                              \
    {                                                                                                              \
        if ((*(tXuifeEquals**)pNode->m_pObj)[1](pNode->m_pObj, probeRef.m_pObj))                                   \
            break;                                                                                                 \
        pNode = pNode->m_pNext;                                                                                    \
    }                                                                                                              \
    XUIFE_OBSERVER_HOLD(foundRef, pNode->m_pObj);                                                                  \
    if (pNode != *(sXuifeRefNode**)(pThis + 0x18))                                                                 \
    {                                                                                                              \
        pNode->m_pPrev->m_pNext = pNode->m_pNext;                                                                  \
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;                                                                  \
        sub_82699C70(&pNode->m_pRefVtbl);                                                                          \
        Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_None);                                    \
        block.Deallocate();                                                                                        \
        --*(int*)(pThis + 0x1C);                                                                                   \
    }                                                                                                              \
    sub_82609990(pThis, foundRef.m_pObj);                                                                          \
    sub_82699C70(&foundRef);                                                                                       \
    sub_82699C70(&probeRef)

#define XUIFE_OBSERVER_REMOVE_HANDLER(ADDR, CTOR, HANDLER)                                                         \
    void XUIFE_U_cObserverSet_Remove_##ADDR(char* pThis, void* pA)                                                 \
    {                                                                                                              \
        char* pMem = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x5E) char[0x18];                                  \
        char* pProbe = 0;                                                                                          \
        if (pMem != 0)                                                                                             \
            pProbe = (char*)sub_##CTOR(pMem, pA, sub_##HANDLER, 1);                                                \
        XUIFE_OBSERVERSET_REMOVE(pThis, pProbe);                                                                   \
    }

#define XUIFE_OBSERVER_REMOVE_ARGS(ADDR, CTOR)                                                                     \
    void XUIFE_U_cObserverSet_Remove_##ADDR(char* pThis, void* pA, void* pB, long long nC)                         \
    {                                                                                                              \
        char* pMem = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x5E) char[0x24];                                  \
        char* pProbe = 0;                                                                                          \
        if (pMem != 0)                                                                                             \
            pProbe = (char*)sub_##CTOR(pMem, pA, pB, nC, 1);                                                       \
        XUIFE_OBSERVERSET_REMOVE(pThis, pProbe);                                                                   \
    }

extern void* sub_82699328(void* pMem, void* pA, void* pB, long long nC, int d);

XUIFE_OBSERVER_REMOVE_HANDLER(82695648, 82697F30, 826678A0) // retail 82695648
XUIFE_OBSERVER_REMOVE_HANDLER(82697308, 826994D8, 8265D790) // retail 82697308
XUIFE_OBSERVER_REMOVE_HANDLER(82699720, 82699BB0, 82697D80) // retail 82699720
// retail 82690538 (entry type of 82695470, which takes its three data words by value)
void XUIFE_U_cObserverSet_Remove_82690538(char* pThis, void* pA, sXuifeObserverData data)
{
    char* pMem = new ((eMemType)52, XUIFE_OBSERVERSET_PATH, 0x5E) char[0x24];
    char* pProbe = 0;
    if (pMem != 0)
        pProbe = (char*)sub_82695470(pMem, pA, data);
    XUIFE_OBSERVERSET_REMOVE(pThis, pProbe);
}
XUIFE_OBSERVER_REMOVE_ARGS(826965A0, 82699400)              // retail 826965A0
XUIFE_OBSERVER_REMOVE_ARGS(82696A08, 82699328)              // retail 82696A08
