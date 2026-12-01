// Havok reflection data for hkWorldCinfo (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkWorldCinfoClass_Members[25]; // retail 82BA21A0
extern const hkInternalClassEnum hkWorldCinfoEnums[4]; // retail 8204C8B0
extern const hkClass hkWorldCinfoClass;
// retail object 82D1BC5C, dynamic initialiser 82B4BC08
const hkClass hkWorldCinfoClass(
    "hkWorldCinfo",
    &hkReferencedObjectClass, // parent
    0xa0, // sizeof(hkWorldCinfo)
    HK_NULL,
    0, // interfaces
    reinterpret_cast<const hkClassEnum*>(hkWorldCinfoEnums),
    HK_COUNT_OF(hkWorldCinfoEnums), // enums
    reinterpret_cast<const hkClassMember*>(hkWorldCinfoClass_Members),
    HK_COUNT_OF(hkWorldCinfoClass_Members), // members
    HK_NULL // defaults
    );
