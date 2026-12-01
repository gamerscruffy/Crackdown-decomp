// Havok reflection data for hkRigidBodyDeactivator (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkEntityDeactivatorClass;
extern const hkInternalClassEnum hkRigidBodyDeactivatorEnums[1]; // retail 8204D80C
extern const hkClass hkRigidBodyDeactivatorClass;
// retail object 82D1BE34, dynamic initialiser 82B4C140
const hkClass hkRigidBodyDeactivatorClass(
    "hkRigidBodyDeactivator",
    &hkEntityDeactivatorClass, // parent
    0x8, // sizeof(hkRigidBodyDeactivator)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkRigidBodyDeactivatorEnums),
    HK_COUNT_OF(hkRigidBodyDeactivatorEnums), // enums
    HK_NULL,
    0, // members
    HK_NULL // defaults
    );
