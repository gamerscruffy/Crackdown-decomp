// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cAchievement.cpp (PROVISIONAL names).
#include "fundamental/Memory.h"

extern void sub_823FAED8(char* pThis, float f0, float f1, float f2); // retail 823FAED8 (achievement display base constructor), declared only
extern char Vtbl_820A7928[];
extern char Vtbl_820A7900[];

// retail 823FB360: lazily created display object (0x2690 bytes), vtbl 820A7928.
char* HUDAchievement_Instance_823FB360()
{
    char* pMem;
    static char* s_pInstance = (pMem = (char*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cAchievement.cpp", 0x61b) char[0x2690]) ? (sub_823FAED8(pMem, 640.0f, 170.0f, 0.8f), *(char**)pMem = Vtbl_820A7928, pMem) : 0;
    return s_pInstance;
}

// retail 823FB430: lazily created display object (0x2690 bytes), vtbl 820A7900.
char* HUDAchievement_Instance_823FB430()
{
    char* pMem;
    static char* s_pInstance = (pMem = (char*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cAchievement.cpp", 0x632) char[0x2690]) ? (sub_823FAED8(pMem, 640.0f, 266.0f, 0.8f), *(char**)pMem = Vtbl_820A7900, pMem) : 0;
    return s_pInstance;
}
