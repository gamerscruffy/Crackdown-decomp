// Lazily created XUIFE singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_8261B780(void* pThis);
extern unsigned g_SingletonGuard_835D3AC8;
extern void* g_SingletonInstance_835D3AC4;
extern void* sub_82652820(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D8924;
extern void* g_SingletonInstance_835D8920;
extern void* sub_826511B0(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D891C;
extern void* g_SingletonInstance_835D8918;
extern void* sub_8264F918(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D47BC;
extern void* g_SingletonInstance_835D47B8;
extern void* sub_8266EE98(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D3EA4;
extern void* g_SingletonInstance_835D3EA0;
extern void* sub_8266D9E8(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D8940;
extern void* g_SingletonInstance_835D893C;
extern void* sub_82612AA8(void* pThis);
extern unsigned g_SingletonGuard_835D4690;
extern void* g_SingletonInstance_835D468C;
extern void* sub_82645460(void* pThis);
extern unsigned g_SingletonGuard_835D3F88;
extern void* g_SingletonInstance_835D3F84;
extern void* sub_82660238(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D4358;
extern void* g_SingletonInstance_835D4354;
extern void* sub_826608E8(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D8954;
extern void* g_SingletonInstance_835D8950;
extern void* sub_8265CB90(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D8914;
extern void* g_SingletonInstance_835D8910;
extern void* sub_8266C658(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D3F68;
extern void* g_SingletonInstance_835D3F64;

// retail 82282BA0
void* XUIFE_SingletonInstance_82282BA0()
{
    if (!(g_SingletonGuard_835D3AC8 & 1))
    {
        g_SingletonGuard_835D3AC8 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x98];
        void* pNew;
        if (pMem)
            pNew = sub_8261B780(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D3AC4 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D3AC4;
}

// retail 8232EB70
void* XUIFE_SingletonInstance_8232EB70()
{
    if (!(g_SingletonGuard_835D8924 & 1))
    {
        g_SingletonGuard_835D8924 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x80];
        void* pNew;
        if (pMem)
            pNew = sub_82652820(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D8920 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D8920;
}

// retail 8232EC10
void* XUIFE_SingletonInstance_8232EC10()
{
    if (!(g_SingletonGuard_835D891C & 1))
    {
        g_SingletonGuard_835D891C |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x7c];
        void* pNew;
        if (pMem)
            pNew = sub_826511B0(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D8918 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D8918;
}

// retail 8232ECB0
void* XUIFE_SingletonInstance_8232ECB0()
{
    if (!(g_SingletonGuard_835D47BC & 1))
    {
        g_SingletonGuard_835D47BC |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x78];
        void* pNew;
        if (pMem)
            pNew = sub_8264F918(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D47B8 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D47B8;
}

// retail 82390910
void* XUIFE_SingletonInstance_82390910()
{
    if (!(g_SingletonGuard_835D3EA4 & 1))
    {
        g_SingletonGuard_835D3EA4 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x18];
        void* pNew;
        if (pMem)
            pNew = sub_8266EE98(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D3EA0 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D3EA0;
}

// retail 823C6640
void* XUIFE_SingletonInstance_823C6640()
{
    if (!(g_SingletonGuard_835D8940 & 1))
    {
        g_SingletonGuard_835D8940 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xfc];
        void* pNew;
        if (pMem)
            pNew = sub_8266D9E8(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D893C = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D893C;
}

// retail 824700E8
void* XUIFE_SingletonInstance_824700E8()
{
    if (!(g_SingletonGuard_835D4690 & 1))
    {
        g_SingletonGuard_835D4690 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x64];
        void* pNew;
        if (pMem)
            pNew = sub_82612AA8(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D468C = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D468C;
}

// retail 8250E0D8
void* XUIFE_SingletonInstance_8250E0D8()
{
    if (!(g_SingletonGuard_835D3F88 & 1))
    {
        g_SingletonGuard_835D3F88 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x28];
        void* pNew;
        if (pMem)
            pNew = sub_82645460(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D3F84 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D3F84;
}

// retail 8268C930
void* XUIFE_SingletonInstance_8268C930()
{
    if (!(g_SingletonGuard_835D4358 & 1))
    {
        g_SingletonGuard_835D4358 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xa8];
        void* pNew;
        if (pMem)
            pNew = sub_82660238(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D4354 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D4354;
}

// retail 8268CA00
void* XUIFE_SingletonInstance_8268CA00()
{
    if (!(g_SingletonGuard_835D8954 & 1))
    {
        g_SingletonGuard_835D8954 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x60];
        void* pNew;
        if (pMem)
            pNew = sub_826608E8(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D8950 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D8950;
}

// retail 8268D5D0
void* XUIFE_SingletonInstance_8268D5D0()
{
    if (!(g_SingletonGuard_835D8914 & 1))
    {
        g_SingletonGuard_835D8914 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x70];
        void* pNew;
        if (pMem)
            pNew = sub_8265CB90(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D8910 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D8910;
}

// retail 8268D880
void* XUIFE_SingletonInstance_8268D880()
{
    if (!(g_SingletonGuard_835D3F68 & 1))
    {
        g_SingletonGuard_835D3F68 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xe4];
        void* pNew;
        if (pMem)
            pNew = sub_8266C658(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D3F64 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D3F64;
}
