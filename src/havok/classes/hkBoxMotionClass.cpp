// Havok reflection data for hkBoxMotion (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkRigidMotionClass;
extern const hkInternalClassMember hkBoxMotionClass_Members[1]; // retail 8204B280
extern const hkClass hkBoxMotionClass;
// retail object 82D1B704, dynamic initialiser 82B4ACB0
const hkClass hkBoxMotionClass(
    "hkBoxMotion",
    &hkRigidMotionClass, // parent
    0x100, // sizeof(hkBoxMotion)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkBoxMotionClass_Members),
    HK_COUNT_OF(hkBoxMotionClass_Members), // members
    HK_NULL // defaults
    );
