// Havok reflection data for hkCylinderShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkCylinderShapeClass_Members[5]; // retail 820482E8
extern const hkInternalClassEnum hkCylinderShapeEnums[1]; // retail 820482D8
extern const hkClass hkCylinderShapeClass;
// retail object 82D1B168, dynamic initialiser 82B494A8
const hkClass hkCylinderShapeClass(
    "hkCylinderShape",
    &hkConvexShapeClass, // parent
    0x60, // sizeof(hkCylinderShape)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkCylinderShapeEnums),
    HK_COUNT_OF(hkCylinderShapeEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkCylinderShapeClass_Members),
    HK_COUNT_OF(hkCylinderShapeClass_Members), // members
    HK_NULL // defaults
    );
