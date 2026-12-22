// Havok reflection data for hkConvexPieceMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkShapeCollectionClass;
extern const hkInternalClassMember hkConvexPieceMeshShapeClass_Members[3]; // retail 8204801C
extern const hkClass hkConvexPieceMeshShapeClass;
// retail object 82D1B0B4, dynamic initialiser 82B492A8
const hkClass hkConvexPieceMeshShapeClass(
    "hkConvexPieceMeshShape",
    &hkShapeCollectionClass, // parent
    0x1c, // sizeof(hkConvexPieceMeshShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkConvexPieceMeshShapeClass_Members),
    HK_COUNT_OF(hkConvexPieceMeshShapeClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkConvexPieceMeshShape (retail 82B48BD0)
extern void sub_82978AB8(unsigned* pOut);
extern void sub_82959BE8();
extern unsigned g_HkClassReg_82D1AFC4[3];
extern const char g_szHkLiteral_82047948[];
void hkConvexPieceMeshShape_RegisterClass_82B48BD0()
{
    unsigned tmp[1];
    sub_82978AB8(tmp);
    tmp[0] = (unsigned)g_szHkLiteral_82047948;
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1AFC4[0] = (unsigned)"hkConvexPieceMeshShape";
    g_HkClassReg_82D1AFC4[1] = (unsigned)sub_82959BE8;
    g_HkClassReg_82D1AFC4[2] = nHash;
}
