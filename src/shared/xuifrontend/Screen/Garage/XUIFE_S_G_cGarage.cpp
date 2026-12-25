// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Garage/XUIFE_S_G_cGarage.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82641DB8 allocates with this assert path (z:\rtw\...\Screen/Garage/XUIFE_S_G_cGarage.cpp, line 0x8C);
// strings L"footer" and L"backButton"; made by MakeScreenObject_8268ECE0
#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E5F7C[], Glob_820E61E8[], Glob_820E691C[], Glob_820E5F74[], Glob_820E5F84[]; // vtables (retail addresses)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern char* g_p82DE40A8;                                      // retail 82DE40A8 (HUD)
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_8265D338(void* pThis, void* pParam);           // retail 8265D338
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pSingleton, HXUIOBJ hChild);
extern void* XUIFE_S_G_cGarage_ButtonCtor_82641B00(char* pThis, char* pParam, unsigned nIndex, void* pTabSet);
extern void sub_8268CFE0(void* pRef);                          // retail 8268CFE0 (ref release)
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern void XUIFE_U_cObserverSet_Add_82696898(void* pSet, void* pOwner, unsigned long long pmf, unsigned long long nZero); // retail 82696898
extern void sub_82642098();                                    // retail 82642098 (observer handler, member-function pointer {fn, 0})
extern void sub_8258D0F0(void* pHud, void* pMsg);              // cHud::PostMessage

extern void XUIFE_U_cObserverSet_Add_82695E68(char* pSet, void* pOwner); // XUIFE_U_cObserverSet.cpp (handler 82641C80 baked in)
extern void sub_8265D630(void* pThis, void* pChild, int nValue); // retail 8265D630

// retail 82641B00: PROVISIONAL name; constructor of the vehicle-class button (index 0 truck, 1 SUV, 2 sportscar): finds its child
// element by name (+0xC), observes it, and registers it with the tab set under id 0x3B1 + nIndex
void* XUIFE_S_G_cGarage_ButtonCtor_82641B00(char* pThis, char* pParam, unsigned nIndex, void* pTabSet)
{
    *(void**)pThis = Glob_820E61E8;
    *(int*)(pThis + 4) = 0;
    *(unsigned*)(pThis + 8) = nIndex;
    ++g_n82DE44A8;
    std::wstring sName;
    if (nIndex < 1)
        sName.assign(std::wstring(L"truckButton"), 0, std::wstring::npos);
    else if (nIndex == 1)
        sName.assign(std::wstring(L"SUVButton"), 0, std::wstring::npos);
    else
    {
        if (nIndex >= 3)
            return pThis;
        sName.assign(std::wstring(L"sportscarButton"), 0, std::wstring::npos);
    }
    char* pChild = (char*)XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    *(char**)(pThis + 0xC) = pChild;
    XUIFE_U_cObserverSet_Add_82695E68(pChild + 0x34, pThis);
    int nId;
    if (nIndex < 1)
        nId = 0x3B1;
    else if (nIndex == 1)
        nId = 0x3B2;
    else
    {
        if (nIndex >= 3)
            return pThis;
        nId = 0x3B3;
    }
    char* pChild2 = *(char**)(pThis + 0xC);
    sub_8265D630(pTabSet, pChild2 != 0 ? pChild2 + 4 : 0, nId);
    return pThis;
}

extern char* g_p82DE3EA8;                                      // retail 82DE3EA8 (unmodeled global object; non-null while loading)
extern char* g_pUnknown82DE3F3C;                               // retail 82DE3F3C (unmodeled global object)
extern char* XUIFE_SingletonInstance_8268CF30();               // screen-entry list singleton (12-byte entries at +8..+0xC)
extern void sub_8267F0E8(void* pOut, void* pList, void* pEntry);
extern void sub_82695300(void* pRef);
extern char Glob_820E681C[];
extern char* XUIFE_SingletonInstance_823508F8();
extern void XUIFE_S_cScreenManager_PopScreens_826282F8(void* pThis, int nCount);

// shared body of the two button handlers: either flags the loading object (+0x1C, byte +0x97 = value | mode << 6) or finds the
// entry of the current screen in the list, takes a ref to its object and calls virtual slot nSlot on it (after removing it)
#define GARAGE_HANDLER_BODY(MODEVAL, SLOT, SLOTARG)                                                             \
    if (g_p82DE3EA8 != 0)                                                                                       \
    {                                                                                                           \
        char* pLoading = g_p82DE3EA8;                                                                           \
        pLoading[0x1C] = 1;                                                                                     \
        pLoading[0x97] = (char)((*(int*)(g_pUnknown82DE3F3C + 0x1710) << 6) | (MODEVAL));                       \
    }                                                                                                           \
    else                                                                                                        \
    {                                                                                                           \
        char* pEntry = *(char**)(XUIFE_SingletonInstance_8268CF30() + 8);                                       \
        while (*(char**)(XUIFE_SingletonInstance_8268CF30() + 0xC) != pEntry)                                   \
        {                                                                                                       \
            if (*(char**)pEntry == g_pUnknown82DE3F3C)                                                          \
            {                                                                                                   \
                struct { char* m_pKey; void* m_pVtbl; char* m_pObj; } ref;                                      \
                char aErase[0xC];                                                                               \
                char* pObj = *(char**)(pEntry + 8);                                                             \
                ref.m_pKey = *(char**)pEntry;                                                                   \
                if (pObj != 0)                                                                                  \
                    ++*(int*)(pObj + 4);                                                                        \
                ref.m_pObj = pObj;                                                                              \
                sub_8267F0E8(aErase, XUIFE_SingletonInstance_8268CF30() + 4, pEntry);                           \
                (*(void (**)(void*, int))(*(int*)pObj + (SLOT)))(pObj, SLOTARG);                                \
                ref.m_pVtbl = Glob_820E681C;                                                                    \
                sub_82695300(&ref.m_pVtbl);                                                                     \
                break;                                                                                          \
            }                                                                                                   \
            pEntry += 0xC;                                                                                      \
        }                                                                                                       \
    }                                                                                                           \
    XUIFE_S_cScreenManager_PopScreens_826282F8(XUIFE_SingletonInstance_823508F8(), 1);                          \
    return 1;

// retail 82641C80: PROVISIONAL name; button handler (index at +8): selects vehicle class nIndex, then pops the screen
int XUIFE_S_G_cGarage_ButtonSelect_82641C80(char* pThis)
{
    GARAGE_HANDLER_BODY(*(int*)(pThis + 8) + 1, 8, *(int*)(pThis + 8))
}

// retail 82641DB8: PROVISIONAL name; screen constructor (virtual base at +4). Looks up the "footer" child (+0xCC), builds
// three 0x10-byte button objects (truck/SUV/sportscar) into the array at +0x90, looks up "backButton" (+0xC0), observes it and
// posts message 0x10 to the HUD
void* XUIFE_S_G_cGarage_Ctor_82641DB8(char* pThis, int a, char* pParam)
{
    HXUIOBJ hChild = 0;
    char* pArray = pThis + 0x90;
    char* pTabs = pThis + 0xC4;
    *(void**)(pThis + 4) = Glob_820E5F7C;
    *(void**)(pThis + 0x110) = Glob_820E61E8;
    *(int*)(pThis + 0x114) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pParam, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E5F74;
    *(char**)pArray = pArray + 0x10;
    sub_8265D338(pTabs, pParam);
    {
        std::wstring sName(L"footer");
        XuiElementGetChildById(*(HXUIOBJ*)(pParam + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0xCC) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    }
    for (unsigned i = 0; i < 3; ++i)
    {
        struct { void* m_pVtbl; char* m_pObj; } ref;
        char* pObj = 0;
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Garage/XUIFE_S_G_cGarage.cpp", 0x8C) char[0x10];
        if (pMem != 0)
            pObj = (char*)XUIFE_S_G_cGarage_ButtonCtor_82641B00(pMem, pParam, i, pTabs);
        ref.m_pObj = pObj;
        ref.m_pVtbl = Glob_820E5F84;
        if (pObj != 0)
            ++*(int*)(pObj + 4);
        char** pSlot = *(char***)pArray;
        if (pSlot != 0)
        {
            pSlot[0] = Glob_820E5F84;
            pSlot[1] = 0;
            if (pObj == 0)
                pSlot[1] = 0;
            else
            {
                pSlot[1] = pObj;
                ++*(int*)(pObj + 4);
            }
        }
        *(char**)pArray += 8;
        sub_8268CFE0(&ref);
    }
    {
        std::wstring sName(L"backButton");
        *(void**)(pThis + 0xC0) = XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    }
    XUIFE_U_cObserverSet_Add_82696898(*(char**)(pThis + 0xC0) + 0x34, pThis, (unsigned long long)(unsigned)&sub_82642098 << 32, 0);
    int aMsg[2];
    aMsg[0] = 0x10;
    aMsg[1] = 0;
    sub_8258D0F0(g_p82DE40A8, aMsg);
    return pThis;
}

// retail 82642098: PROVISIONAL name; back-button handler: like 82641C80 with mode 4 and virtual slot 0xC, then pops the screen
int XUIFE_S_G_cGarage_BackSelect_82642098(char* pThis)
{
    GARAGE_HANDLER_BODY(4, 0xC, 0)
}

extern char* XUIFE_SingletonInstance_82691EE0();
extern void XUIFE_S_cScreenManager_Navigate_82628918(char* pThis, int nScreen, int a, int bFlag, char* pReq);
extern void sub_82682EF0(void* pList, int nHint, void* pRef);  // list _Insert (free list)
extern void sub_8267EFC8(void* pList, void* pRef);             // screen-entry list insert

// retail 82641888: PROVISIONAL name; (called from 824F86F8, XUIFE_S_G_cGarage.h) registers pObj under nKey in the screen-entry list
// unless already present; if nKey is the garage key (82DE3F3C) navigates to screen 0x40
void XUIFE_S_G_cGarage_Register_82641888(char* pObj, unsigned nKey)
{
    char* pEntry = *(char**)(XUIFE_SingletonInstance_8268CF30() + 8);
    while (*(char**)(XUIFE_SingletonInstance_8268CF30() + 0xC) != pEntry)
    {
        if (*(unsigned*)pEntry == nKey)
            return;
        pEntry += 0xC;
    }
    struct { unsigned m_nKey; void* m_pVtbl; char* m_pObj; } ref;
    ref.m_nKey = nKey;
    ref.m_pObj = pObj;
    ref.m_pVtbl = Glob_820E681C;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
    sub_8267EFC8(XUIFE_SingletonInstance_8268CF30() + 4, &ref);
    if (nKey == (unsigned)g_pUnknown82DE3F3C)
        XUIFE_S_cScreenManager_Navigate_82628918(XUIFE_SingletonInstance_823508F8(), 0x40, 0, 0, 0);
    if (ref.m_pObj != 0)
    {
        if (--*(int*)(ref.m_pObj + 4) == 0)
        {
            char* pObj2 = ref.m_pObj;
            char* pPool = XUIFE_SingletonInstance_82691EE0();
            sub_82682EF0(pPool + 4, *(int*)(pPool + 4 + 4), &pObj2);
        }
    }
}

// retail 826419A0: PROVISIONAL name; unregisters nKey: calls virtual slot 0xC of its entry object and erases the entry; if nKey is
// the garage key and the top screen on the manager stack is screen 0x40, pops it
void XUIFE_S_G_cGarage_Unregister_826419A0(unsigned nKey)
{
    char aErase[0xC];
    char* pEntry = *(char**)(XUIFE_SingletonInstance_8268CF30() + 8);
    while (*(char**)(XUIFE_SingletonInstance_8268CF30() + 0xC) != pEntry)
    {
        if (*(unsigned*)pEntry == nKey)
        {
            char* pObj = *(char**)(pEntry + 8);
            (*(void (**)(void*))(*(int*)pObj + 0xC))(pObj);
            sub_8267F0E8(aErase, XUIFE_SingletonInstance_8268CF30() + 4, pEntry);
            break;
        }
        pEntry += 0xC;
    }
    if (nKey == (unsigned)g_pUnknown82DE3F3C)
    {
        char* pMgr = XUIFE_SingletonInstance_823508F8();
        int nCount = 0;
        if (*(int*)(pMgr + 0x28) != 0)
            nCount = (*(int*)(pMgr + 0x2C) - *(int*)(pMgr + 0x28)) / 0xC;
        bool bTop = nCount != 0 && *(int*)(*(int*)(pMgr + 0x2C) - 4) != 0;
        if (bTop && *(int*)(*(int*)(*(int*)(XUIFE_SingletonInstance_823508F8() + 0x2C) - 4) + 0x80) == 0x40)
            XUIFE_S_cScreenManager_PopScreens_826282F8(XUIFE_SingletonInstance_823508F8(), 1);
    }
}

// retail 82642240: PROVISIONAL name; consumer of the loading-object byte +0x96 that the Garage handlers (82641C80/82642098) store at
// +0x97: bits 0-2 = mode (1..3 vehicle class, 4 back), bits 6-7 = screen index matched against entry object +0x1710. Calls virtual
// slot 8 (class index) or slot 0xC on the matching entry's object
void XUIFE_S_G_cGarage_ResumeSelect_82642240()
{
    if (g_p82DE3EA8 == 0)
        return;
    unsigned char nByte = (unsigned char)g_p82DE3EA8[0x96];
    g_p82DE3EA8[0x96] = 0;
    if (nByte == 0)
        return;
    unsigned nClass = (unsigned)(nByte & 7) - 1;
    unsigned nWant = nByte >> 6;
    char* pEntry = *(char**)(XUIFE_SingletonInstance_8268CF30() + 8);
    while (*(char**)(XUIFE_SingletonInstance_8268CF30() + 0xC) != pEntry)
    {
        if (*(unsigned*)(*(char**)pEntry + 0x1710) == nWant)
        {
            struct { char* m_pKey; void* m_pVtbl; char* m_pObj; } ref;
            char aErase[0xC];
            char* pObj = *(char**)(pEntry + 8);
            if (pObj != 0)
                ++*(int*)(pObj + 4);
            ref.m_pObj = pObj;
            sub_8267F0E8(aErase, XUIFE_SingletonInstance_8268CF30() + 4, pEntry);
            if (nClass < 3)
                (*(void (**)(void*, unsigned))(*(int*)pObj + 8))(pObj, nClass);
            else
                (*(void (**)(void*))(*(int*)pObj + 0xC))(pObj);
            ref.m_pVtbl = Glob_820E681C;
            sub_82695300(&ref.m_pVtbl);
            return;
        }
        pEntry += 0xC;
    }
}
