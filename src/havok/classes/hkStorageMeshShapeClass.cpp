// Havok reflection data for hkStorageMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkStorageMeshShapeSubpartStorageClass_Members[6]; // retail 820488E0
extern const hkClass hkStorageMeshShapeSubpartStorageClass;
// retail object 82D1B3A8, dynamic initialiser 82B49B10
const hkClass hkStorageMeshShapeSubpartStorageClass(
    "SubpartStorage",
    HK_NULL, // parent
    0x48, // sizeof(SubpartStorage)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkStorageMeshShapeSubpartStorageClass_Members),
    HK_COUNT_OF(hkStorageMeshShapeSubpartStorageClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkMeshShapeClass;
extern const hkInternalClassMember hkStorageMeshShapeClass_Members[1]; // retail 82048958
extern const hkClass hkStorageMeshShapeClass;
// retail object 82D1B3CC, dynamic initialiser 82B49B70
const hkClass hkStorageMeshShapeClass(
    "hkStorageMeshShape",
    &hkMeshShapeClass, // parent
    0x50, // sizeof(hkStorageMeshShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkStorageMeshShapeClass_Members),
    HK_COUNT_OF(hkStorageMeshShapeClass_Members), // members
    HK_NULL // defaults
    );
