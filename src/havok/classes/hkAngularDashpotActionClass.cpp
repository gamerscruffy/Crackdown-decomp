// Havok reflection data for hkAngularDashpotAction (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkBinaryActionClass;
extern const hkInternalClassMember hkAngularDashpotActionClass_Members[3]; // retail 8204EE8C
extern const hkClass hkAngularDashpotActionClass;
// retail object 82D1C128, dynamic initialiser 82B4CE30
const hkClass hkAngularDashpotActionClass(
    "hkAngularDashpotAction",
    &hkBinaryActionClass, // parent
    0x40, // sizeof(hkAngularDashpotAction)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkAngularDashpotActionClass_Members),
    HK_COUNT_OF(hkAngularDashpotActionClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkAngularDashpotAction (retail 82B4C9A0)
struct sVtblBytes_82B4C9A0 { unsigned char b[4]; };
extern unsigned* CtorFill4F800000AndMemset(unsigned* p); // retail 8213E250
extern void sub_8294E030(void* p, int nValue, int nSize);
extern const float g_f820ED650;
extern void* g_vtbl_8204EBAC[];
extern void hkAngularDashpotAction_Destroy_829DA018(unsigned* pObj);
extern unsigned g_HkClassReg_82D1C0EC[3];
void hkAngularDashpotAction_RegisterClass_82B4C9A0()
{
    __declspec(align(16)) unsigned char tmp[0x30];
    float f = g_f820ED650;
    *(void**)tmp = g_vtbl_8204EBAC;
    *(short*)(tmp + 6) = 1;
    float* pV = (float*)(tmp + 0x20);
    pV[0] = f;
    pV[1] = f;
    pV[2] = f;
    pV[3] = f;
    sub_8294E030(pV, 0xff, 0x10);
    sVtblBytes_82B4C9A0 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1C0EC[0] = (unsigned)"hkAngularDashpotAction";
    g_HkClassReg_82D1C0EC[1] = (unsigned)hkAngularDashpotAction_Destroy_829DA018;
    g_HkClassReg_82D1C0EC[2] = *(unsigned*)&vtbl;
}

// retail 829DA018 (PROVISIONAL name): class-registration destroy callback
void hkAngularDashpotAction_Destroy_829DA018(unsigned* pObj)
{
    if (pObj)
    {
        *(short*)((char*)pObj + 6) = 1;
        *(void**)pObj = g_vtbl_8204EBAC;
        CtorFill4F800000AndMemset(pObj + 8);
    }
}
