// Havok reflection data for hkTransformShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkShapeClass;
extern const hkInternalClassMember hkTransformShapeClass_Members[3]; // retail 820489C8
extern const hkClass hkTransformShapeClass;
// retail object 82D1B414, dynamic initialiser 82B49C40
const hkClass hkTransformShapeClass(
    "hkTransformShape",
    &hkShapeClass, // parent
    0x60, // sizeof(hkTransformShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkTransformShapeClass_Members),
    HK_COUNT_OF(hkTransformShapeClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkTransformShape (retail 82B48F78)
extern void sub_8295E1A0(unsigned* pOut, int a);
extern void sub_8295E288(unsigned* pObj);
extern unsigned g_HkClassReg_82D1AFE8[3];
void hkTransformShape_RegisterClass_82B48F78()
{
    unsigned tmp[1];
    sub_8295E1A0(tmp, 0);
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1AFE8[0] = (unsigned)"hkTransformShape";
    g_HkClassReg_82D1AFE8[1] = (unsigned)sub_8295E288;
    g_HkClassReg_82D1AFE8[2] = nHash;
}

// retail 8295E288 (PROVISIONAL name): class-registration destroy callback - deletes the object through its scalar-deleting destructor (8295E1A0) when non-null
void sub_8295E288(unsigned* pObj)
{
    if (pObj)
        sub_8295E1A0(pObj, 1);
}
