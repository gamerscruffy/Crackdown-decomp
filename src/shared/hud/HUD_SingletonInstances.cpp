// Lazily created HUD singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_823D2248(void* pThis);
extern void* sub_823D38D8(void* pThis);
extern void* sub_823DD9A8(void* pThis);
extern void* sub_823F5250(void* pThis);
extern void* sub_823ECEA0(void* pThis);
extern void* sub_823FA660(void* pThis);
struct HUD_cManagerCmdObj;
extern HUD_cManagerCmdObj* HUD_cManagerCmdObj_Ctor_823FEC48(HUD_cManagerCmdObj* pThis);

// retail 823D2370
void* HUD_SingletonInstance_823D2370()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cImage.cpp", 0x326) char[0x10]) ? sub_823D2248(pMem) : 0;
    return s_pInstance;
}

// retail 823D37D0
void* HUD_SingletonInstance_823D37D0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cText.h", 0x2b) char[0x10]) ? sub_823D38D8(pMem) : 0;
    return s_pInstance;
}

// retail 823DD910
void* HUD_SingletonInstance_823DD910()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMessage.cpp", 0x4d) char[0x38]) ? sub_823DD9A8(pMem) : 0;
    return s_pInstance;
}

// retail 823E8D28
void* HUD_SingletonInstance_823E8D28()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Component/HUD_cTargeting.h", 0x24) char[0x140]) ? sub_823F5250(pMem) : 0;
    return s_pInstance;
}

// retail 823ECE08
void* HUD_SingletonInstance_823ECE08()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cMap.cpp", 0x5d5) char[0x4f8]) ? sub_823ECEA0(pMem) : 0;
    return s_pInstance;
}

// retail 823FAE40
void* HUD_SingletonInstance_823FAE40()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cAchievement.cpp", 0x559) char[0x64c0]) ? sub_823FA660(pMem) : 0;
    return s_pInstance;
}

// retail 823FEBB0
void* HUD_SingletonInstance_823FEBB0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\HUD_cManager.cpp", 0x59) char[0x40]) ? HUD_cManagerCmdObj_Ctor_823FEC48((HUD_cManagerCmdObj*)pMem) : 0;
    return s_pInstance;
}
