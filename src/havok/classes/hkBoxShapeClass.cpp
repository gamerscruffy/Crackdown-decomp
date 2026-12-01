// Havok reflection data for hkBoxShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkBoxShapeClass_Members[1]; // retail 82047EF4
extern const hkClass hkBoxShapeClass;
// retail object 82D1B000, dynamic initialiser 82B490A0
const hkClass hkBoxShapeClass(
    "hkBoxShape",
    &hkConvexShapeClass, // parent
    0x20, // sizeof(hkBoxShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkBoxShapeClass_Members),
    HK_COUNT_OF(hkBoxShapeClass_Members), // members
    HK_NULL // defaults
    );
