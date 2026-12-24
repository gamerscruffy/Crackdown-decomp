// PROVISIONAL owner file: centervehicleagent.cpp is in source_paths.txt only for prototype builds, so the retail owner of
// 8219AEF8 (seat/door enum, just before the cDriveToAgent range) is a guess. Part: exposed enum only so far.
#include "script/cExposeObject.h"

// PROVISIONAL class name: the exposed enum "eDoorSelection" (one cExposeObject subclass per enum).
class cExposedEnum_eDoorSelection : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 8219AED8 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 8219AEF8
};

const char* cExposedEnum_eDoorSelection::RetName() const { return "eDoorSelection"; }

void cExposedEnum_eDoorSelection::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nDriver", 7, 0.0f);
    ExposeSetTableNumber(this, L, "nFrontPassenger", 15, 1.0f);
    ExposeSetTableNumber(this, L, "nDriver_Or_FrontPassenger", 25, 2.0f);
    ExposeSetTableNumber(this, L, "nLeftBack", 9, 3.0f);
    ExposeSetTableNumber(this, L, "nRightBack", 10, 4.0f);
    ExposeSetTableNumber(this, L, "nLeftBack_Or_RightBack", 22, 5.0f);
}

// retail 821A9758 (no .pdata): RetName virtual of cEnterVehicleAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cEnterVehicleAgent_RetName_821A9758(void* pThis)
{
    return "EnterVehicleAgent";
}
