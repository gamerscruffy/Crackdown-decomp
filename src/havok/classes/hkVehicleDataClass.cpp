// Havok reflection data for hkVehicleData (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkVehicleDataWheelComponentParamsClass_Members[9]; // retail 820505C8
extern const hkClass hkVehicleDataWheelComponentParamsClass;
// retail object 82D1C49C, dynamic initialiser 82B4DC90
const hkClass hkVehicleDataWheelComponentParamsClass(
    "WheelComponentParams",
    HK_NULL, // parent
    0x24, // sizeof(WheelComponentParams)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDataWheelComponentParamsClass_Members),
    HK_COUNT_OF(hkVehicleDataWheelComponentParamsClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkVehicleDataClass_Members[18]; // retail 82050680
extern const hkClass hkVehicleDataClass;
// retail object 82D1C4C0, dynamic initialiser 82B4DCF0
const hkClass hkVehicleDataClass(
    "hkVehicleData",
    &hkReferencedObjectClass, // parent
    0x190, // sizeof(hkVehicleData)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkVehicleDataClass_Members),
    HK_COUNT_OF(hkVehicleDataClass_Members), // members
    HK_NULL // defaults
    );
