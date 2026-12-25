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

#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E681C[], Glob_820E61E8[];
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter                                   // ref vtable (retail address)
extern char* RetCharacterModels();                             // std::vector<sCharacterModel>& (begin +4, end +8; 0x40-byte entries)
extern char* XUIFE_SingletonInstance_82692260();
extern char* XUIFE_SingletonInstance_82691EE0();
extern void sub_823839D0(void* pOutIter, void* pMap, void* pKey); // map find, iterator out
extern void sub_8265D630(void* pThis, void* pChild, int nValue);
extern void* sub_8265BF38(void* pMem, void* pModel, void* pList, int nIndex);
extern void sub_826804D0(void* pVec, void* pRef);              // vector push_back of a ref
extern void sub_82682EF0(void* pList, void* pWhere, void* pValue); // std::list<T*>::_Insert
extern int sub_8265DD88(void* pArg);
extern void sub_8245A110(void* pThis, void* pArg);
extern void sub_8267F958(void* pVec, void* pArg);
extern int Linear_826F9EF0(int hObj, int nA, int nB);
extern int Linear_8269B550(int hObj, int nA, int nB);
extern void XUIFE_U_cObserverSet_Add_82697018(void* pSet, void* pOwner, unsigned long long pmf, unsigned long long nZero); // retail 82697018
int XUIFE_S_GT_cPlayers_UpdateScroll_8265BDB8(char* pThis);
extern void sub_8265BD40();                                  // observer handler (member-function pointer {fn, 0})

// retail 8265B9C8: PROVISIONAL name; screen setup called from the constructor. Finds the "scrollingSkins" list (+0x11C), sizes it to
// the number of enabled character models + 2, appends a skin entry (0x14 bytes, into the vector at +0x124) per enabled model,
// re-selects the entry matching the current model, flags the +0x134 element and registers the two observers
void XUIFE_S_GT_cPlayers_Init_8265B9C8(char* pThis)
{
    struct { void* m_pVtbl; char* m_pObj; } ref;
    HXUIOBJ hChild;
    char* pIter;
    {
        std::wstring sName(L"scrollingSkins");
        XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 0x84) + 4), sName.c_str(), &hChild);
        hChild = hChild;
        sub_823839D0(&pIter, XUIFE_SingletonInstance_82692260() + 4, &hChild);
        char* pNode = *(char**)(pIter + 0x10);
        *(char**)(pThis + 0x11C) = pNode != 0 ? pNode - 8 : 0;
    }
    {
        char* pList = *(char**)(pThis + 0x11C);
        sub_8265D630(pThis + 0xB0, pList != 0 ? pList + 4 : 0, 0x379);
    }
    unsigned nEnabled = 0;
    for (unsigned i = 0;; ++i)
    {
        char* pModels = RetCharacterModels();
        if (*(char**)(pModels + 4) == 0 || i >= (unsigned)((*(int*)(pModels + 8) - *(int*)(pModels + 4)) >> 6))
            break;
        if (*(unsigned char*)(*(char**)(RetCharacterModels() + 4) + i * 0x40 + 0x3C) != 0)
            ++nEnabled;
    }
    char* pSkins = *(char**)(pThis + 0x11C);
    unsigned nWant = nEnabled + 2;
    unsigned nHave = (unsigned)sub_8269B670(*(int*)(pSkins + 4));
    if (nWant < nHave)
        Linear_826F9EF0(*(int*)(pSkins + 4), 0, nHave - nWant);
    else if (nWant > nHave)
        Linear_8269B550(*(int*)(pSkins + 4), 0, nWant - nHave);
    sub_8269B670(*(int*)(pSkins + 4));
    int nIndex = 1;
    for (unsigned i = 0;; ++i)
    {
        char* pModels = RetCharacterModels();
        if (*(char**)(pModels + 4) == 0 || i >= (unsigned)((*(int*)(pModels + 8) - *(int*)(pModels + 4)) >> 6))
            break;
        char* pModel = *(char**)(RetCharacterModels() + 4) + i * 0x40;
        if (pModel[0x3C] == 0)
            continue;
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/GameType/XUIFE_S_GT_cPlayers.cpp", 0x1AB) char[0x14];
        char* pObj = pMem != 0 ? (char*)sub_8265BF38(pMem, pModel, *(char**)(pThis + 0x11C), nIndex) : 0;
        ref.m_pObj = pObj;
        ref.m_pVtbl = Glob_820E681C;
        if (pObj != 0)
            ++*(int*)(pObj + 4);
        sub_826804D0(pThis + 0x124, &ref);
        ref.m_pVtbl = Glob_820E681C;
        if (pObj != 0 && --*(int*)(pObj + 4) == 0)
        {
            char* pDel = pObj;
            char* pL = XUIFE_SingletonInstance_82691EE0() + 4;
            sub_82682EF0(pL, *(char**)(pL + 4), &pDel);
            ref.m_pObj = 0;
        }
        ++nIndex;
    }
    for (char* pCur = *(char**)(pThis + 0x128); pCur != *(char**)(pThis + 0x12C); pCur += 8)
    {
        int nKey = **(int**)(*(char**)(*(char**)(pCur + 4) + 0x10));
        if (nKey == sub_8265DD88(XUIFE_SingletonInstance_82693448() + 8))
        {
            char* pObj = *(char**)(pCur + 4);
            char* pEntry = *(char**)(pObj + 8);
            int nSel = *(int*)(pObj + 0xC);
            Linear_8269B5D8(*(int*)(pEntry + 4), nSel);
            Linear_826FA440(*(int*)(pEntry + 4), nSel);
        }
    }
    char* pFlag = pThis + 0x134;
    char* pArg = pFlag;
    sub_8245A110(*(char**)(pThis + 0x84) + 0x6C, &pArg);
    pArg = 0;
    *(unsigned*)(pFlag + 0x30) |= 0xF;
    sub_8267F958(pThis + 0x16C, &pArg);
    XUIFE_U_cObserverSet_Add_82697018(pThis + 0x13C, pThis, (unsigned long long)(unsigned)&sub_8265BD40 << 32, 0);
    XUIFE_S_GT_cPlayers_UpdateScroll_8265BDB8(pThis);
    XUIFE_U_cObserverSet_Add_82697018(*(char**)(pThis + 0x84) + 0x110, pThis, (unsigned long long)(unsigned)&XUIFE_S_GT_cPlayers_UpdateScroll_8265BDB8 << 32, 0);
}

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

extern int XUIFE_S_GT_cPlayers_SaveSkin_8265C040(char* pThis);
extern void sub_8269B3F0(int hObj, int nIdx, const wchar_t* pText);
extern void XUIFE_U_cObserverSet_Add_826970E0(void* pSet, void* pOwner, void* pHandler);

// retail 8265BF38: PROVISIONAL name; constructor of the 0x14-byte skin entry (allocated by 8265B9C8, line 0x1AB): stores the model
// (+0x10), the skin list (+8) and the list index (+0xC), sets the list item text to L"vfs://" + the model's name (std::wstring at
// model +4) and observes the list's +0x34 observer set with the SaveSkin handler (8265C040)
void* XUIFE_S_GT_cPlayers_SkinEntry_Ctor_8265BF38(char* pThis, char* pModel, char* pList, int nIndex)
{
    *(void**)pThis = Glob_820E61E8;
    *(char**)(pThis + 0x10) = pModel;
    *(char**)(pThis + 8) = pList;
    *(int*)(pThis + 0xC) = nIndex;
    ++g_n82DE44A8;
    *(int*)(pThis + 4) = 0;
    {
        std::wstring sPrefix(L"vfs://");
        std::wstring sPath = sPrefix + *(std::wstring*)(pModel + 4);
        std::wstring sText;
        sText.assign(sPath, 0, std::wstring::npos);
        sub_8269B3F0(*(int*)(pList + 4), nIndex, sText.c_str());
    }
    XUIFE_U_cObserverSet_Add_826970E0(pList + 0x34, pThis, (void*)&XUIFE_S_GT_cPlayers_SaveSkin_8265C040);
    return pThis;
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
