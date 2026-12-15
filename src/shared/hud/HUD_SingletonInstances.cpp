// Lazily created HUD singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_823D2248(void* pThis);
extern unsigned g_SingletonGuard_835D3FE0;
extern void* g_SingletonInstance_835D3FDC;
extern void* sub_823D38D8(void* pThis);
extern unsigned g_SingletonGuard_835AA7C0;
extern void* g_SingletonInstance_835AA7C4;
extern void* sub_823DD9A8(void* pThis);
extern unsigned g_SingletonGuard_835D4850;
extern void* g_SingletonInstance_835D484C;
extern void* sub_823F5250(void* pThis);
extern unsigned g_SingletonGuard_835D4700;
extern void* g_SingletonInstance_835D46FC;
extern void* sub_823ECEA0(void* pThis);
extern unsigned g_SingletonGuard_835D87F4;
extern void* g_SingletonInstance_835D87F0;
extern void* sub_823FA660(void* pThis);
extern unsigned g_SingletonGuard_835D88F8;
extern void* g_SingletonInstance_835D88F4;
extern void* sub_823FEC48(void* pThis);
extern unsigned g_SingletonGuard_835D46F8;
extern void* g_SingletonInstance_835D46F4;

// retail 823D2370
void* HUD_SingletonInstance_823D2370()
{
    if (!(g_SingletonGuard_835D3FE0 & 1))
    {
        g_SingletonGuard_835D3FE0 |= 1;
        void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cImage.cpp", 0x326) char[0x10];
        void* pNew;
        if (pMem)
            pNew = sub_823D2248(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D3FDC = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D3FDC;
}

// retail 823D37D0
void* HUD_SingletonInstance_823D37D0()
{
    if (!(g_SingletonGuard_835AA7C0 & 1))
    {
        g_SingletonGuard_835AA7C0 |= 1;
        void* pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cText.h", 0x2b) char[0x10];
        void* pNew;
        if (pMem)
            pNew = sub_823D38D8(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835AA7C4 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835AA7C4;
}

// retail 823DD910
void* HUD_SingletonInstance_823DD910()
{
    if (!(g_SingletonGuard_835D4850 & 1))
    {
        g_SingletonGuard_835D4850 |= 1;
        void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMessage.cpp", 0x4d) char[0x38];
        void* pNew;
        if (pMem)
            pNew = sub_823DD9A8(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D484C = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D484C;
}

// retail 823E8D28
void* HUD_SingletonInstance_823E8D28()
{
    if (!(g_SingletonGuard_835D4700 & 1))
    {
        g_SingletonGuard_835D4700 |= 1;
        void* pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Component/HUD_cTargeting.h", 0x24) char[0x140];
        void* pNew;
        if (pMem)
            pNew = sub_823F5250(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D46FC = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D46FC;
}

// retail 823ECE08
void* HUD_SingletonInstance_823ECE08()
{
    if (!(g_SingletonGuard_835D87F4 & 1))
    {
        g_SingletonGuard_835D87F4 |= 1;
        void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMap.cpp", 0x5d5) char[0x4f8];
        void* pNew;
        if (pMem)
            pNew = sub_823ECEA0(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D87F0 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D87F0;
}

// retail 823FAE40
void* HUD_SingletonInstance_823FAE40()
{
    if (!(g_SingletonGuard_835D88F8 & 1))
    {
        g_SingletonGuard_835D88F8 |= 1;
        void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cAchievement.cpp", 0x559) char[0x64c0];
        void* pNew;
        if (pMem)
            pNew = sub_823FA660(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D88F4 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D88F4;
}

// retail 823FEBB0
void* HUD_SingletonInstance_823FEBB0()
{
    if (!(g_SingletonGuard_835D46F8 & 1))
    {
        g_SingletonGuard_835D46F8 |= 1;
        void* pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\HUD_cManager.cpp", 0x59) char[0x40];
        void* pNew;
        if (pMem)
            pNew = sub_823FEC48(pMem);
        else
            pNew = 0;
        g_SingletonInstance_835D46F4 = pNew;
        return pNew;
    }
    return g_SingletonInstance_835D46F4;
}
