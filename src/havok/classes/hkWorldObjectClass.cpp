// Havok reflection data for hkWorldObject (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkWorldObjectClass_Members[5]; // retail 8204D718
extern const hkInternalClassEnum hkWorldObjectEnums[1]; // retail 8204D708
extern const hkClass hkWorldObjectClass;
// retail object 82D1BE10, dynamic initialiser 82B4C0D8
const hkClass hkWorldObjectClass(
    "hkWorldObject",
    &hkReferencedObjectClass, // parent
    0x50, // sizeof(hkWorldObject)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkWorldObjectEnums),
    HK_COUNT_OF(hkWorldObjectEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkWorldObjectClass_Members),
    HK_COUNT_OF(hkWorldObjectClass_Members), // members
    HK_NULL // defaults
    );
