// Havok reflection data for hkShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkShapeClass_Members[1]; // retail 82049CD8
extern const hkClass hkShapeClass;
// retail object 82D1B580, dynamic initialiser 82B4A038
const hkClass hkShapeClass(
    "hkShape",
    &hkReferencedObjectClass, // parent
    0xc, // sizeof(hkShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkShapeClass_Members),
    HK_COUNT_OF(hkShapeClass_Members), // members
    HK_NULL // defaults
    );
