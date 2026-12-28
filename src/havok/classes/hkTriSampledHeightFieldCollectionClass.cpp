// Havok reflection data for hkTriSampledHeightFieldCollection (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkShapeCollectionClass;
extern const hkInternalClassMember hkTriSampledHeightFieldCollectionClass_Members[2]; // retail 82048A3C
extern const hkClass hkTriSampledHeightFieldCollectionClass;
// retail object 82D1B45C, dynamic initialiser 82B49D10
const hkClass hkTriSampledHeightFieldCollectionClass(
    "hkTriSampledHeightFieldCollection",
    &hkShapeCollectionClass, // parent
    0x18, // sizeof(hkTriSampledHeightFieldCollection)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkTriSampledHeightFieldCollectionClass_Members),
    HK_COUNT_OF(hkTriSampledHeightFieldCollectionClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkTriSampledHeightFieldCollection (retail 82B49028)
struct sVtblBytes_82B49028 { unsigned char b[4]; };
extern void sub_82978AB8(void* pObj);
extern void* g_vtbl_82047E94[];
extern void hkTriSampledHeightFieldCollection_Destroy_8295EF60(unsigned* pObj);
extern unsigned g_HkClassReg_82D1AFF4[3];
void hkTriSampledHeightFieldCollection_RegisterClass_82B49028()
{
    __declspec(align(16)) unsigned char tmp[0x10];
    sub_82978AB8(tmp);
    *(void**)tmp = g_vtbl_82047E94;
    sVtblBytes_82B49028 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1AFF4[0] = (unsigned)"hkTriSampledHeightFieldCollection";
    g_HkClassReg_82D1AFF4[1] = (unsigned)hkTriSampledHeightFieldCollection_Destroy_8295EF60;
    g_HkClassReg_82D1AFF4[2] = *(unsigned*)&vtbl;
}

// retail 8295EF60 (PROVISIONAL name): class-registration destroy callback
void hkTriSampledHeightFieldCollection_Destroy_8295EF60(unsigned* pObj)
{
    if (pObj)
    {
        sub_82978AB8(pObj);
        *(void**)pObj = g_vtbl_82047E94;
    }
}
