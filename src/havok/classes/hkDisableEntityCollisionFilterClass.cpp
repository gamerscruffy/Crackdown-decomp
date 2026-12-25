// Havok reflection data for hkDisableEntityCollisionFilter (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkCollisionFilterClass;
extern const hkInternalClassMember hkDisableEntityCollisionFilterClass_Members[1]; // retail 8204EF68
extern const hkClass hkDisableEntityCollisionFilterClass;
// retail object 82D1C194, dynamic initialiser 82B4CF68
const hkClass hkDisableEntityCollisionFilterClass(
    "hkDisableEntityCollisionFilter",
    &hkCollisionFilterClass, // parent
    0x28, // sizeof(hkDisableEntityCollisionFilter)
    HK_NULL,
    1, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkDisableEntityCollisionFilterClass_Members),
    HK_COUNT_OF(hkDisableEntityCollisionFilterClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkDisableEntityCollisionFilter (retail 82B4CAF0)
extern void sub_829DAE98(unsigned* pOut, int a);
extern void sub_829DAF50(unsigned* pObj);
extern unsigned g_HkClassReg_82D1C0F8[3];
void hkDisableEntityCollisionFilter_RegisterClass_82B4CAF0()
{
    unsigned tmp[1];
    sub_829DAE98(tmp, 0);
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1C0F8[0] = (unsigned)"hkDisableEntityCollisionFilter";
    g_HkClassReg_82D1C0F8[1] = (unsigned)sub_829DAF50;
    g_HkClassReg_82D1C0F8[2] = nHash;
}

// retail 829DAF50 (PROVISIONAL name): class-registration destroy callback - deletes the object through its scalar-deleting destructor (829DAE98) when non-null
void sub_829DAF50(unsigned* pObj)
{
    if (pObj)
        sub_829DAE98(pObj, 1);
}
