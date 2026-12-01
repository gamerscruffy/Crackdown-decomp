// Havok reflection data for hkPointToPathConstraintData (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConstraintDataClass;
extern const hkInternalClassMember hkPointToPathConstraintDataClass_Members[4]; // retail 82BA2140
extern const hkInternalClassEnum hkPointToPathConstraintDataEnums[1]; // retail 8204BC90
extern const hkClass hkPointToPathConstraintDataClass;
// retail object 82D1B98C, dynamic initialiser 82B4B400
const hkClass hkPointToPathConstraintDataClass(
    "hkPointToPathConstraintData",
    &hkConstraintDataClass, // parent
    0xa0, // sizeof(hkPointToPathConstraintData)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkPointToPathConstraintDataEnums),
    HK_COUNT_OF(hkPointToPathConstraintDataEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkPointToPathConstraintDataClass_Members),
    HK_COUNT_OF(hkPointToPathConstraintDataClass_Members), // members
    HK_NULL // defaults
    );
