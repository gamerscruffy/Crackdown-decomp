// Havok reflection data for hkVehicleSuspension (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkVehicleSuspensionSuspensionWheelParametersClass_Members[3]; // retail 82051590
extern const hkClass hkVehicleSuspensionSuspensionWheelParametersClass;
// retail object 82D1C7B4, dynamic initialiser 82B4E530
const hkClass hkVehicleSuspensionSuspensionWheelParametersClass(
    "SuspensionWheelParameters",
    HK_NULL, // parent
    0x30, // sizeof(SuspensionWheelParameters)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleSuspensionSuspensionWheelParametersClass_Members),
    HK_COUNT_OF(hkVehicleSuspensionSuspensionWheelParametersClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkVehicleSuspensionClass_Members[1]; // retail 820515CC
extern const hkClass hkVehicleSuspensionClass;
// retail object 82D1C7D8, dynamic initialiser 82B4E590
const hkClass hkVehicleSuspensionClass(
    "hkVehicleSuspension",
    &hkReferencedObjectClass, // parent
    0x14, // sizeof(hkVehicleSuspension)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleSuspensionClass_Members),
    HK_COUNT_OF(hkVehicleSuspensionClass_Members), // members
    HK_NULL // defaults
    );
