// XUIFE_S_cScreen.h inlines (raw-offset pass; file tail of the new() path string is a guess, retail dump is truncated)
#include "fundamental/Memory.h"

extern char Glob_820E61B8[]; // vtables (retail addresses)
extern char Glob_820E61E8[];
extern char Glob_820E67A0[];
extern char Glob_820E6794[];
extern char Glob_820E679C[];
extern char Glob_820E678C[];
extern int g_n82DE44A8;      // instance counter
extern void sub_82679B78(void* pThis, int a, void* pB, int c);

// retail 8268E7C0: PROVISIONAL name; allocate and construct a 0xF4-byte screen (virtual base at +0x4)
void* XUIFE_S_cScreen_Create_8268E7C0(char* pOwner, void* pArg)
{
    char* p = new ((eMemType)52, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xF8) char[0xF4];
    if (p == 0)
        return 0;
    *(void**)(p + 4) = Glob_820E61B8;
    *(void**)(p + 0x8C) = Glob_820E67A0;
    *(void**)(p + 0xEC) = Glob_820E61E8;
    *(int*)(p + 0xF0) = 0;
    g_n82DE44A8 = g_n82DE44A8 + 1;
    sub_82679B78(p, *(int*)(pOwner + 4), pArg, 0);
    *(void**)(p + 0) = Glob_820E6794;
    *(void**)(p + 0x88) = Glob_820E679C;
    char* pVBase = p + *(int*)(*(int*)(p + 4) + 4);
    *(void**)(pVBase + 4) = Glob_820E678C;
    return p;
}

extern char Glob_820E60CC[];
extern char Glob_820E691C[];
extern char Glob_820E60C4[];
extern void sub_82627528(void* pThis, int a, void* pB, int c);

// retail 8268EE30: PROVISIONAL name; allocate and construct a 0x90-byte screen (virtual base at +0x4)
void* XUIFE_S_cScreen_Create2_8268EE30(char* pOwner, void* pArg)
{
    char* p = new ((eMemType)52, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cScreen.h", 0xF8) char[0x90];
    if (p == 0)
        return 0;
    *(void**)(p + 4) = Glob_820E60CC;
    *(int*)(p + 0x8C) = 0;
    *(void**)(p + 0x88) = Glob_820E61E8;
    g_n82DE44A8 = g_n82DE44A8 + 1;
    sub_82627528(p, *(int*)(pOwner + 4), pArg, 0);
    *(void**)(p + 0) = Glob_820E691C;
    char* pVBase = p + *(int*)(*(int*)(p + 4) + 4);
    *(void**)(pVBase + 4) = Glob_820E60C4;
    return p;
}
