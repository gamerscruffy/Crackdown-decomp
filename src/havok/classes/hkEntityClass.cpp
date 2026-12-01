// Havok reflection data for hkEntity (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkWorldObjectClass;
extern const hkInternalClassMember hkEntityClass_Members[17]; // retail 8204B610
extern const hkClass hkEntityClass;
// retail object 82D1B794, dynamic initialiser 82B4AE68
const hkClass hkEntityClass(
    "hkEntity",
    &hkWorldObjectClass, // parent
    0xc4, // sizeof(hkEntity)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkEntityClass_Members),
    HK_COUNT_OF(hkEntityClass_Members), // members
    HK_NULL // defaults
    );
