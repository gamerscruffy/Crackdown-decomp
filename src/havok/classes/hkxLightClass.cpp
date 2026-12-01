// Havok reflection data for hkxLight (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkxLightClass_Members[5]; // retail 82BA2680
extern const hkInternalClassEnum hkxLightEnums[1]; // retail 82051884
extern const hkClass hkxLightClass;
// retail object 82D1C8D4, dynamic initialiser 82B4E870
const hkClass hkxLightClass(
    "hkxLight",
    HK_NULL, // parent
    0x40, // sizeof(hkxLight)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkxLightEnums),
    HK_COUNT_OF(hkxLightEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkxLightClass_Members),
    HK_COUNT_OF(hkxLightClass_Members), // members
    HK_NULL // defaults
    );
