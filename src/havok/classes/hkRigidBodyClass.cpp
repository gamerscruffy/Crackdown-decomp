// Havok reflection data for hkRigidBody (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkEntityClass;
extern const hkClass hkRigidBodyClass;
// retail object 82D1BA88, dynamic initialiser 82B4B6C8
const hkClass hkRigidBodyClass(
    "hkRigidBody",
    &hkEntityClass, // parent
    0xc4, // sizeof(hkRigidBody)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    HK_NULL,
    0, // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkRigidBody (retail 82B4A3E0)
struct sVtblBytes_82B4A3E0 { unsigned char b[4]; };
struct sFinishFlag_8298A198 { int m_finishing; };
extern void sub_8298A198(void* pObj, sFinishFlag_8298A198 flag);
extern void* g_vtbl_8204A900[];
extern void hkRigidBody_Destroy_8298A2C8(unsigned* pObj);
extern unsigned g_HkClassReg_82D1B6A4[3];
void hkRigidBody_RegisterClass_82B4A3E0()
{
    sFinishFlag_8298A198 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0xC0];
    sub_8298A198(tmp, flag);
    *(void**)tmp = g_vtbl_8204A900;
    sVtblBytes_82B4A3E0 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1B6A4[0] = (unsigned)"hkRigidBody";
    g_HkClassReg_82D1B6A4[1] = (unsigned)hkRigidBody_Destroy_8298A2C8;
    g_HkClassReg_82D1B6A4[2] = *(unsigned*)&vtbl;
}

// retail 8298A2C8 (PROVISIONAL name): class-registration destroy callback
void hkRigidBody_Destroy_8298A2C8(unsigned* pObj)
{
    if (pObj)
    {
        sFinishFlag_8298A198 flag;
        flag.m_finishing = 1;
        sub_8298A198(pObj, flag);
        *(void**)pObj = g_vtbl_8204A900;
    }
}
