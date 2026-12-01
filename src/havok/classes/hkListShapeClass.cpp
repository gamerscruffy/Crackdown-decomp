// Havok reflection data for hkListShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkListShapeChildInfoClass_Members[2]; // retail 820483C8
extern const hkClass hkListShapeChildInfoClass;
// retail object 82D1B1D4, dynamic initialiser 82B495D8
const hkClass hkListShapeChildInfoClass(
    "ChildInfo",
    HK_NULL, // parent
    0x8, // sizeof(ChildInfo)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkListShapeChildInfoClass_Members),
    HK_COUNT_OF(hkListShapeChildInfoClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkShapeCollectionClass;
extern const hkInternalClassMember hkListShapeClass_Members[1]; // retail 820483F0
extern const hkClass hkListShapeClass;
// retail object 82D1B1F8, dynamic initialiser 82B49638
const hkClass hkListShapeClass(
    "hkListShape",
    &hkShapeCollectionClass, // parent
    0x1c, // sizeof(hkListShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkListShapeClass_Members),
    HK_COUNT_OF(hkListShapeClass_Members), // members
    HK_NULL // defaults
    );
