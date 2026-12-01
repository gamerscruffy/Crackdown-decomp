// Havok reflection data for hkMoppCode (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkMoppCodeCodeInfoClass_Members[1]; // retail 8204DCA0
extern const hkClass hkMoppCodeCodeInfoClass;
// retail object 82D1BFA0, dynamic initialiser 82B4C5D8
const hkClass hkMoppCodeCodeInfoClass(
    "CodeInfo",
    HK_NULL, // parent
    0x10, // sizeof(CodeInfo)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMoppCodeCodeInfoClass_Members),
    HK_COUNT_OF(hkMoppCodeCodeInfoClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkMoppCodeClass_Members[2]; // retail 8204DCB4
extern const hkClass hkMoppCodeClass;
// retail object 82D1BFC4, dynamic initialiser 82B4C638
const hkClass hkMoppCodeClass(
    "hkMoppCode",
    &hkReferencedObjectClass, // parent
    0x30, // sizeof(hkMoppCode)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMoppCodeClass_Members),
    HK_COUNT_OF(hkMoppCodeClass_Members), // members
    HK_NULL // defaults
    );
