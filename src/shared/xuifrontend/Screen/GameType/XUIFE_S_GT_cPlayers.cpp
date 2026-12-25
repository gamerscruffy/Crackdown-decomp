// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/GameType/XUIFE_S_GT_cPlayers.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 8265B9C8 allocates with this assert path (L"scrollingSkins"); members below sit between it
// and the next screen constructor (8265C1F0)

extern int sub_826E04C8(int hObj);                    // retail 826E04C8
extern int sub_8269C378(int hObj, int nIdx);          // retail 8269C378 (current selection)
extern int sub_8269B670(int hObj);                    // retail 8269B670 (item count)
extern int sub_8269B770(int hObj);                    // retail 8269B770
extern int QueryInt(int a);                           // retail 8269B7C0
extern int Linear_8269B5D8(int hObj, int n);          // retail 8269B5D8
extern int Linear_826FA440(int hObj, int n);          // retail 826FA440
extern int Linear_8269B820(int hObj, int nShow);      // retail 8269B820
extern void sub_826DF800(int hObj, int nFlags);       // retail 826DF800 (Xui::_XuiElementSetFocus)
extern void sub_8265B240(void* pThis, int nArg);      // retail 8265B240
extern char* XUIFE_SingletonInstance_82693448();
extern char* XL_SingletonInstance_821FA3D8();
extern int Preference_QueueWrite_82419108(char* pPreferences);

// retail 8265BD40: PROVISIONAL name; if the skin list (+0x11C) is enabled, clears +0x118, refreshes and focuses +0xA8
int XUIFE_S_GT_cPlayers_FocusSkins_8265BD40(char* pThis)
{
    if (sub_826E04C8(*(int*)(*(char**)(pThis + 0x11C) + 4)) == 0)
        return 0;
    *(int*)(pThis + 0x118) = 0;
    sub_8265B240(pThis, 0);
    sub_826DF800(*(int*)(*(char**)(pThis + 0xA8) + 4), 0xFF);
    return 1;
}

// retail 8265BDB8: PROVISIONAL name; keeps the skin scroller's selection away from the end pieces and shows or hides the
// two scroll arrows (+0x100 / +0x104)
int XUIFE_S_GT_cPlayers_UpdateScroll_8265BDB8(char* pThis)
{
    char* pList = *(char**)(pThis + 0x11C);
    int hList = *(int*)(pList + 4);
    if (sub_8269C378(hList, 0) == -1)
        return 0;
    unsigned nBase = 0;
    if (*(unsigned char*)(pThis + 0x120) == 0)
    {
        *(char*)(pThis + 0x120) = 1;
        if (sub_8269C378(*(int*)(pList + 4), 0) == 0)
        {
            Linear_8269B5D8(*(int*)(pList + 4), 1);
            Linear_826FA440(*(int*)(pList + 4), 1);
        }
        unsigned nSel = sub_8269C378(*(int*)(pList + 4), 0);
        if (!(nSel < (unsigned)(sub_8269B670(*(int*)(pList + 4)) - 1)))
        {
            int nLast = sub_8269B670(*(int*)(pList + 4)) - 2;
            Linear_8269B5D8(*(int*)(pList + 4), nLast);
            Linear_826FA440(*(int*)(pList + 4), nLast);
        }
        *(char*)(pThis + 0x120) = 0;
    }
    int nHalf = (QueryInt(*(int*)(pList + 4)) - 1) / 2;
    unsigned nSel = sub_8269C378(*(int*)(pList + 4), 0);
    if (nSel > (unsigned)nHalf)
        nBase = nSel - nHalf;
    if (nBase != (unsigned)sub_8269B770(*(int*)(pList + 4)))
        Linear_826FA440(*(int*)(pList + 4), nBase);
    int nShowLeft;
    int nShowRight;
    if (nSel == (unsigned)nHalf)
    {
        nShowLeft = 0;
        nShowRight = 1;
    }
    else if (nSel + 2 == (unsigned)sub_8269B670(*(int*)(*(char**)(pThis + 0x11C) + 4)))
    {
        nShowLeft = 1;
        nShowRight = 0;
    }
    else
    {
        nShowLeft = 1;
        nShowRight = 1;
    }
    Linear_8269B820(*(int*)(*(char**)(pThis + 0x100) + 4), nShowLeft);
    Linear_8269B820(*(int*)(*(char**)(pThis + 0x104) + 4), nShowRight);
    return 0;
}

// retail 8265C040: PROVISIONAL name; stores the selected skin index (+0x10 target) into the saved preferences when the
// current selection equals the cached one (+0xC)
int XUIFE_S_GT_cPlayers_SaveSkin_8265C040(char* pThis)
{
    if (sub_8269C378(*(int*)(*(char**)(pThis + 8) + 4), 0) != -1)
    {
        if ((unsigned)sub_8269C378(*(int*)(*(char**)(pThis + 8) + 4), 0) == *(unsigned*)(pThis + 0xC))
        {
            int nValue = **(int**)(pThis + 0x10);
            XUIFE_SingletonInstance_82693448();
            char* pPrefs = XL_SingletonInstance_821FA3D8() + 0x624;
            *(int*)(pPrefs + 0xA0) = nValue;
            Preference_QueueWrite_82419108(pPrefs);
        }
    }
    return 0;
}

// retail 8265C158: PROVISIONAL name; clears the flag at +0x20 when the first word of pArg is zero (r3 returned as 0)
int XUIFE_S_GT_cPlayers_ClearFlag_8265C158(char* pThis, int* pArg)
{
    if (*pArg != 0)
        return 0;
    *(char*)(pThis + 0x20) = 0;
    return 0;
}
