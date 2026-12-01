// Havok reflection data for hkMultiSphereShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkSphereRepShapeClass;
extern const hkInternalClassMember hkMultiSphereShapeClass_Members[2]; // retail 82048768
extern const hkInternalClassEnum hkMultiSphereShapeEnums[1]; // retail 8204875C
extern const hkClass hkMultiSphereShapeClass;
// retail object 82D1B2D0, dynamic initialiser 82B498B8
const hkClass hkMultiSphereShapeClass(
    "hkMultiSphereShape",
    &hkSphereRepShapeClass, // parent
    0x90, // sizeof(hkMultiSphereShape)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkMultiSphereShapeEnums),
    HK_COUNT_OF(hkMultiSphereShapeEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkMultiSphereShapeClass_Members),
    HK_COUNT_OF(hkMultiSphereShapeClass_Members), // members
    HK_NULL // defaults
    );
