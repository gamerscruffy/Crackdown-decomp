// Havok reflection data for hkSimpleMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkSimpleMeshShapeTriangleClass_Members[3]; // retail 82048800
extern const hkClass hkSimpleMeshShapeTriangleClass;
// retail object 82D1B33C, dynamic initialiser 82B499E8
const hkClass hkSimpleMeshShapeTriangleClass(
    "Triangle",
    HK_NULL, // parent
    0xc, // sizeof(Triangle)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkSimpleMeshShapeTriangleClass_Members),
    HK_COUNT_OF(hkSimpleMeshShapeTriangleClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkShapeCollectionClass;
extern const hkInternalClassMember hkSimpleMeshShapeClass_Members[4]; // retail 82048840
extern const hkClass hkSimpleMeshShapeClass;
// retail object 82D1B360, dynamic initialiser 82B49A48
const hkClass hkSimpleMeshShapeClass(
    "hkSimpleMeshShape",
    &hkShapeCollectionClass, // parent
    0x38, // sizeof(hkSimpleMeshShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkSimpleMeshShapeClass_Members),
    HK_COUNT_OF(hkSimpleMeshShapeClass_Members), // members
    HK_NULL // defaults
    );
