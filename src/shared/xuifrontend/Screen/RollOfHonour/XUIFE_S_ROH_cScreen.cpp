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
