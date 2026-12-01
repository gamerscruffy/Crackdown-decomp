// Havok reflection data for hkAction (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkActionClass_Members[4]; // retail 8204D850
extern const hkClass hkActionClass;
// retail object 82D1BE7C, dynamic initialiser 82B4C200
const hkClass hkActionClass(
    "hkAction",
    &hkReferencedObjectClass, // parent
    0x18, // sizeof(hkAction)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkActionClass_Members),
    HK_COUNT_OF(hkActionClass_Members), // members
    HK_NULL // defaults
    );
