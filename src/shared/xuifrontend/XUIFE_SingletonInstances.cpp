// Lazily created XUIFrontend singleton accessors (XUIFE_U_cSingleton.h line 51, eMem 0x34). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_82626A00(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D47C4;
extern void* g_SingletonInstance_835D47C0;

// retail 8232EA18
// ORIGINAL form is a static-local-style lazy init; 2-word scheduling diff (lis/li order) in the null branch left functional.
void* XUIFE_SingletonInstance_8232EA18()
{
    if (!(g_SingletonGuard_835D47C4 & 1))
    {
        g_SingletonGuard_835D47C4 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xB0];
        void* pNew;
        if (pMem)
            pNew = sub_82626A00(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D47C0 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D47C0;
}
