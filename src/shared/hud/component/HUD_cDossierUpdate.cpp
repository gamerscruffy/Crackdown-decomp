// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cDossierUpdate.cpp (PROVISIONAL names).
#include "fundamental/Memory.h"

// retail 823F1028: lazily created 4-byte state object (initial value 3).
int* HUD_DossierUpdateInstance_823F1028()
{
    int* pMem;
    static int* s_pInstance = (pMem = (int*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Component/HUD_cDossierUpdate.cpp", 0xa5) char[4]) ? (*pMem = 3, pMem) : 0;
    return s_pInstance;
}
