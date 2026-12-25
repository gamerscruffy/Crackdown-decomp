// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cPlayerStatistics.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 8264D5C8 allocates the per-statistic row objects with this assert path (line 0x46); the 0x18-byte
// list holder (line 0x61) uses the cScreen.cpp path (inlined cScreen helper); made by MakeScreenObject_82690080
#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6550[], Glob_820E61E8[], Glob_820E691C[], Glob_820E6548[], Glob_820E681C[], Glob_820E6378[]; // vtables (retail addresses)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern unsigned g_n835D88CC, g_n835D88C4;                      // function-local static guard words (bit 0 = initialised)
extern char* g_p835D88C8;                                      // retail 835D88C8 (XUIFE_U_cSingleton, statistic list A)
extern char* g_p835D88C0;                                      // retail 835D88C0 (XUIFE_U_cSingleton, statistic list B)
extern void* XUIFE_S_ROH_cScreen_Ctor_8264DB78(char* pThis, int a, int b);
extern void XUIFE_S_ROH_cScreen_CreateScrollBox_8264DEB8(char* pThis);
extern char* XUIFE_SingletonInstance_8268E4A8();
extern char* XUIFE_SingletonInstance_824700E8();
extern void* XUIFE_GetTitleElement_8264E048(char* pThis);
extern void sub_82692990(void* pTitle, int nStringId);
extern char* sub_826197F8(void* pMem);
extern char* sub_8261A0B8(void* pMem);
extern void* Linear_8264D9E0(void* pMem, void* pStatistic);
extern void sub_82695300(void* pRef);
extern void sub_826804D0(void* pVec, void* pRef);              // vector push_back of a ref
extern char* XUIFE_SingletonInstance_82691EE0();
extern void sub_82682EF0(void* pList, void* pWhere, void* pValue); // std::list<T*>::_Insert

#define ROH_STATS_PATH "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cPlayerStatistics.cpp"
#define ROH_SCREEN_PATH "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp"
#define SINGLETON_PATH "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h"

// selector shared by the title and the list choice (0, 1, or 2+)
static int GetMode()
{
    char* pSettings = XUIFE_SingletonInstance_8268E4A8();
    if (pSettings[0xC] != 0)
        return *(int*)(pSettings + 0x10);
    unsigned v = *(unsigned*)(XUIFE_SingletonInstance_824700E8() + 8);
    if (v < 1)
        return 1;
    return v < 3 ? 0 : 1;
}

// retail 8264D5C8: PROVISIONAL name; screen constructor (virtual base at +4). Sets the title from the mode, then for every statistic
// in the mode's statistic list builds a row object and appends it to the row vector (held through the ref at +0x98), and finally
// creates the scroll box
void* XUIFE_S_ROH_cPlayerStatistics_Ctor_8264D5C8(char* pThis, int a, int b)
{
    struct { void* m_pVtbl; char* m_pObj; } ref;
    char* pRef98 = pThis + 0x98;
    *(void**)(pThis + 4) = Glob_820E6550;
    *(void**)(pThis + 0x198) = Glob_820E61E8;
    *(int*)(pThis + 0x19C) = 0;
    ++g_n82DE44A8;
    XUIFE_S_ROH_cScreen_Ctor_8264DB78(pThis, a, b);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6548;
    int nMode = GetMode();
    if (nMode >= 1)
    {
        if (nMode == 1)
            sub_82692990(XUIFE_GetTitleElement_8264E048(pThis), 0x26E);
    }
    else
        sub_82692990(XUIFE_GetTitleElement_8264E048(pThis), 0x26D);

    char* pList = 0;
    nMode = GetMode();
    if (nMode < 1)
    {
        char* pObj;
        if ((g_n835D88C4 & 1) == 0)
        {
            g_n835D88C4 |= 1;
            char* pMem = new ((eMemType)52, SINGLETON_PATH, 0x33) char[0x14];
            pObj = pMem != 0 ? sub_8261A0B8(pMem) : 0;
            g_p835D88C0 = pObj;
        }
        else
            pObj = g_p835D88C0;
        if (pObj != 0)
            pList = pObj + 4;
    }
    else if (nMode == 1)
    {
        char* pObj;
        if ((g_n835D88CC & 1) == 0)
        {
            g_n835D88CC |= 1;
            char* pMem = new ((eMemType)52, SINGLETON_PATH, 0x33) char[0x14];
            pObj = pMem != 0 ? sub_826197F8(pMem) : 0;
            g_p835D88C8 = pObj;
        }
        else
            pObj = g_p835D88C8;
        if (pObj != 0)
            pList = pObj + 4;
    }

    // ORIGINAL BUG: for mode > 1 (or a failed singleton allocation) pList stays null and is dereferenced below
    char* pCur = *(char**)(pList + 4);
    while (*(char**)(pList + 8) != pCur)
    {
        ref.m_pVtbl = Glob_820E681C;
        char* pMem = new ((eMemType)52, ROH_STATS_PATH, 0x46) char[0x54];
        char* pItem = pMem != 0 ? (char*)Linear_8264D9E0(pMem, pCur) : 0;
        ref.m_pObj = pItem;
        if (pItem != 0)
            ++*(int*)(pItem + 4);
        if (*(int*)(pThis + 0x9C) == 0)
        {
            char* pHolder;
            pMem = new ((eMemType)52, ROH_SCREEN_PATH, 0x61) char[0x18];
            if (pMem != 0)
            {
                *(int*)(pMem + 0xC) = 0;
                *(int*)(pMem + 0x10) = 0;
                *(int*)(pMem + 0x14) = 0;
                *(int*)(pMem + 4) = 0;
                *(void**)pMem = Glob_820E6378;
                ++g_n82DE44A8;
                pHolder = pMem;
            }
            else
                pHolder = 0;
            sub_82695300(pRef98);
            *(char**)(pRef98 + 4) = pHolder;
            if (pHolder != 0)
                ++*(int*)(pHolder + 4);
        }
        sub_826804D0(*(char**)(pThis + 0x9C) + 8, &ref);
        if (pItem != 0)
        {
            if (--*(int*)(pItem + 4) == 0)
            {
                char* pDel = pItem;
                char* pL = XUIFE_SingletonInstance_82691EE0() + 4;
                sub_82682EF0(pL, *(char**)(pL + 4), &pDel);
                ref.m_pObj = 0;
            }
        }
        pCur += 8;
    }
    XUIFE_S_ROH_cScreen_CreateScrollBox_8264DEB8(pThis);
    return pThis;
}
