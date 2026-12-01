// Havok reflection data for hkMultiRayShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkMultiRayShapeRayClass_Members[2]; // retail 820486D8
extern const hkClass hkMultiRayShapeRayClass;
// retail object 82D1B288, dynamic initialiser 82B497F0
const hkClass hkMultiRayShapeRayClass(
    "Ray",
    HK_NULL, // parent
    0x20, // sizeof(Ray)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMultiRayShapeRayClass_Members),
    HK_COUNT_OF(hkMultiRayShapeRayClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkShapeClass;
extern const hkInternalClassMember hkMultiRayShapeClass_Members[2]; // retail 82048700
extern const hkClass hkMultiRayShapeClass;
// retail object 82D1B2AC, dynamic initialiser 82B49850
const hkClass hkMultiRayShapeClass(
    "hkMultiRayShape",
    &hkShapeClass, // parent
    0x1c, // sizeof(hkMultiRayShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMultiRayShapeClass_Members),
    HK_COUNT_OF(hkMultiRayShapeClass_Members), // members
    HK_NULL // defaults
    );
