// Havok reflection data for hkCollidable (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkCdBodyClass;
extern const hkInternalClassMember hkCollidableClass_Members[3]; // retail 82048B54
extern const hkClass hkCollidableClass;
// retail object 82D1B4C8, dynamic initialiser 82B49E40
const hkClass hkCollidableClass(
    "hkCollidable",
    &hkCdBodyClass, // parent
    0x24, // sizeof(hkCollidable)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkCollidableClass_Members),
    HK_COUNT_OF(hkCollidableClass_Members), // members
    HK_NULL // defaults
    );
