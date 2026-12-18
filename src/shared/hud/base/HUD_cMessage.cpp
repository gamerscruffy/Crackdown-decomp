// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cMessage.cpp (PROVISIONAL class, retail address names).
#include "fundamental/FunctorFactories.h"

extern void HUDMessageShow_823DD870(); // retail 823DD870 (script method "Show" target), declared only
extern void ListInsert_82563908(char* pList, int nPos, sFunctor3_82405B20** ppVal); // retail 82563908 (list node insert), declared only

// retail 823DD588: exposes the "Show" method on the element's script method list (std::list at +0x18).
void HUDMessage_ExposeShow(char* pThis)
{
    sFunctor3_82405B20* pFunctor = MakeFunctor_82405B20(*(int*)(pThis + 4), (int)"Show", (int)HUDMessageShow_823DD870);
    ListInsert_82563908(pThis + 0x18, *(int*)(pThis + 0x1c), &pFunctor);
}
