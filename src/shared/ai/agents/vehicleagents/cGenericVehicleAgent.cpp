// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cGenericVehicleAgent.cpp (part: exposed enum only so far)
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eVehicleInoperableContexts" (one cExposeObject subclass per enum).
class cExposedEnum_eVehicleInoperableContexts : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A1870 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821AA1F0
};

const char* cExposedEnum_eVehicleInoperableContexts::RetName() const { return "eVehicleInoperableContexts"; }

void cExposedEnum_eVehicleInoperableContexts::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nTyreBurst", 10, 3.0f);
    ExposeSetTableNumber(this, L, "nTargetUnreachable", 18, 4.0f);
    ExposeSetTableNumber(this, L, "nStuckOffRoad", 13, 1.0f);
    ExposeSetTableNumber(this, L, "nStuckOnRoad", 12, 2.0f);
    ExposeSetTableNumber(this, L, "nStuckLost", 10, 6.0f);
    ExposeSetTableNumber(this, L, "nReachedTarget", 14, 5.0f);
    ExposeSetTableNumber(this, L, "nWillExplode", 12, 7.0f);
    ExposeSetTableNumber(this, L, "nFallenBelowRoute", 17, 8.0f);
    ExposeSetTableNumber(this, L, "nDriverDead", 11, 9.0f);
    ExposeSetTableNumber(this, L, "nCantMove", 9, 10.0f);
}
