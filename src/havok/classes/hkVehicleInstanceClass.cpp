// Havok reflection data for hkVehicleInstance (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkVehicleInstanceWheelInfoClass_Members[17]; // retail 82051160
extern const hkClass hkVehicleInstanceWheelInfoClass;
// retail object 82D1C670, dynamic initialiser 82B4E1C0
const hkClass hkVehicleInstanceWheelInfoClass(
    "WheelInfo",
    HK_NULL, // parent
    0xc0, // sizeof(WheelInfo)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleInstanceWheelInfoClass_Members),
    HK_COUNT_OF(hkVehicleInstanceWheelInfoClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkUnaryActionClass;
extern const hkInternalClassMember hkVehicleInstanceClass_Members[26]; // retail 820512B8
extern const hkClass hkVehicleInstanceClass;
// retail object 82D1C694, dynamic initialiser 82B4E220
const hkClass hkVehicleInstanceClass(
    "hkVehicleInstance",
    &hkUnaryActionClass, // parent
    0xd8, // sizeof(hkVehicleInstance)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleInstanceClass_Members),
    HK_COUNT_OF(hkVehicleInstanceClass_Members), // members
    HK_NULL // defaults
    );
