// Havok reflection data for hkConstraintInstance (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkConstraintInstanceClass_Members[8]; // retail 82BA2098
extern const hkInternalClassEnum hkConstraintInstanceEnums[2]; // retail 8204B4C8
extern const hkClass hkConstraintInstanceClass;
// retail object 82D1B770, dynamic initialiser 82B4AE00
const hkClass hkConstraintInstanceClass(
    "hkConstraintInstance",
    &hkReferencedObjectClass, // parent
    0x28, // sizeof(hkConstraintInstance)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkConstraintInstanceEnums),
    HK_COUNT_OF(hkConstraintInstanceEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkConstraintInstanceClass_Members),
    HK_COUNT_OF(hkConstraintInstanceClass_Members), // members
    HK_NULL // defaults
    );
