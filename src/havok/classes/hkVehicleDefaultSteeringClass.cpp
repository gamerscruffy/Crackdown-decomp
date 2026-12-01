// Havok reflection data for hkVehicleDefaultSteering (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkVehicleSteeringClass;
extern const hkInternalClassMember hkVehicleDefaultSteeringClass_Members[3]; // retail 82050C80
extern const hkClass hkVehicleDefaultSteeringClass;
// retail object 82D1C5BC, dynamic initialiser 82B4DFC0
const hkClass hkVehicleDefaultSteeringClass(
    "hkVehicleDefaultSteering",
    &hkVehicleSteeringClass, // parent
    0x1c, // sizeof(hkVehicleDefaultSteering)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultSteeringClass_Members),
    HK_COUNT_OF(hkVehicleDefaultSteeringClass_Members), // members
    HK_NULL // defaults
    );
