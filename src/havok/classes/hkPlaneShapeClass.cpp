// Havok reflection data for hkPlaneShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkHeightFieldShapeClass;
extern const hkInternalClassMember hkPlaneShapeClass_Members[3]; // retail 82048798
extern const hkClass hkPlaneShapeClass;
// retail object 82D1B318, dynamic initialiser 82B49980
const hkClass hkPlaneShapeClass(
    "hkPlaneShape",
    &hkHeightFieldShapeClass, // parent
    0x40, // sizeof(hkPlaneShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkPlaneShapeClass_Members),
    HK_COUNT_OF(hkPlaneShapeClass_Members), // members
    HK_NULL // defaults
    );
