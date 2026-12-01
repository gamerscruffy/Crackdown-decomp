// Havok reflection data for hkMaterial (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkMaterialClass_Members[3]; // retail 82BA239C
extern const hkInternalClassEnum hkMaterialEnums[1]; // retail 8204CF6C
extern const hkClass hkMaterialClass;
// retail object 82D1BCEC, dynamic initialiser 82B4BDB0
const hkClass hkMaterialClass(
    "hkMaterial",
    HK_NULL, // parent
    0xc, // sizeof(hkMaterial)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkMaterialEnums),
    HK_COUNT_OF(hkMaterialEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkMaterialClass_Members),
    HK_COUNT_OF(hkMaterialClass_Members), // members
    HK_NULL // defaults
    );
