// Havok reflection data for hkClassEnum (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkClassEnumItemClass_Members[2]; // retail 820469F4
extern const hkClass hkClassEnumItemClass;
// retail object 82D1AF20, dynamic initialiser 82B486D0
const hkClass hkClassEnumItemClass(
    "Item",
    HK_NULL, // parent
    0x8, // sizeof(Item)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkClassEnumItemClass_Members),
    HK_COUNT_OF(hkClassEnumItemClass_Members), // members
    HK_NULL // defaults
    );

extern const hkInternalClassMember hkClassEnumClass_Members[2]; // retail 82046A1C
extern const hkClass hkClassEnumClass;
// retail object 82D1AF44, dynamic initialiser 82B48730
const hkClass hkClassEnumClass(
    "hkClassEnum",
    HK_NULL, // parent
    0xc, // sizeof(hkClassEnum)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkClassEnumClass_Members),
    HK_COUNT_OF(hkClassEnumClass_Members), // members
    HK_NULL // defaults
    );
