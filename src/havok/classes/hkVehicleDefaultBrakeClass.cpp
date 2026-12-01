// Havok reflection data for hkVehicleDefaultBrake (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkVehicleDefaultBrakeWheelBrakingPropertiesClass_Members[3]; // retail 82050A44
extern const hkClass hkVehicleDefaultBrakeWheelBrakingPropertiesClass;
// retail object 82D1C550, dynamic initialiser 82B4DE90
const hkClass hkVehicleDefaultBrakeWheelBrakingPropertiesClass(
    "WheelBrakingProperties",
    HK_NULL, // parent
    0xc, // sizeof(WheelBrakingProperties)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultBrakeWheelBrakingPropertiesClass_Members),
    HK_COUNT_OF(hkVehicleDefaultBrakeWheelBrakingPropertiesClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkVehicleBrakeClass;
extern const hkInternalClassMember hkVehicleDefaultBrakeClass_Members[2]; // retail 82050A80
extern const hkClass hkVehicleDefaultBrakeClass;
// retail object 82D1C574, dynamic initialiser 82B4DEF0
const hkClass hkVehicleDefaultBrakeClass(
    "hkVehicleDefaultBrake",
    &hkVehicleBrakeClass, // parent
    0x18, // sizeof(hkVehicleDefaultBrake)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultBrakeClass_Members),
    HK_COUNT_OF(hkVehicleDefaultBrakeClass_Members), // members
    HK_NULL // defaults
    );
