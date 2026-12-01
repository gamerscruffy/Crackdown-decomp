// Havok reflection data for hkClassMember (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkClassMemberClass_Members[8]; // retail 82BA1C00
extern const hkInternalClassEnum hkClassMemberEnums[3]; // retail 82046E08
extern const hkClass hkClassMemberClass;
// retail object 82D1AF68, dynamic initialiser 82B487B0
const hkClass hkClassMemberClass(
    "hkClassMember",
    HK_NULL, // parent
    0x14, // sizeof(hkClassMember)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkClassMemberEnums),
    HK_COUNT_OF(hkClassMemberEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkClassMemberClass_Members),
    HK_COUNT_OF(hkClassMemberClass_Members), // members
    HK_NULL // defaults
    );
