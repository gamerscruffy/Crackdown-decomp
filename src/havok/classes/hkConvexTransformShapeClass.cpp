// Havok reflection data for hkConvexTransformShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkConvexShapeClass;
extern const hkInternalClassMember hkConvexTransformShapeClass_Members[2]; // retail 82048064
extern const hkClass hkConvexTransformShapeClass;
// retail object 82D1B0D8, dynamic initialiser 82B49310
const hkClass hkConvexTransformShapeClass(
    "hkConvexTransformShape",
    &hkConvexShapeClass, // parent
    0x60, // sizeof(hkConvexTransformShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkConvexTransformShapeClass_Members),
    HK_COUNT_OF(hkConvexTransformShapeClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkConvexTransformShape (retail 82B48AA0)
extern void sub_82958B30(unsigned* pOut, int a);
extern void sub_82958C08(unsigned* pObj);
extern unsigned g_HkClassReg_82D1AFB8[3];
void hkConvexTransformShape_RegisterClass_82B48AA0()
{
    unsigned tmp[1];
    sub_82958B30(tmp, 0);
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1AFB8[0] = (unsigned)"hkConvexTransformShape";
    g_HkClassReg_82D1AFB8[1] = (unsigned)sub_82958C08;
    g_HkClassReg_82D1AFB8[2] = nHash;
}

// retail 82958C08 (PROVISIONAL name): class-registration destroy callback - deletes the object through its scalar-deleting destructor (82958B30) when non-null
void sub_82958C08(unsigned* pObj)
{
    if (pObj)
        sub_82958B30(pObj, 1);
}
