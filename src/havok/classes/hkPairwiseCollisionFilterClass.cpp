// Havok reflection data for hkPairwiseCollisionFilter (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkPairwiseCollisionFilterCollisionPairClass_Members[2]; // retail 8204F14C
extern const hkClass hkPairwiseCollisionFilterCollisionPairClass;
// retail object 82D1C248, dynamic initialiser 82B4D100
const hkClass hkPairwiseCollisionFilterCollisionPairClass(
    "CollisionPair",
    HK_NULL, // parent
    0x8, // sizeof(CollisionPair)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkPairwiseCollisionFilterCollisionPairClass_Members),
    HK_COUNT_OF(hkPairwiseCollisionFilterCollisionPairClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkCollisionFilterClass;
extern const hkInternalClassMember hkPairwiseCollisionFilterClass_Members[1]; // retail 8204F174
extern const hkClass hkPairwiseCollisionFilterClass;
// retail object 82D1C224, dynamic initialiser 82B4D160
const hkClass hkPairwiseCollisionFilterClass(
    "hkPairwiseCollisionFilter",
    &hkCollisionFilterClass, // parent
    0x28, // sizeof(hkPairwiseCollisionFilter)
    HK_NULL,
    1, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkPairwiseCollisionFilterClass_Members),
    HK_COUNT_OF(hkPairwiseCollisionFilterClass_Members), // members
    HK_NULL // defaults
    );
