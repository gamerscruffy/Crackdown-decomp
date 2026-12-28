// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cLeaderBoard.cpp (raw-offset pass; class not modelled)
// Owner evidence: the screen ctor 82649EA8 carries XUIFE_S_ROH_cLeaderBoard.cpp in its allocation asserts and is the only caller
// of 8264AB40 (stored as a handler); 8264ABE8 and 8264AB08 share its refresh routine 8264B7C8 and lie inside the ctor-bounded block
// (ctor 82649EA8 .. next ctor 8264D5C8 = XUIFE_S_ROH_cScreen.cpp).

extern int sub_826243F8(int hObj);   // retail 826243F8
extern int sub_82624300(int hObj);   // retail 82624300
extern int Linear_826FAAF8(int p0, int p1);  // retail 826FAAF8
extern void sub_8264B7C8(char* pThis, int n);  // retail 8264B7C8 (refresh; still todo)

// retail 8264AB08: PROVISIONAL name; adjustor-style entry (this is the secondary base at +0x88): refreshes when the mode at +0x18 is 1 or 3
void XUIFE_S_ROH_cLeaderBoard_RefreshIfModeActive_8264AB08(char* pThis)
{
    bool bActive;
    if (*(unsigned int*)(pThis + 0x18) == 1 || (bActive = false, *(unsigned int*)(pThis + 0x18) == 3))
        bActive = true;
    if (bActive)
        sub_8264B7C8(pThis - 0x88, 0);
}

// retail 8264AB40: PROVISIONAL name; (re-entrancy guarded by +0x90) sets the current tab (+0xA0) to the tab object's selected
// index - 1, highlights the matching tab button (array at +0x104) and refreshes
void XUIFE_S_ROH_cLeaderBoard_SelectTab_8264AB40(char* pThis)
{
    if (pThis[0x90] == 0)
    {
        pThis[0x90] = 1;
        unsigned uSel = (unsigned)sub_826243F8(*(int*)(pThis + 0x9C));
        unsigned uIdx = 0;
        *(int*)(pThis + 0xA0) = (int)uSel - 1;
        if (sub_82624300(*(int*)(pThis + 0x9C)) != 0)
        {
            int* pBtn = (int*)(pThis + 0x104);
            do
            {
                ++uIdx;
                Linear_826FAAF8(*(int*)(*pBtn + 4), uIdx == uSel);
                ++pBtn;
            } while (uIdx < (unsigned)sub_82624300(*(int*)(pThis + 0x9C)));
        }
        sub_8264B7C8(pThis, 0);
        pThis[0x90] = 0;
    }
}

// retail 8264ABE8: PROVISIONAL name; steps the page counter of the current tab (int array at +0x2A8, indexed by +0xA0) back by one;
// returns 1 and refreshes if it was non-zero
int XUIFE_S_ROH_cLeaderBoard_PreviousPage_8264ABE8(char* pThis)
{
    int nTab = *(int*)(pThis + 0xA0);
    if (*(int*)(pThis + (nTab + 0xAA) * 4) == 0)
        return 0;
    *(int*)(pThis + (nTab + 0xAA) * 4) -= 1;
    sub_8264B7C8(pThis, 0);
    return 1;
}
