// Havok reflection data for hkPoweredRagdollConstraintData (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkRagdollConstraintDataClass;
extern const hkInternalClassMember hkPoweredRagdollConstraintDataClass_Members[5]; // retail 8204DD30
extern const hkClass hkPoweredRagdollConstraintDataClass;
// retail object 82D1BFE8, dynamic initialiser 82B4C6A0
const hkClass hkPoweredRagdollConstraintDataClass(
    "hkPoweredRagdollConstraintData",
    &hkRagdollConstraintDataClass, // parent
    0xe0, // sizeof(hkPoweredRagdollConstraintData)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkPoweredRagdollConstraintDataClass_Members),
    HK_COUNT_OF(hkPoweredRagdollConstraintDataClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkPoweredRagdollConstraintData (retail 82B4C558)
struct sVtblBytes_82B4C558 { unsigned char b[4]; };
struct sFinishFlag_829A5250 { int m_finishing; };
extern void* hkRagdollConstraintData_FinishCtor_829A5250(void* pObj, sFinishFlag_829A5250 flag);
extern void* g_vtbl_8204DC5C[];
extern void hkPoweredRagdollConstraintData_Destroy_829A5B00(unsigned* pObj);
extern unsigned g_HkClassReg_82D1BF90[3];
void hkPoweredRagdollConstraintData_RegisterClass_82B4C558()
{
    sFinishFlag_829A5250 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0xE0];
    hkRagdollConstraintData_FinishCtor_829A5250(tmp, flag);
    *(void**)tmp = g_vtbl_8204DC5C;
    sVtblBytes_82B4C558 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1BF90[0] = (unsigned)"hkPoweredRagdollConstraintData";
    g_HkClassReg_82D1BF90[1] = (unsigned)hkPoweredRagdollConstraintData_Destroy_829A5B00;
    g_HkClassReg_82D1BF90[2] = *(unsigned*)&vtbl;
}

// retail 829A5B00 (PROVISIONAL name): class-registration destroy callback
void hkPoweredRagdollConstraintData_Destroy_829A5B00(unsigned* pObj)
{
    if (pObj)
    {
        sFinishFlag_829A5250 flag;
        flag.m_finishing = 1;
        hkRagdollConstraintData_FinishCtor_829A5250(pObj, flag);
        *(void**)pObj = g_vtbl_8204DC5C;
    }
}
