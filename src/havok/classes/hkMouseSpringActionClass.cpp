// Havok reflection data for hkMouseSpringAction (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkUnaryActionClass;
extern const hkInternalClassMember hkMouseSpringActionClass_Members[6]; // retail 8204F0C0
extern const hkClass hkMouseSpringActionClass;
// retail object 82D1C200, dynamic initialiser 82B4D098
const hkClass hkMouseSpringActionClass(
    "hkMouseSpringAction",
    &hkUnaryActionClass, // parent
    0x50, // sizeof(hkMouseSpringAction)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkMouseSpringActionClass_Members),
    HK_COUNT_OF(hkMouseSpringActionClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkMouseSpringAction (retail 82B4CBA0)
struct sFinishFlag_829DB658 { int m_finishing; };
struct sVtblBytes_829DB658 { unsigned char b[4]; };
extern void* hkMouseSpringAction_FinishCtor_829DB658(void* pObj, sFinishFlag_829DB658 flag);
extern void hkMouseSpringAction_Destroy_829DB6C8(unsigned* pObj);
extern unsigned g_HkClassReg_82D1C104[3];
void hkMouseSpringAction_RegisterClass_82B4CBA0()
{
    sFinishFlag_829DB658 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0x50];
    hkMouseSpringAction_FinishCtor_829DB658(tmp, flag);
    sVtblBytes_829DB658 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1C104[0] = (unsigned)"hkMouseSpringAction";
    g_HkClassReg_82D1C104[1] = (unsigned)hkMouseSpringAction_Destroy_829DB6C8;
    g_HkClassReg_82D1C104[2] = *(unsigned*)&vtbl;
}

// retail 829DB6C8 (PROVISIONAL name): class-registration destroy callback
void hkMouseSpringAction_Destroy_829DB6C8(unsigned* pObj)
{
    sFinishFlag_829DB658 flag;
    flag.m_finishing = 1;
    if (pObj)
        hkMouseSpringAction_FinishCtor_829DB658(pObj, flag);
}
