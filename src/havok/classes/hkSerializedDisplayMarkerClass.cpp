// Havok reflection data for hkSerializedDisplayMarker (generated tables; names follow Havok 4.x <Name>Class / _Members).
// PROVISIONAL TU: one file per top-level class; the member/enum tables live in .rdata and are only
// declared here (contents not decompiled yet).
#include "../hkbase/class/hkClass.h"

extern const hkClass hkReferencedObjectClass;
extern const hkInternalClassMember hkSerializedDisplayMarkerClass_Members[1]; // retail 8204F24C
extern const hkClass hkSerializedDisplayMarkerClass;
// retail object 82D1C2B4, dynamic initialiser 82B4D290
const hkClass hkSerializedDisplayMarkerClass(
    "hkSerializedDisplayMarker",
    &hkReferencedObjectClass, // parent
    0x50, // sizeof(hkSerializedDisplayMarker)
    HK_NULL,
    0, // interfaces
    HK_NULL,
    0, // enums
    reinterpret_cast<const hkClassMember*>(hkSerializedDisplayMarkerClass_Members),
    HK_COUNT_OF(hkSerializedDisplayMarkerClass_Members), // members
    HK_NULL // defaults
    );

// PROVISIONAL name: static-init class registration for hkSerializedDisplayMarker (retail 82B4CD00)
extern void sub_829DCA38(unsigned* pOut, int a);
extern void sub_829DCB58(unsigned* pObj);
extern unsigned g_HkClassReg_82D1C11C[3];
void hkSerializedDisplayMarker_RegisterClass_82B4CD00()
{
    unsigned tmp[1];
    sub_829DCA38(tmp, 0);
    unsigned nHash = tmp[0];
    g_HkClassReg_82D1C11C[0] = (unsigned)"hkSerializedDisplayMarker";
    g_HkClassReg_82D1C11C[1] = (unsigned)sub_829DCB58;
    g_HkClassReg_82D1C11C[2] = nHash;
}

// retail 829DCB58 (PROVISIONAL name): class-registration destroy callback - deletes the object through its scalar-deleting destructor (829DCA38) when non-null
void sub_829DCB58(unsigned* pObj)
{
    if (pObj)
        sub_829DCA38(pObj, 1);
}
