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

extern float g_f820722DC; // retail 820722DC

// retail 821A9C50 (no .pdata) - PROVISIONAL name: reset virtual shared (folded) with cExitVehicleAgent; clears the flags at +0x68/+0x69
// and loads the default float into +0x6C/+0x70.
void cEnterVehicleAgent_ResetState_821A9C50(char* pThis)
{
    float f = g_f820722DC;
    *(float*)(pThis + 0x6C) = f;
    pThis[0x68] = 0;
    *(float*)(pThis + 0x70) = f;
    pThis[0x69] = 0;
}

// retail 821A9C70 (no .pdata) - PROVISIONAL name: shared (folded) with cExitVehicleAgent; clears the byte at (+0x58)->+0x7F.
void cEnterVehicleAgent_ClearOwnerFlag_821A9C70(char* pThis)
{
    (*(char**)(pThis + 0x58))[0x7F] = 0;
}

// retail 821A9C00 (no .pdata) - PROVISIONAL name: state-checksum virtual shared (folded) with cExitVehicleAgent. Bumps the counter at +0x4A
// by 4 and accumulates the state into the double at +0x38.
void cEnterVehicleAgent_Checksum_821A9C00(char* pThis)
{
    unsigned char b69 = (unsigned char)pThis[0x69];
    unsigned char b68 = (unsigned char)pThis[0x68];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 4;
    *(double*)(pThis + 0x38) = (double)b69 + (double)b68 + *(float*)(pThis + 0x70) + *(float*)(pThis + 0x6C) + *(double*)(pThis + 0x38);
}
