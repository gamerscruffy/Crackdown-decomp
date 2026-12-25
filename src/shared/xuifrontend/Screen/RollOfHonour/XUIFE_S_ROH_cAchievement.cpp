// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cAchievement.cpp (raw-offset pass; class not modelled)
// Owner evidence: ctor 82648888 carries XUIFE_S_ROH_cAchievement.cpp in its allocation asserts; 82648E70 / 82649A08 lie between it
// and the next ctor 82649EA8 (XUIFE_S_ROH_cLeaderBoard.cpp), and 82648E70 shares the +0x254 pending index with 82648E20 ConsumePending.

extern void sub_82648ED8(char* pThis);  // retail 82648ED8 (rebuild; still todo)
extern int sub_82649AB0(char* pThis, int* pOutIndex);  // retail 82649AB0 (finds the achievement slot; still todo)
extern void* XL_SingletonInstance_82459180();
extern int LinearHelper_8268E3F0();
extern void* RefPtr_AssignWeak_82459A38(void* pThis, void* pOther);
extern int sub_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);

// retail 82648E70: PROVISIONAL name; advances the current entry index (+0x254), wrapping to 0 on an empty vector (+0x1A4..+0x1A8,
// 8-byte elements) and clamping to the last entry, then rebuilds
int XUIFE_S_ROH_cAchievement_AdvanceEntry_82648E70(char* pThis)
{
    int nIndex = *(int*)(pThis + 0x254) + 1;
    *(int*)(pThis + 0x254) = nIndex;
    unsigned nCount = 0;
    if (*(unsigned*)(pThis + 0x1A4) != 0)
        nCount = (unsigned)(*(int*)(pThis + 0x1A8) - *(int*)(pThis + 0x1A4)) >> 3;
    if (nCount == 0)
        *(int*)(pThis + 0x254) = 0;
    else if ((unsigned)nIndex >= nCount)
        *(int*)(pThis + 0x254) = (int)nCount - 1;
    sub_82648ED8(pThis);
    return 1;
}

// retail 82649A08: PROVISIONAL name; when the item at +0xC resolves to an achievement slot, makes that slot the current weak ref
// and opens screen 0x47
int XUIFE_S_ROH_cAchievement_OpenSelected_82649A08(char* pThis)
{
    int nIndex;
    if (*(int*)(pThis + 0xC) == 0)
        return 0;
    if ((sub_82649AB0(pThis, &nIndex) & 0xFF) == 0)
        return 0;
    char* pSlot = *(char**)((char*)XL_SingletonInstance_82459180() + 0x14) + nIndex * 8;
    RefPtr_AssignWeak_82459A38((char*)LinearHelper_8268E3F0() + 4, pSlot);
    sub_82628918(sub_823508F8(), 0x47, 0, 0, 0);
    return 1;
}
