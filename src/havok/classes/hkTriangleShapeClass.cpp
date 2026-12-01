// Havok reflection data for hkTriangleShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkTriangleShapeClass_Members[3]; // retail 82048A6C
extern const hkClass hkTriangleShapeClass;
// retail object 82D1B480, dynamic initialiser 82B49D78
const hkClass hkTriangleShapeClass(
    "hkTriangleShape",
    &hkConvexShapeClass, // parent
    0x40, // sizeof(hkTriangleShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkTriangleShapeClass_Members),
    HK_COUNT_OF(hkTriangleShapeClass_Members), // members
    HK_NULL // defaults
    );
