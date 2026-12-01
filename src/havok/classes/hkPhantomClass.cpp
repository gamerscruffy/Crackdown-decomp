// Havok reflection data for hkPhantom (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkWorldObjectClass;
extern const hkInternalClassMember hkPhantomClass_Members[2]; // retail 8204D3A4
extern const hkClass hkPhantomClass;
// retail object 82D1BD5C, dynamic initialiser 82B4BED8
const hkClass hkPhantomClass(
    "hkPhantom",
    &hkWorldObjectClass, // parent
    0x68, // sizeof(hkPhantom)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkPhantomClass_Members),
    HK_COUNT_OF(hkPhantomClass_Members), // members
    HK_NULL // defaults
    );
