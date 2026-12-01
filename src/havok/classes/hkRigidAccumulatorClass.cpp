// Havok reflection data for hkRigidAccumulator (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkVelocityAccumulatorClass;
extern const hkInternalClassMember hkRigidAccumulatorClass_Members[10]; // retail 820635B8
extern const hkClass hkRigidAccumulatorClass;
// retail object 82D2FF10, dynamic initialiser 82B51D98
const hkClass hkRigidAccumulatorClass(
    "hkRigidAccumulator",
    &hkVelocityAccumulatorClass, // parent
    0x80, // sizeof(hkRigidAccumulator)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkRigidAccumulatorClass_Members),
    HK_COUNT_OF(hkRigidAccumulatorClass_Members), // members
    HK_NULL // defaults
    );
