// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cDriveToAgent.cpp (part: exposed enum only so far)
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eEndBehaviour" (one cExposeObject subclass per enum).
class cExposedEnum_eEndBehaviour : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A18F0 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821A1A50
};

const char* cExposedEnum_eEndBehaviour::RetName() const { return "eEndBehaviour"; }

void cExposedEnum_eEndBehaviour::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nStop", 5, 0.0f);
    ExposeSetTableNumber(this, L, "nChase", 6, 1.0f);
    ExposeSetTableNumber(this, L, "nRam", 4, 2.0f);
    ExposeSetTableNumber(this, L, "nFollow", 7, 3.0f);
    ExposeSetTableNumber(this, L, "nBurnout", 8, 4.0f);
    ExposeSetTableNumber(this, L, "nDriveOnRoute", 13, 5.0f);
    ExposeSetTableNumber(this, L, "nBurnoutOnRoute", 15, 6.0f);
}
