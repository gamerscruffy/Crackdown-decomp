// Havok reflection data for hkFastMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkMeshShapeClass;
extern const hkClass hkFastMeshShapeClass;
// retail object 82D1B18C, dynamic initialiser 82B49510
const hkClass hkFastMeshShapeClass(
    "hkFastMeshShape",
    &hkMeshShapeClass, // parent
    0x40, // sizeof(hkFastMeshShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    HK_NULL,
    0, // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkFastMeshShape (retail 82B48CC8)
extern void sub_82958850(unsigned* pOut, int a);
extern void sub_8295B690();
extern unsigned g_HkClassReg_82D1AFD0[3];
extern const char g_szHkLiteral_82047A84[];
void hkFastMeshShape_RegisterClass_82B48CC8()
{
    unsigned tmp[1];
    sub_82958850(tmp, 0);
    tmp[0] = (unsigned)g_szHkLiteral_82047A84;
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1AFD0[0] = (unsigned)"hkFastMeshShape";
    g_HkClassReg_82D1AFD0[1] = (unsigned)sub_8295B690;
    g_HkClassReg_82D1AFD0[2] = nHash;
}
