#include "script/cExposeObject.h"

// PROVISIONAL: exposed enum with nIsEntering/nIsExiting/nIsEnteringOrExiting (owner enum name unknown).
// Values are not verified against retail .rdata constants.
void ExposedEnum_IsEnteringExiting_826A4488(cExposeObject* pThis, lua_State* L)
{
    ExposeSetTableNumber(pThis, L, "nIsEntering", 11, 1.0f);
    ExposeSetTableNumber(pThis, L, "nIsExiting", 10, 2.0f);
    ExposeSetTableNumber(pThis, L, "nIsEnteringOrExiting", 20, 3.0f);
}

// PROVISIONAL: exposed enum with DAYTIME/NIGHTTIME (enum name unknown; values unverified)
void ExposedEnum_TimeOfDay_826A2DB0(cExposeObject* pThis, lua_State* L)
{
    ExposeSetTableNumber(pThis, L, "DAYTIME", 7, 0.0f);
    ExposeSetTableNumber(pThis, L, "NIGHTTIME", 9, 1.0f);
}
