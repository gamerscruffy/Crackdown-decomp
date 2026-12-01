// Havok reflection data for hkGroupFilter (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkCollisionFilterClass;
extern const hkInternalClassMember hkGroupFilterClass_Members[2]; // retail 82048378
extern const hkClass hkGroupFilterClass;
// retail object 82D1B1B0, dynamic initialiser 82B49570
const hkClass hkGroupFilterClass(
    "hkGroupFilter",
    &hkCollisionFilterClass, // parent
    0x9c, // sizeof(hkGroupFilter)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkGroupFilterClass_Members),
    HK_COUNT_OF(hkGroupFilterClass_Members), // members
    HK_NULL // defaults
    );
