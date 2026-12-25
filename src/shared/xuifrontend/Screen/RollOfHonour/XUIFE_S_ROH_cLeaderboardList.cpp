// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cLeaderboardList.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern void CallVirt0Range(int a, unsigned* b, unsigned* e); // retail 82452E40
extern void sub_82697740(void* pThis);
extern void sub_8267FBE0(void* pVec, void* pRef);
extern void* XL_SingletonInstance_82459180();
extern void* sub_82647C68(void* pMem, int a, void* pIter, void* pC, int d);
extern char Glob_820E6040[];

// retail 82646C60: PROVISIONAL name; clears the list for tab nIndex, then adds an entry for every matching leaderboard row
void XUIFE_S_ROH_cLeaderboardList_Rebuild_82646C60(char* pThis, int nIndex)
{
    char* pVec = pThis + nIndex * 0x10 + 0x94;
    unsigned* pBegin = *(unsigned**)(pVec + 4);
    unsigned* pEnd = *(unsigned**)(pVec + 8);
    if (pBegin != pEnd)
    {
        CallVirt0Range((int)pVec, pBegin, pEnd);
        *(unsigned**)(pVec + 8) = pBegin;
    }
    char* pIter = *(char**)((char*)XL_SingletonInstance_82459180() + 0x14);
    while (pIter != *(char**)((char*)XL_SingletonInstance_82459180() + 0x18))
    {
        char* pRow = *(char**)(pIter + 4);
        if (pRow != 0 && nIndex == *(int*)(pRow + 0x14) && *(char*)(pRow + 0x80) == 0)
        {
            char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cLeaderboardList.cpp", 0x75) char[0x34];
            char* pObj = 0;
            if (pMem != 0)
                pObj = (char*)sub_82647C68(pMem, *(int*)(pThis + (nIndex + 0x43) * 4), pIter, pThis + 0x2AC, 1);
            struct { void* vtbl; char* ptr; } ref;
            ref.ptr = pObj;
            ref.vtbl = Glob_820E6040;
            if (pObj != 0)
            {
                char* pCounter = pObj + *(int*)(*(int*)(pObj + 4) + 4);
                ++*(int*)(pCounter + 8);
            }
            sub_8267FBE0(pVec, &ref);
            ref.vtbl = Glob_820E6040;
            sub_82697740(&ref);
        }
        pIter += 8;
    }
}

extern int sub_826243F8(int hObj);                             // retail 826243F8 (selected tab)
extern int sub_82624300(int hObj);                             // retail 82624300 (tab count)
extern int Linear_826FAAF8(int hObj, int nValue);
extern void sub_826474C0(char* pThis);

// retail 82646520 (tab -> list index): 1->1, 2->2, 3->0, 4->4, 5->3, 6->5, anything else 0 (jump table)
int sub_82646520(int nTab)
{
    switch (nTab)
    {
    case 1: return 1;
    case 2: return 2;
    case 3: return 0;
    case 4: return 4;
    case 5: return 3;
    case 6: return 5;
    }
    return 0;
}

// retail 82646E30: PROVISIONAL name; (called from the screen constructor 82646590) one-shot (guard byte +0x88) tab refresh: stores the
// selected tab's list index at +0x90, sets each nav button (array at +0x124) on/off by comparing against the selection, then rebuilds
void XUIFE_S_ROH_cLeaderboardList_SelectTab_82646E30(char* pThis)
{
    if (pThis[0x88] != 0)
        return;
    pThis[0x88] = 1;
    unsigned nSel = sub_826243F8(*(int*)(pThis + 0x8C));
    *(int*)(pThis + 0x90) = sub_82646520(nSel);
    unsigned nIdx = 1;
    if (sub_82624300(*(int*)(pThis + 0x8C)) != 0)
    {
        do
        {
            int nTab = sub_82646520(nIdx);
            Linear_826FAAF8(*(int*)(*(int*)(pThis + (nTab + 0x49) * 4) + 4), nIdx == nSel ? 1 : 0);
        } while (nIdx++ < (unsigned)sub_82624300(*(int*)(pThis + 0x8C)));
    }
    sub_826474C0(pThis);
    pThis[0x88] = 0;
}

// retail 82646EE0: PROVISIONAL name; moves the selection counter of the current tab (array at +0x27C) up by one entry (decrement)
int XUIFE_S_ROH_cLeaderboardList_ScrollUp_82646EE0(char* pThis)
{
    int* pCount = (int*)(pThis + (*(int*)(pThis + 0x90) + 0x9F) * 4);
    if (*pCount == 0)
        return 0;
    --*pCount;
    sub_826474C0(pThis);
    return 1;
}

// retail 82646F48: PROVISIONAL name; moves the selection counter of the current tab down by one entry, if the tab's entry vector
// (+0x98 begin / +0x9C end per 0x10-byte tab slot, 8-byte entries) has more entries
int XUIFE_S_ROH_cLeaderboardList_ScrollDown_82646F48(char* pThis)
{
    char* pSlot = pThis + *(int*)(pThis + 0x90) * 0x10;
    int nBegin = *(int*)(pSlot + 0x98);
    unsigned nCount = 0;
    if (nBegin != 0)
        nCount = (*(int*)(pSlot + 0x9C) - nBegin) >> 3;
    int* pCount = (int*)(pThis + (*(int*)(pThis + 0x90) + 0x9F) * 4);
    if (*pCount + 1U < nCount)
    {
        ++*pCount;
        sub_826474C0(pThis);
        return 1;
    }
    return 0;
}
