// Havok reflection data for hkStorageMeshShape (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkInternalClassMember hkStorageMeshShapeSubpartStorageClass_Members[6]; // retail 820488E0
extern const hkClass hkStorageMeshShapeSubpartStorageClass;
// retail object 82D1B3A8, dynamic initialiser 82B49B10
const hkClass hkStorageMeshShapeSubpartStorageClass(
    "SubpartStorage",
    HK_NULL, // parent
    0x48, // sizeof(SubpartStorage)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkStorageMeshShapeSubpartStorageClass_Members),
    HK_COUNT_OF(hkStorageMeshShapeSubpartStorageClass_Members), // members
    HK_NULL // defaults
    );

extern const hkClass hkMeshShapeClass;
extern const hkInternalClassMember hkStorageMeshShapeClass_Members[1]; // retail 82048958
extern const hkClass hkStorageMeshShapeClass;
// retail object 82D1B3CC, dynamic initialiser 82B49B70
const hkClass hkStorageMeshShapeClass(
    "hkStorageMeshShape",
    &hkMeshShapeClass, // parent
    0x50, // sizeof(hkStorageMeshShape)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkStorageMeshShapeClass_Members),
    HK_COUNT_OF(hkStorageMeshShapeClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkStorageMeshShape (retail 82B48EC8)
struct sFinishFlag_8295D1E0 { int m_finishing; };
struct sVtblBytes_8295D1E0 { unsigned char b[4]; };
extern void* hkStorageMeshShape_FinishCtor_8295D1E0(void* pObj, sFinishFlag_8295D1E0 flag);
extern void hkStorageMeshShape_Destroy_8295D3E8(unsigned* pObj);
extern unsigned g_HkClassReg_82D1AFDC[3];
void hkStorageMeshShape_RegisterClass_82B48EC8()
{
    sFinishFlag_8295D1E0 flag;
    flag.m_finishing = 0;
    __declspec(align(16)) unsigned char tmp[0x50];
    hkStorageMeshShape_FinishCtor_8295D1E0(tmp, flag);
    sVtblBytes_8295D1E0 vtbl;
    vtbl.b[0] = tmp[0];
    vtbl.b[1] = tmp[1];
    vtbl.b[2] = tmp[2];
    vtbl.b[3] = tmp[3];
    g_HkClassReg_82D1AFDC[0] = (unsigned)"hkStorageMeshShape";
    g_HkClassReg_82D1AFDC[1] = (unsigned)hkStorageMeshShape_Destroy_8295D3E8;
    g_HkClassReg_82D1AFDC[2] = *(unsigned*)&vtbl;
}

// retail 8295D3E8 (PROVISIONAL name): class-registration destroy callback
void hkStorageMeshShape_Destroy_8295D3E8(unsigned* pObj)
{
    sFinishFlag_8295D1E0 flag;
    flag.m_finishing = 1;
    if (pObj)
        hkStorageMeshShape_FinishCtor_8295D1E0(pObj, flag);
}
