// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/ControllerSetup/XUIFE_S_CS_cControllerSetup.cpp (raw-offset pass; class not modelled)
// Owner evidence: the controller-setup screen ctor 826317F8 carries XUIFE_S_CS_cControllerSetup.cpp in its allocation asserts and is
// the only caller of the option-row objects (82631C48/82631F58/82632230/82632468) and their handlers below.

#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6928[], Glob_820E61E8[], Glob_820E691C[], Glob_820E6920[];
extern void sub_82627528(void* pThis, int a, void* pParam, int nZero);
extern void sub_8265D338(void* pThis, void* pParam);
extern void sub_82695300(void* pRef);
extern void* sub_82633480(void* pMem, int hParent, void* pScreenRef, void* pArg4);
extern char Glob_820E6904[];  // vtables (retail addresses)
extern char Glob_820E690C[];
extern char Glob_820E6930[];
extern char Glob_820E681C[];
extern char Glob_820E68FC[];
extern char Glob_82697D80[];
extern int g_n82DE44A8;       // instance counter
extern char* XL_SingletonInstance_821FA3D8();
extern void* XUIFE_SingletonInstance_82692260();
extern void sub_82690E78(void* pThis, void* pArg);
extern void sub_82690EE0(void* pThis);
extern void* XUIFE_XUI_cElement_FindChild_82690F68(void* pElement, std::wstring* pName);
extern void* sub_82695410(void* pSingleton, int hChild);
extern void sub_82697E68(void* pThis);
extern void XUIFE_U_cObserverSet_Add_826998C0(void* pSet, void* pObserver, void* pTable);
extern void XUIFE_U_cObserverSet_Remove_82699720(void* pSet, void* pObserver, void* pTable);
extern void sub_8265D598(void* pArg, void* pControl, int nIdx, int nStringId);
extern void sub_826E1D00(int hParent, const wchar_t* pName, int* pOutChild);
extern void sub_8260A250(void* pThis, int n);
extern void sub_8267F660(void* pList, int* pValue);
extern void sub_82419680(void* pThis, int n);
extern void sub_82419FF8();
int gap_8265F7E8(int nA, unsigned nB);
int gap_8265F810(int nA, unsigned nB);
extern void XUIFE_S_CS_cControllerSetup_VibrationSet_826328A8(void* pThis, int nIdx);
extern bool XUIFE_S_CS_cControllerSetup_VibrationGet_82632938();
extern void XUIFE_S_CS_cControllerSetup_InvertSet_826326B8(void* pThis, int nIdx);
extern bool XUIFE_S_CS_cControllerSetup_IsMode1_82632728();
extern void XUIFE_S_CS_cControllerSetup_SetLayout_82632770(void* pThis, int nIdx);
extern bool XUIFE_S_CS_cControllerSetup_IsLayoutNotDefault_82632830();

static inline void VCall0(void* pObj)
{
    (*(void (**)(void*))(*(void**)pObj))(pObj);
}

// shared body of the three option-row constructors below: finds the child control of the screen element and wires the
// observer (this+0x14) to it; returns the control
static char* CtorCommon(char* pThis, int pParent, void* pArg3, const wchar_t* pChildName, void (*pfnA)(), void (*pfnB)())
{
    char* pRef = pThis + 0x14;
    *(void**)(pThis + 4) = 0;
    *(void**)(pThis + 0x10) = 0;
    ++g_n82DE44A8;
    *(void**)(pThis + 0xC) = Glob_820E681C;
    *(unsigned char*)(pThis + 0x1C) = 0;
    *(void**)pRef = Glob_820E6930;
    *(int*)(pThis + 8) = pParent;
    sub_82690E78(pThis + 0xC, pArg3);
    std::wstring sOptions(L"options");
    std::wstring sChild(pChildName);
    int hChild;
    sub_826E1D00(*(int*)(pParent + 4), sChild.c_str(), &hChild);
    void* pSingleton = XUIFE_SingletonInstance_82692260();
    void* pElem = sub_82695410(pSingleton, hChild);
    char* pCtl = (char*)XUIFE_XUI_cElement_FindChild_82690F68(pElem, &sOptions);
    int nOld = *(int*)(pThis + 0x10);
    char local[0x20];
    sub_82697E68(local);
    XUIFE_U_cObserverSet_Add_826998C0(pCtl + 0x5C, local, Glob_82697D80);
    if (local != pRef)
    {
        if (*(unsigned char*)(pThis + 0x1C) != 0)
        {
            XUIFE_U_cObserverSet_Remove_82699720(*(char**)(pThis + 0x18) + 0x5C, pRef, Glob_82697D80);
            *(unsigned char*)(pThis + 0x1C) = 0;
        }
        *(char**)(pThis + 0x18) = pCtl;
        XUIFE_U_cObserverSet_Add_826998C0(pCtl + 0x5C, pRef, Glob_82697D80);
        *(unsigned char*)(pThis + 0x1C) = 1;
        *(unsigned char*)(pThis + 0x1D) = 0;
    }
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 2;
    *(int*)(pThis + 0x28) = nOld;
    *(void**)(pThis + 0x2C) = (void*)pfnA;
    *(void**)(pThis + 0x30) = (void*)pfnB;
    *(char**)(pThis + 0x34) = pThis;
    sub_82690EE0(local);
    return pCtl;
}

// retail 82631C48: PROVISIONAL name; vibration option-row constructor
char* XUIFE_S_CS_cControllerSetup_VibrationRow_Ctor_82631C48(char* pThis, int pParent, void* pArg3, void* pArg4)
{
    *(void**)pThis = Glob_820E6904;
    char* pCtl = CtorCommon(pThis, pParent, pArg3, L"vibration", (void (*)())XUIFE_S_CS_cControllerSetup_VibrationSet_826328A8, (void (*)())XUIFE_S_CS_cControllerSetup_VibrationGet_82632938);
    *(void**)(pThis + 0x38) = (void*)gap_8265F7E8;
    sub_8265D598(pArg4, pCtl, 0, 0x3F3);
    sub_8265D598(pArg4, pCtl, 1, 0x3F4);
    return pThis;
}

// retail 82631F58: PROVISIONAL name; control-layout option-row constructor (note the string ids are registered in the
// opposite index order to its siblings)
char* XUIFE_S_CS_cControllerSetup_LayoutRow_Ctor_82631F58(char* pThis, int pParent, void* pArg3, void* pArg4)
{
    *(void**)pThis = Glob_820E690C;
    char* pCtl = CtorCommon(pThis, pParent, pArg3, L"layout", (void (*)())XUIFE_S_CS_cControllerSetup_SetLayout_82632770, (void (*)())XUIFE_S_CS_cControllerSetup_IsLayoutNotDefault_82632830);
    *(void**)(pThis + 0x38) = (void*)gap_8265F810;
    sub_8265D598(pArg4, pCtl, 1, 0x3F7);
    sub_8265D598(pArg4, pCtl, 0, 0x3F8);
    return pThis;
}

// retail 82632230: PROVISIONAL name; invert-look option-row constructor
char* XUIFE_S_CS_cControllerSetup_InvertRow_Ctor_82632230(char* pThis, int pParent, void* pArg3, void* pArg4)
{
    *(void**)pThis = Glob_820E6904;
    char* pCtl = CtorCommon(pThis, pParent, pArg3, L"invert", (void (*)())XUIFE_S_CS_cControllerSetup_InvertSet_826326B8, (void (*)())XUIFE_S_CS_cControllerSetup_IsMode1_82632728);
    *(void**)(pThis + 0x38) = (void*)gap_8265F7E8;
    sub_8265D598(pArg4, pCtl, 0, 0x3F5);
    sub_8265D598(pArg4, pCtl, 1, 0x3F6);
    return pThis;
}

// retail 82632468: PROVISIONAL name; constructor of the button-list object, pushes 15 button ids into its list at +0x30
char* XUIFE_S_CS_cControllerSetup_ButtonList_Ctor_82632468(char* pThis)
{
    *(void**)pThis = Glob_820E68FC;
    *(int*)(pThis + 4) = 0;
    ++g_n82DE44A8;
    sub_8260A250(pThis + 8, 1);
    char* pList = pThis + 0x30;
    *(int*)(pList + 4) = 0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    static const int s_aIds[15] = { 0x10C, 0x10D, 0x10A, 0x10B, 0x109, 0x108, 0x10F, 0x10E, 0x110, 0x112, 0x106, 0x107, 0x104, 0x105, 0x100 };
    for (int i = 0; i < 15; ++i)
    {
        int nId = s_aIds[i];
        sub_8267F660(pList, &nId);
    }
    return pThis;
}

// retail 82632938: PROVISIONAL name; vibration-row getter, true unless the setting at +0x25C is 3
bool XUIFE_S_CS_cControllerSetup_VibrationGet_82632938()
{
    return *(int*)(XL_SingletonInstance_821FA3D8() + 0x25C) != 3;
}

// retail 826328A8: PROVISIONAL name; vibration-row setter (idx 0 -> 3, idx 1 -> 0)
void XUIFE_S_CS_cControllerSetup_VibrationSet_826328A8(void* pThis, int nIdx)
{
    bool bOn;
    if (nIdx == 0)
        bOn = true;
    else
    {
        if (nIdx != 1)
            return;
        bOn = false;
    }
    char* pSingleton = XL_SingletonInstance_821FA3D8();
    *(int*)(pSingleton + 0x25C) = bOn ? 3 : 0;
    VCall0(pSingleton + 0x1E0);
    VCall0((char*)pThis + 8);
}

// retail 826326B8: PROVISIONAL name; invert-row setter (idx 0/1 passed to the object at singleton+0x144)
void XUIFE_S_CS_cControllerSetup_InvertSet_826326B8(void* pThis, int nIdx)
{
    int nVal;
    if (nIdx == 0)
        nVal = 0;
    else
    {
        if (nIdx != 1)
            return;
        nVal = 1;
    }
    sub_82419680(XL_SingletonInstance_821FA3D8() + 0x144, nVal);
    VCall0((char*)pThis + 8);
}

// retail 82632770: PROVISIONAL name; layout-row setter (idx 0 -> mode 1, idx 1 -> mode 0)
void XUIFE_S_CS_cControllerSetup_SetLayout_82632770(void* pThis, int nIdx)
{
    int nMode;
    if (nIdx == 0)
        nMode = 1;
    else
    {
        if (nIdx != 1)
            return;
        nMode = 0;
    }
    char* pSingleton = XL_SingletonInstance_821FA3D8();
    *(int*)(pSingleton + 0x6C8) = 0;
    VCall0(pSingleton + 0x624);
    pSingleton = XL_SingletonInstance_821FA3D8();
    int nCur = (*(int*)(pSingleton + 0x430) == 0 || *(int*)(pSingleton + 0x430) != 1) ? 0 : 1;
    if (nMode != nCur)
    {
        if (nMode == 0 || nMode != 1)
            *(int*)(pSingleton + 0x430) = 0;
        else
            *(int*)(pSingleton + 0x430) = 1;
        VCall0(pSingleton + 0x3B4);
        sub_82419FF8();
    }
    VCall0((char*)pThis + 8);
}

// retail 82632830: PROVISIONAL name; layout-row getter
bool XUIFE_S_CS_cControllerSetup_IsLayoutNotDefault_82632830()
{
    char* pSingleton = XL_SingletonInstance_821FA3D8();
    bool bCur = !(*(int*)(pSingleton + 0x430) == 0 || *(int*)(pSingleton + 0x430) != 1);
    if (bCur && *(int*)(XL_SingletonInstance_821FA3D8() + 0x6C8) == 0)
        return false;
    XL_SingletonInstance_821FA3D8();
    return true;
}

static inline void SetRefSlot(char* pSlot, char* pObj)
{
    sub_82695300(pSlot);
    *(char**)(pSlot + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
}

// retail 826317F8: PROVISIONAL name; screen constructor (virtual base at +4). Looks up the "footer" child (+0xB8), then builds the
// button list and the invert / vibration / (82633480 row) / layout rows into the ref-counted slots at +0x88..+0xA8
#define CS_NEW(SIZE, LINE) new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/ControllerSetup/XUIFE_S_CS_cControllerSetup.cpp", LINE) char[SIZE]
void* XUIFE_S_CS_cControllerSetup_Ctor_826317F8(char* pThis, int a, char* pParam)
{
    char* pListSlot = pThis + 0x88;
    char* pInvertSlot = pThis + 0x90;
    char* pVibrationSlot = pThis + 0x98;
    char* pLayoutSlot = pThis + 0xA0;
    char* pRow4Slot = pThis + 0xA8;
    char* pTabs = pThis + 0xB0;
    HXUIOBJ hChild = 0;
    *(void**)(pThis + 4) = Glob_820E6928;
    *(void**)(pThis + 0xF4) = Glob_820E61E8;
    *(int*)(pThis + 0xF8) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pParam, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6920;
    *(void**)pListSlot = Glob_820E681C;
    *(int*)(pListSlot + 4) = 0;
    *(void**)pInvertSlot = Glob_820E681C;
    *(int*)(pInvertSlot + 4) = 0;
    *(void**)pVibrationSlot = Glob_820E681C;
    *(int*)(pVibrationSlot + 4) = 0;
    *(void**)pLayoutSlot = Glob_820E681C;
    *(int*)(pLayoutSlot + 4) = 0;
    *(void**)pRow4Slot = Glob_820E681C;
    *(int*)(pRow4Slot + 4) = 0;
    sub_8265D338(pTabs, pParam);
    {
        std::wstring sName(L"footer");
        XuiElementGetChildById(*(HXUIOBJ*)(pParam + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0xB8) = sub_82695410(XUIFE_SingletonInstance_82692260(), (int)hChild);
    }
    char* pObj = 0;
    char* pMem = CS_NEW(0x40, 0x2D);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_CS_cControllerSetup_ButtonList_Ctor_82632468(pMem);
    SetRefSlot(pListSlot, pObj);
    pObj = 0;
    pMem = CS_NEW(0x3C, 0x2E);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_CS_cControllerSetup_InvertRow_Ctor_82632230(pMem, *(int*)(pThis + 0x84), pListSlot, pTabs);
    SetRefSlot(pInvertSlot, pObj);
    pObj = 0;
    pMem = CS_NEW(0x3C, 0x2F);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_CS_cControllerSetup_VibrationRow_Ctor_82631C48(pMem, *(int*)(pThis + 0x84), pListSlot, pTabs);
    SetRefSlot(pVibrationSlot, pObj);
    pObj = 0;
    pMem = CS_NEW(0x44, 0x30);
    if (pMem != 0)
        pObj = (char*)sub_82633480(pMem, *(int*)(pThis + 0x84), pListSlot, pTabs);
    SetRefSlot(pRow4Slot, pObj);
    pObj = 0;
    pMem = CS_NEW(0x3C, 0x31);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_CS_cControllerSetup_LayoutRow_Ctor_82631F58(pMem, *(int*)(pThis + 0x84), pListSlot, pTabs);
    SetRefSlot(pLayoutSlot, pObj);
    char* pVt = (char*)(*(int*)(pThis + 0x8C) + 8);
    (*(void (**)(void*))(**(int**)pVt))(pVt);
    return pThis;
}

// retail 8265F7E8 (PROVISIONAL name): three-way compare on the second argument (0 -> 0, 1 -> 1, else -1); stored at +0x38
int gap_8265F7E8(int nA, unsigned nB)
{
    if (nB < 1)
        return 0;
    if (nB == 1)
        return 1;
    return -1;
}

// retail 8265F810 (PROVISIONAL name): reversed variant of the compare above (0 -> 1, 1 -> 0, else -1)
int gap_8265F810(int nA, unsigned nB)
{
    if (nB < 1)
        return 1;
    if (nB == 1)
        return 0;
    return -1;
}
