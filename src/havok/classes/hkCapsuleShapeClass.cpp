// Havok reflection data for hkCapsuleShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkCapsuleShapeClass_Members[2]; // retail 82047F60
extern const hkClass hkCapsuleShapeClass;
// retail object 82D1B048, dynamic initialiser 82B49170
const hkClass hkCapsuleShapeClass(
    "hkCapsuleShape",
    &hkConvexShapeClass, // parent
    0x30, // sizeof(hkCapsuleShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkCapsuleShapeClass_Members),
    HK_COUNT_OF(hkCapsuleShapeClass_Members), // members
    HK_NULL // defaults
    );
