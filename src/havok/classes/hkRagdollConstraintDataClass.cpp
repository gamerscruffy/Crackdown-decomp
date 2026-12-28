// Havok reflection data for hkRagdollConstraintData (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkRagdollConstraintDataConstraintBasisAClass_Members[3]; // retail 8204DE20
extern const hkClass hkRagdollConstraintDataConstraintBasisAClass;
// retail object 82D1C00C, dynamic initialiser 82B4C708
const hkClass hkRagdollConstraintDataConstraintBasisAClass(
    "ConstraintBasisA",
    HK_NULL, // parent
    0x30, // sizeof(ConstraintBasisA)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkRagdollConstraintDataConstraintBasisAClass_Members),
    HK_COUNT_OF(hkRagdollConstraintDataConstraintBasisAClass_Members), // members
    HK_NULL // defaults
    );

extern const hkInternalClassMember hkRagdollConstraintDataConstraintBasisBClass_Members[3]; // retail 8204DE5C
extern const hkClass hkRagdollConstraintDataConstraintBasisBClass;
// retail object 82D1C030, dynamic initialiser 82B4C768
const hkClass hkRagdollConstraintDataConstraintBasisBClass(
    "ConstraintBasisB",
    HK_NULL, // parent
    0x30, // sizeof(ConstraintBasisB)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkRagdollConstraintDataConstraintBasisBClass_Members),
    HK_COUNT_OF(hkRagdollConstraintDataConstraintBasisBClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkConstraintDataClass;
extern const hkInternalClassMember hkRagdollConstraintDataClass_Members[9]; // retail 8204DE98
extern const hkClass hkRagdollConstraintDataClass;
// retail object 82D1C054, dynamic initialiser 82B4C7C8
const hkClass hkRagdollConstraintDataClass(
    "hkRagdollConstraintData",
    &hkConstraintDataClass, // parent
    0x90, // sizeof(hkRagdollConstraintData)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkRagdollConstraintDataClass_Members),
    HK_COUNT_OF(hkRagdollConstraintDataClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkRagdollConstraintData (retail 82B4C4A8)
struct sFinishFlag_829A5250 { int m_finishing; };
struct sVtblBytes_829A5250 { unsigned char b[4]; };
extern void* hkRagdollConstraintData_FinishCtor_829A5250(void* pObj, sFinishFlag_829A5250 flag);
extern void hkRagdollConstraintData_Destroy_829A52E0(unsigned* pObj);
extern unsigned g_HkClassReg_82D1BF80[3];
void hkRagdollConstraintData_RegisterClass_82B4C4A8()
{
    sFinishFlag_829A5250 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0x90];
    hkRagdollConstraintData_FinishCtor_829A5250(tmp, flag);
    sVtblBytes_829A5250 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1BF80[0] = (unsigned)"hkRagdollConstraintData";
    g_HkClassReg_82D1BF80[1] = (unsigned)hkRagdollConstraintData_Destroy_829A52E0;
    g_HkClassReg_82D1BF80[2] = *(unsigned*)&vtbl;
}

// retail 829A52E0 (PROVISIONAL name): class-registration destroy callback
void hkRagdollConstraintData_Destroy_829A52E0(unsigned* pObj)
{
    sFinishFlag_829A5250 flag;
    flag.m_finishing = 1;
    if (pObj)
        hkRagdollConstraintData_FinishCtor_829A5250(pObj, flag);
}
