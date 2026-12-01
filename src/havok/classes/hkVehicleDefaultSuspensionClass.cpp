// Havok reflection data for hkVehicleDefaultSuspension (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_Members[3]; // retail 82050CF8
extern const hkClass hkVehicleDefaultSuspensionWheelSpringSuspensionParametersClass;
// retail object 82D1C5E0, dynamic initialiser 82B4E028
const hkClass hkVehicleDefaultSuspensionWheelSpringSuspensionParametersClass(
    "WheelSpringSuspensionParameters",
    HK_NULL, // parent
    0xc, // sizeof(WheelSpringSuspensionParameters)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_Members),
    HK_COUNT_OF(hkVehicleDefaultSuspensionWheelSpringSuspensionParametersClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkVehicleSuspensionClass;
extern const hkInternalClassMember hkVehicleDefaultSuspensionClass_Members[1]; // retail 82050D34
extern const hkClass hkVehicleDefaultSuspensionClass;
// retail object 82D1C604, dynamic initialiser 82B4E088
const hkClass hkVehicleDefaultSuspensionClass(
    "hkVehicleDefaultSuspension",
    &hkVehicleSuspensionClass, // parent
    0x20, // sizeof(hkVehicleDefaultSuspension)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDefaultSuspensionClass_Members),
    HK_COUNT_OF(hkVehicleDefaultSuspensionClass_Members), // members
    HK_NULL // defaults
    );
