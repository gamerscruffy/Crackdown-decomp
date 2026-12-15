// Lazily created XL singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_821FA5C0(void* pThis);
extern unsigned g_SingletonGuard_835D47FC;
extern void* g_SingletonInstance_835D47F8;
extern void* sub_8242BDA0(void* pThis);
extern unsigned g_SingletonGuard_835D4820;
extern void* g_SingletonInstance_835D481C;
extern void* sub_8242FF00(void* pThis);
extern unsigned g_SingletonGuard_835D489C;
extern void* g_SingletonInstance_835D4898;
extern void* sub_82434358(void* pThis);
extern unsigned g_SingletonGuard_835D46C0;
extern void* g_SingletonInstance_835D46BC;
extern void* sub_82437E70(void* pThis, int arg);
extern unsigned g_SingletonGuard_835D47D4;
extern void* g_SingletonInstance_835D47D0;

// retail 821FA3D8
void* XL_SingletonInstance_821FA3D8()
{
    if (!(g_SingletonGuard_835D47FC & 1))
    {
        g_SingletonGuard_835D47FC |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x15b4];
        void* pNew;
        if (pMem)
            pNew = sub_821FA5C0(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D47F8 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D47F8;
}

// retail 82459180
void* XL_SingletonInstance_82459180()
{
    if (!(g_SingletonGuard_835D4820 & 1))
    {
        g_SingletonGuard_835D4820 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x20];
        void* pNew;
        if (pMem)
            pNew = sub_8242BDA0(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D481C = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D481C;
}

// retail 82459218
void* XL_SingletonInstance_82459218()
{
    if (!(g_SingletonGuard_835D489C & 1))
    {
        g_SingletonGuard_835D489C |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x60];
        void* pNew;
        if (pMem)
            pNew = sub_8242FF00(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D4898 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D4898;
}

// retail 82459340
void* XL_SingletonInstance_82459340()
{
    if (!(g_SingletonGuard_835D46C0 & 1))
    {
        g_SingletonGuard_835D46C0 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x28];
        void* pNew;
        if (pMem)
            pNew = sub_82434358(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D46BC = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D46BC;
}

// retail 82690A50
void* XL_SingletonInstance_82690A50()
{
    if (!(g_SingletonGuard_835D47D4 & 1))
    {
        g_SingletonGuard_835D47D4 |= 1;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x9c];
        void* pNew;
        if (pMem)
            pNew = sub_82437E70(pMem, 1);
        else
            pNew = 0;
        g_SingletonInstance_835D47D0 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D47D0;
}
