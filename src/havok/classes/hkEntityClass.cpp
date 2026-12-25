// Havok reflection data for hkEntity (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkWorldObjectClass;
extern const hkInternalClassMember hkEntityClass_Members[17]; // retail 8204B610
extern const hkClass hkEntityClass;
// retail object 82D1B794, dynamic initialiser 82B4AE68
const hkClass hkEntityClass(
    "hkEntity",
    &hkWorldObjectClass, // parent
    0xc4, // sizeof(hkEntity)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkEntityClass_Members),
    HK_COUNT_OF(hkEntityClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkEntity (retail 82B4A520)
extern void sub_8298A198(unsigned* pOut, int a);
extern void sub_8298B748(unsigned* pObj);
extern unsigned g_HkClassReg_82D1B6B0[3];
void hkEntity_RegisterClass_82B4A520()
{
    unsigned tmp[1];
    sub_8298A198(tmp, 0);
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1B6B0[0] = (unsigned)"hkEntity";
    g_HkClassReg_82D1B6B0[1] = (unsigned)sub_8298B748;
    g_HkClassReg_82D1B6B0[2] = nHash;
}

// retail 8298B748 (PROVISIONAL name): class-registration destroy callback - deletes the object through its scalar-deleting destructor (8298A198) when non-null
void sub_8298B748(unsigned* pObj)
{
    if (pObj)
        sub_8298A198(pObj, 1);
}
