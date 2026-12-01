// Havok reflection data for hkBvShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkShapeClass;
extern const hkInternalClassMember hkBvShapeClass_Members[2]; // retail 82047F28
extern const hkClass hkBvShapeClass;
// retail object 82D1B024, dynamic initialiser 82B49108
const hkClass hkBvShapeClass(
    "hkBvShape",
    &hkShapeClass, // parent
    0x14, // sizeof(hkBvShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkBvShapeClass_Members),
    HK_COUNT_OF(hkBvShapeClass_Members), // members
    HK_NULL // defaults
    );
