// Havok reflection data for hkLinkedCollidable (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkCollidableClass;
extern const hkInternalClassMember hkLinkedCollidableClass_Members[1]; // retail 8204DF88
extern const hkClass hkLinkedCollidableClass;
// retail object 82D1C09C, dynamic initialiser 82B4C890
const hkClass hkLinkedCollidableClass(
    "hkLinkedCollidable",
    &hkCollidableClass, // parent
    0x30, // sizeof(hkLinkedCollidable)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkLinkedCollidableClass_Members),
    HK_COUNT_OF(hkLinkedCollidableClass_Members), // members
    HK_NULL // defaults
    );
