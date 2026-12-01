// Havok reflection data for hkMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkMeshShapeSubpartClass_Members[13]; // retail 82BA1DD0
extern const hkClass hkMeshShapeSubpartClass;
// retail object 82D1B21C, dynamic initialiser 82B496C0
const hkClass hkMeshShapeSubpartClass(
    "Subpart",
    HK_NULL, // parent
    0x30, // sizeof(Subpart)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMeshShapeSubpartClass_Members),
    HK_COUNT_OF(hkMeshShapeSubpartClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkShapeCollectionClass;
extern const hkInternalClassMember hkMeshShapeClass_Members[4]; // retail 820485A0
extern const hkInternalClassEnum hkMeshShapeEnums[2]; // retail 82048588
extern const hkClass hkMeshShapeClass;
// retail object 82D1B240, dynamic initialiser 82B49720
const hkClass hkMeshShapeClass(
    "hkMeshShape",
    &hkShapeCollectionClass, // parent
    0x40, // sizeof(hkMeshShape)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkMeshShapeEnums),
    HK_COUNT_OF(hkMeshShapeEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkMeshShapeClass_Members),
    HK_COUNT_OF(hkMeshShapeClass_Members), // members
    HK_NULL // defaults
    );
