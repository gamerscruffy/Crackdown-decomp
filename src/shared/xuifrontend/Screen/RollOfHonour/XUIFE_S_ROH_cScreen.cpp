// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern char Glob_820E691C[];
extern char Glob_820E6528[];
extern char Glob_820E68C0[];
extern char Glob_820E6514[];
extern void sub_82627528(void* pThis, int a, void* pB, int c);
extern void sub_8261E7B8(void* pThis, int a);
extern void sub_82680178(void* pThis, int a);
extern int Linear_826270D8(int p0, int p1);
extern void sub_82695370(void* pThis);
extern void* sub_8264E0C8(void* pMem, int a, void* pB, void* pC, int d);
extern char Glob_820E6380[];
extern char Glob_820E6378[];

// retail 8264DB78: PROVISIONAL name; screen constructor with four embedded lists, holds a ref to a 0x7C-byte child
void* XUIFE_S_ROH_cScreen_Ctor_8264DB78(char* pThis, int a, int b)
{
    char* pChild = 0;
    sub_82627528(pThis, a, (void*)b, 0);
    char* pRef = pThis + 0xA0;
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6528;
    *(void**)(pThis + 0x88) = Glob_820E68C0;
    *(int*)(pThis + 0x8C) = 0;
    *(void**)(pThis + 0x90) = Glob_820E681C;
    *(int*)(pThis + 0x94) = 0;
    *(void**)(pThis + 0x98) = Glob_820E681C;
    *(int*)(pThis + 0x9C) = 0;
    *(void**)pRef = Glob_820E681C;
    *(int*)(pRef + 4) = 0;
    sub_8261E7B8(pThis + 0xA8, 1);
    sub_82680178(pThis + 0xFC, 1);
    sub_8261E7B8(pThis + 0x120, 1);
    sub_82680178(pThis + 0x174, 1);
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp", 0x32) char[0x7C];
    if (pMem != 0)
    {
        Linear_826270D8((int)pMem, b);
        *(void**)pMem = Glob_820E6514;
        pChild = pMem;
    }
    sub_82695300(pRef);
    *(char**)(pRef + 4) = pChild;
    if (pChild != 0)
        ++*(int*)(pChild + 4);
    return pThis;
}

// retail 8264DEB8: PROVISIONAL name; lazily creates the two ref'd helper objects and the "Scroll Box" child screen
void XUIFE_S_ROH_cScreen_CreateScrollBox_8264DEB8(char* pThis)
{
    char* pBox = 0;
    if (*(int*)(pThis + 0x94) == 0)
    {
        char* p = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp", 0x6B) char[8];
        if (p != 0)
        {
            *(int*)(p + 4) = 0;
            ++g_n82DE44A8;
            *(void**)p = Glob_820E6380;
        }
        sub_82695300(pThis + 0x90);
        *(char**)(pThis + 0x94) = p;
        if (p != 0)
            ++*(int*)(p + 4);
    }
    if (*(int*)(pThis + 0x9C) == 0)
    {
        char* p = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp", 0x6F) char[0x18];
        if (p != 0)
        {
            *(int*)(p + 0xC) = 0;
            ++g_n82DE44A8;
            *(int*)(p + 0x10) = 0;
            *(int*)(p + 0x14) = 0;
            *(int*)(p + 4) = 0;
            *(void**)p = Glob_820E6378;
        }
        sub_82695300(pThis + 0x98);
        *(char**)(pThis + 0x9C) = p;
        if (p != 0)
            ++*(int*)(p + 4);
    }
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cScreen.cpp", 0x72) char[0x234];
    if (pMem != 0)
        pBox = (char*)sub_8264E0C8(pMem, *(int*)(pThis + 0x84), pThis + 0x98, pThis + 0x90, 1);
    sub_82695370(pThis + 0x88);
    *(char**)(pThis + 0x8C) = pBox;
    if (pBox != 0)
    {
        char* pCounter = pBox + *(int*)(*(int*)pBox + 4) + 4;
        ++*(int*)pCounter;
    }
}

extern char* g_pUnknown835AA884;
extern void cScroller_Update_8264EA78(char* pThis);
extern void sub_8264E798(void* pThis);

// retail 8264E750 PROVISIONAL name: per-frame update thunk entered through the secondary base at +0x228; runs the scroller while the Roll of Honour config instance exists
void XUIFE_S_ROH_cScreen_Update_8264E750(char* pThis)
{
    if (g_pUnknown835AA884 != 0)
    {
        char* pScreen = pThis - 0x228;
        cScroller_Update_8264EA78(pScreen);
        sub_8264E798(pScreen);
    }
}
