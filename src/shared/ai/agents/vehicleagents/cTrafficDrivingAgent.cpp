// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cTrafficDrivingAgent.cpp (part: exposed state enum only so far)
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eTrafficInternalStates" (one cExposeObject subclass per enum).
class cExposedEnum_eTrafficInternalStates : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A1968 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821ABE58
};

const char* cExposedEnum_eTrafficInternalStates::RetName() const { return "eTrafficInternalStates"; }

void cExposedEnum_eTrafficInternalStates::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nParkOnCurb", 11, 10.0f);
    ExposeSetTableNumber(this, L, "nFlee", 5, 8.0f);
    ExposeSetTableNumber(this, L, "nFleeAway", 9, 8.0f);
    ExposeSetTableNumber(this, L, "nRest", 5, 11.0f);
    ExposeSetTableNumber(this, L, "nOvertake", 9, 13.0f);
    ExposeSetTableNumber(this, L, "nAuto", 5, 22.0f);
}
