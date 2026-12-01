// Havok reflection data for hkConvexShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkSphereRepShapeClass;
extern const hkInternalClassMember hkConvexShapeClass_Members[1]; // retail 82049CA8
extern const hkClass hkConvexShapeClass;
// retail object 82D1B55C, dynamic initialiser 82B49FD0
const hkClass hkConvexShapeClass(
    "hkConvexShape",
    &hkSphereRepShapeClass, // parent
    0x10, // sizeof(hkConvexShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkConvexShapeClass_Members),
    HK_COUNT_OF(hkConvexShapeClass_Members), // members
    HK_NULL // defaults
    );
