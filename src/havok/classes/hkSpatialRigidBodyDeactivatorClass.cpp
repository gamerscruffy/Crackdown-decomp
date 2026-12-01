// Havok reflection data for hkSpatialRigidBodyDeactivator (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkSpatialRigidBodyDeactivatorSampleClass_Members[2]; // retail 8204C050
extern const hkClass hkSpatialRigidBodyDeactivatorSampleClass;
// retail object 82D1BAD0, dynamic initialiser 82B4B790
const hkClass hkSpatialRigidBodyDeactivatorSampleClass(
    "Sample",
    HK_NULL, // parent
    0x20, // sizeof(Sample)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkSpatialRigidBodyDeactivatorSampleClass_Members),
    HK_COUNT_OF(hkSpatialRigidBodyDeactivatorSampleClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkRigidBodyDeactivatorClass;
extern const hkInternalClassMember hkSpatialRigidBodyDeactivatorClass_Members[7]; // retail 8204C078
extern const hkClass hkSpatialRigidBodyDeactivatorClass;
// retail object 82D1BAF4, dynamic initialiser 82B4B7F0
const hkClass hkSpatialRigidBodyDeactivatorClass(
    "hkSpatialRigidBodyDeactivator",
    &hkRigidBodyDeactivatorClass, // parent
    0x70, // sizeof(hkSpatialRigidBodyDeactivator)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkSpatialRigidBodyDeactivatorClass_Members),
    HK_COUNT_OF(hkSpatialRigidBodyDeactivatorClass_Members), // members
    HK_NULL // defaults
    );
