// Havok reflection data for hkVehicleDefaultEngine (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkVehicleEngineClass;
extern const hkInternalClassMember hkVehicleDefaultEngineClass_Members[10]; // retail 82050B78
extern const hkClass hkVehicleDefaultEngineClass;
// retail object 82D1C598, dynamic initialiser 82B4DF58
const hkClass hkVehicleDefaultEngineClass(
    "hkVehicleDefaultEngine",
    &hkVehicleEngineClass, // parent
    0x30, // sizeof(hkVehicleDefaultEngine)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultEngineClass_Members),
    HK_COUNT_OF(hkVehicleDefaultEngineClass_Members), // members
    HK_NULL // defaults
    );
