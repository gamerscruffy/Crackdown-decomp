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

// PROVISIONAL name: static-init class registration for hkPairwiseCollisionFilter (retail 82B4CC10)
struct sFinishFlag_829DC010 { int m_finishing; };
struct sVtblBytes_829DC010 { unsigned char b[4]; };
extern void sub_829DC010(void* pObj, sFinishFlag_829DC010 flag);
extern void hkPairwiseCollisionFilter_Destroy_829DC0C8(unsigned* pObj);
extern unsigned g_HkClassReg_82D1C110[3];
void hkPairwiseCollisionFilter_RegisterClass_82B4CC10()
{
    sFinishFlag_829DC010 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0x20];
    sub_829DC010(tmp, flag);
    sVtblBytes_829DC010 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1C110[0] = (unsigned)"hkPairwiseCollisionFilter";
    g_HkClassReg_82D1C110[1] = (unsigned)hkPairwiseCollisionFilter_Destroy_829DC0C8;
    g_HkClassReg_82D1C110[2] = *(unsigned*)&vtbl;
}

// retail 829DC0C8 (PROVISIONAL name): class-registration destroy callback
void hkPairwiseCollisionFilter_Destroy_829DC0C8(unsigned* pObj)
{
    sFinishFlag_829DC010 flag;
    flag.m_finishing = 1;
    if (pObj)
        sub_829DC010(pObj, flag);
}
