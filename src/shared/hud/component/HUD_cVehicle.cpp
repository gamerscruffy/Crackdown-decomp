// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cVehicle.cpp (PROVISIONAL class, retail address names).
#include "fundamental/FunctorFactories.h"

extern void HUDVehicleForceRange_823ECDE0(); // retail 823ECDE0 (script method "ForceRange" target), declared only
extern void HUDVehicleUnforceRange_823ECDF0(); // retail 823ECDF0 (script method "UnforceRange" target), declared only
extern void ListInsert_82563908(char* pList, int nPos, sFunctor3_82405B20** ppVal); // retail 82563908 (list node insert), declared only

// retail 823E8DC8 (PROVISIONAL name): exposes "ForceRange" and "UnforceRange" on the element's script method list (std::list at +0x18).
void HUDVehicle_ExposeRange(char* pThis)
{
    sFunctor3_82177DB0* pForce = MakeFunctor_82177DB0(*(int*)(pThis + 4), (int)"ForceRange", (int)HUDVehicleForceRange_823ECDE0);
    char* pList = pThis + 0x18;
    ListInsert_82563908(pList, *(int*)(pList + 4), (sFunctor3_82405B20**)&pForce);
    sFunctor3_82179420* pUnforce = MakeFunctor_82179420(*(int*)(pThis + 4), (int)"UnforceRange", (int)HUDVehicleUnforceRange_823ECDF0);
    ListInsert_82563908(pList, *(int*)(pList + 4), (sFunctor3_82405B20**)&pUnforce);
}
