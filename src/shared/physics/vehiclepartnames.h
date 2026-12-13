// Header-static vehicle part-name tables (header and array names made up: no PDB or CD2 evidence). Every
// including TU gets three dynamic initialisers in a row (retail e.g. 82AF8EF8 / 82AF9210 / 82AF92D8, 98 copies each):
// wide literals through basic_string<wchar_t>(const wchar_t*) 8213BF98, narrow ones through cString(const char*)
// 8213C638, the remaining elements default-constructed in a loop, one atexit each.
// Both the initialisers and their atexit array destructors match (see cPartName below).
#ifndef PHYSICS_VEHICLEPARTNAMES_H
#define PHYSICS_VEHICLEPARTNAMES_H

#include "fundamental/cString.h"

// Modelling only: retail's element is Fun_Runtime::cString. It is a separate instantiation here so that
// these loops use the stock _Tidy (which LTCG inlines, as retail did) instead of cString.h's noinline one.
class cPartName : public std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Max> >
{
public:
    cPartName() {}
    cPartName(const wchar_t* p); // retail 8213BF98
    cPartName(const char* p); // retail 8213C638
};

static cPartName sVehicleDoorLightNames[50] = {
    L"Small_Door_0_RF0_0", L"Normal_Door_0_RF0_1", L"Big_Door_0_RF0_2", L"Huge_Door_0_RF0_3",
    L"Female_Door_0_RF0_4", L"Generic_Door_0_RF1", L"Generic_Door_0_RF2", L"Generic_Door_0_RF3",
    L"Small_Door_1_RF0_0", L"Normal_Door_1_RF0_1", L"Big_Door_1_RF0_2", L"Huge_Door_1_RF0_3",
    L"Female_Door_1_RF0_4", L"Generic_Door_1_RF1", L"Generic_Door_1_RF2", L"Generic_Door_1_RF3",
    L"Small_Door_2_RF0_0", L"Normal_Door_2_RF0_1", L"Big_Door_2_RF0_2", L"Huge_Door_2_RF0_3",
    L"Female_Door_2_RF0_4", L"Generic_Door_2_RF1", L"Generic_Door_2_RF2", L"Generic_Door_2_RF3",
    L"Small_Door_3_RF0_0", L"Normal_Door_3_RF0_1", L"Big_Door_3_RF0_2", L"Huge_Door_3_RF0_3",
    L"Female_Door_3_RF0_4", L"Generic_Door_3_RF1", L"Generic_Door_3_RF2", L"Generic_Door_3_RF3",
    L"LIGHT_BLBL", L"LIGHT_BLBR", L"LIGHT_HLFL", L"LIGHT_HLFR", L"LIGHT_RLBL", L"LIGHT_RLBR",
    L"EXHAUSTFUME", L"LIGHT_TLBL", L"LIGHT_TLBR", L"BULBPOINT_AG_FLG",
    // ORIGINAL BUG: the commas between the last eight names are missing, so they concatenate into one literal
    // (retail 82073D08 is the single string "BULBPOINT_AG_FSMLBULBPOINT_AG_B...LIGHT_PLO") and elements 43-49
    // stay empty.
    L"BULBPOINT_AG_FSML" L"BULBPOINT_AG_B" L"BULBPOINT_CIV_FLG" L"BULBPOINT_CIV_FSML" L"BULBPOINT_CIV_B"
    L"LIGHT_PLB" L"LIGHT_PLR" L"LIGHT_PLO"
};

static cPartName sVehiclePartNames[98] = {
    L"BODY", "FSUS", L"BSUS", L"STEERING", L"FRONT WHEEL", L"BACK WHEEL"
};

static cPartName sBoatPartNames[98] = {
    L"BODY", "RUDDER"
};

#endif // PHYSICS_VEHICLEPARTNAMES_H
