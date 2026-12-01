// Havok reflection data for hkConvexVerticesShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkConvexVerticesShapeFourVectorsClass_Members[3]; // retail 82048108
extern const hkClass hkConvexVerticesShapeFourVectorsClass;
// retail object 82D1B120, dynamic initialiser 82B493E0
const hkClass hkConvexVerticesShapeFourVectorsClass(
    "FourVectors",
    HK_NULL, // parent
    0x30, // sizeof(FourVectors)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkConvexVerticesShapeFourVectorsClass_Members),
    HK_COUNT_OF(hkConvexVerticesShapeFourVectorsClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkConvexVerticesShapeClass_Members[5]; // retail 82048148
extern const hkClass hkConvexVerticesShapeClass;
// retail object 82D1B144, dynamic initialiser 82B49440
const hkClass hkConvexVerticesShapeClass(
    "hkConvexVerticesShape",
    &hkConvexShapeClass, // parent
    0x50, // sizeof(hkConvexVerticesShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkConvexVerticesShapeClass_Members),
    HK_COUNT_OF(hkConvexVerticesShapeClass_Members), // members
    HK_NULL // defaults
    );
