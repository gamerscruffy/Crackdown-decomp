// XUIFE_U_cObserverSet.h inlines (raw-offset pass; file tail of the new() path string is a guess, retail dump is truncated)
#include "fundamental/Memory.h"

extern char Glob_820E69F8[]; // vtable of the temporary ref holder
extern void* sub_82695470(void* pMem, void* pA, void* pB, long long nC, int d);
extern void sub_82694E80(void* pList, int nHint, void* pRef);
extern void sub_82682EF0(void* pList, int nHint, void* pRef);
extern void sub_82699C70(void* pRef);

// retail 82690470: PROVISIONAL name; create an observer entry (0x24 bytes), add it to both lists of the set
void XUIFE_U_cObserverSet_Add_82690470(char* pThis, void* pA, void* pB, long long nC)
{
    char* pMem = new ((eMemType)52, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Utility/XUIFE_U_cObserverSet.h", 0x56) char[0x24];
    char* pEntry = 0;
    if (pMem != 0)
        pEntry = (char*)sub_82695470(pMem, pA, pB, nC, 1);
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
