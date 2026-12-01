// Havok reflection data for hkMotorAction (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkUnaryActionClass;
extern const hkInternalClassMember hkMotorActionClass_Members[4]; // retail 8204F000
extern const hkClass hkMotorActionClass;
// retail object 82D1C1DC, dynamic initialiser 82B4D030
const hkClass hkMotorActionClass(
    "hkMotorAction",
    &hkUnaryActionClass, // parent
    0x40, // sizeof(hkMotorAction)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMotorActionClass_Members),
    HK_COUNT_OF(hkMotorActionClass_Members), // members
    HK_NULL // defaults
    );
