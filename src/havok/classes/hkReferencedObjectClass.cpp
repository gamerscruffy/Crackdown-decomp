// Havok reflection data for hkReferencedObject (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkBaseObjectClass;
extern const hkInternalClassMember hkReferencedObjectClass_Members[2]; // retail 82062978
extern const hkClass hkReferencedObjectClass;
// retail object 82D2FCE8, dynamic initialiser 82B517C8
const hkClass hkReferencedObjectClass(
    "hkReferencedObject",
    &hkBaseObjectClass, // parent
    0x8, // sizeof(hkReferencedObject)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkReferencedObjectClass_Members),
    HK_COUNT_OF(hkReferencedObjectClass_Members), // members
    HK_NULL // defaults
    );
