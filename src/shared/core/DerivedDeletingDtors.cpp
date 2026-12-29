// Scalar deleting destructors of classes derived from the base at 8234E560 (PROVISIONAL grouping and names). Each sets its
// vtable, runs its own destructor body, then the base destructor, and frees the object when bit 0 of the flags is set
// (cMemoryBlock + Deallocate inlined). Destructor bodies and vtables keep their retail addresses.
#include "fundamental/Memory.h"
struct cDerivedObject { void* m_pVTable; };
extern void BaseDtor_8234E560(cDerivedObject* pThis); // retail 8234E560

extern void BodyDtor_821FDBF8(cDerivedObject* pThis); // retail 821FDBF8
extern void* const g_vtbl_82082FB0[]; // retail 82082FB0
extern void BodyDtor_8220F900(cDerivedObject* pThis); // retail 8220F900
extern void* const g_vtbl_82084188[]; // retail 82084188
extern void BodyDtor_8220FB08(cDerivedObject* pThis); // retail 8220FB08
extern void* const g_vtbl_8208418C[]; // retail 8208418C
extern void BodyDtor_82249790(cDerivedObject* pThis); // retail 82249790
extern void* const g_vtbl_82084C38[]; // retail 82084C38
extern void BodyDtor_8224DAF0(cDerivedObject* pThis); // retail 8224DAF0
extern void* const g_vtbl_82085018[]; // retail 82085018
extern void BodyDtor_82316900(cDerivedObject* pThis); // retail 82316900
extern void* const g_vtbl_8208A74C[]; // retail 8208A74C
extern void BodyDtor_82316A00(cDerivedObject* pThis); // retail 82316A00
extern void* const g_vtbl_8208A750[]; // retail 8208A750
extern void VehicleDamageManager_ReleaseAll_8234F300(char* pPool); // retail 8234F300
extern void* const g_vtbl_82096EC4[]; // retail 82096EC4
extern void VehicleDamageManager_ReleaseAll_8234F3F8(char* pPool); // retail 8234F3F8
extern void* const g_vtbl_82096FBC[]; // retail 82096FBC
extern void VehicleDamageManager_ReleaseAll_8234F548(char* pPool); // retail 8234F548
extern void* const g_vtbl_82096FC0[]; // retail 82096FC0
extern void VehicleDamageManager_ReleaseAll_8234F7A0(char* pPool); // retail 8234F7A0
extern void* const g_vtbl_82096FC4[]; // retail 82096FC4
extern void VehicleDamageManager_ReleaseAll_8234F900(char* pPool); // retail 8234F900
extern void* const g_vtbl_82096FC8[]; // retail 82096FC8
extern void VehicleDamageManager_ReleaseAll_8234FB40(char* pPool); // retail 8234FB40
extern void* const g_vtbl_82096FCC[]; // retail 82096FCC
extern void VehicleDamageManager_ReleaseAll_8234FD48(char* pPool); // retail 8234FD48
extern void* const g_vtbl_82096FD0[]; // retail 82096FD0
extern void VehicleDamageManager_ReleaseAll_82350028(char* pPool); // retail 82350028
extern void* const g_vtbl_82096FD4[]; // retail 82096FD4
extern void VehicleDamageManager_ReleaseAll_82350290(char* pPool); // retail 82350290
extern void* const g_vtbl_82096FD8[]; // retail 82096FD8
extern void VehicleDamageManager_ReleaseAll_823504F8(char* pPool); // retail 823504F8
extern void* const g_vtbl_82096FDC[]; // retail 82096FDC
extern void BodyDtor_8236B1C0(cDerivedObject* pThis); // retail 8236B1C0
extern void* const g_vtbl_82099D88[]; // retail 82099D88
extern void BodyDtor_823C7408(cDerivedObject* pThis); // retail 823C7408
extern void* const g_vtbl_82099D8C[]; // retail 82099D8C
extern void BodyDtor_82371090(cDerivedObject* pThis); // retail 82371090
extern void* const g_vtbl_8209DD18[]; // retail 8209DD18
extern void BodyDtor_82376350(cDerivedObject* pThis); // retail 82376350
extern void* const g_vtbl_8209E018[]; // retail 8209E018
extern void BodyDtor_82384590(cDerivedObject* pThis); // retail 82384590
extern void* const g_vtbl_8209EE50[]; // retail 8209EE50
extern void BodyDtor_8239DF58(cDerivedObject* pThis); // retail 8239DF58
extern void* const g_vtbl_820A1904[]; // retail 820A1904
extern void BodyDtor_8239E1B0(cDerivedObject* pThis); // retail 8239E1B0
extern void* const g_vtbl_820A1AAC[]; // retail 820A1AAC
extern void BodyDtor_823BECE0(cDerivedObject* pThis); // retail 823BECE0
extern void* const g_vtbl_820A40F4[]; // retail 820A40F4
extern void BodyDtor_823BEE38(cDerivedObject* pThis); // retail 823BEE38
extern void* const g_vtbl_820A4150[]; // retail 820A4150
extern void BodyDtor_823BF118(cDerivedObject* pThis); // retail 823BF118
extern void* const g_vtbl_820A4154[]; // retail 820A4154
extern void BodyDtor_823C7640(cDerivedObject* pThis); // retail 823C7640
extern void* const g_vtbl_820A48F8[]; // retail 820A48F8
extern void BodyDtor_8246E7C8(cDerivedObject* pThis); // retail 8246E7C8
extern void* const g_vtbl_820ADFF8[]; // retail 820ADFF8
extern void BodyDtor_8246F598(cDerivedObject* pThis); // retail 8246F598
extern void* const g_vtbl_820ADE98[]; // retail 820ADE98
extern void BodyDtor_8246F860(cDerivedObject* pThis); // retail 8246F860
extern void* const g_vtbl_820ADE9C[]; // retail 820ADE9C
extern void BodyDtor_8246F9F0(cDerivedObject* pThis); // retail 8246F9F0
extern void* const g_vtbl_820ADEA0[]; // retail 820ADEA0
extern void BodyDtor_8246FCA8(cDerivedObject* pThis); // retail 8246FCA8
extern void* const g_vtbl_820ADEA4[]; // retail 820ADEA4
extern void BodyDtor_8246FDA0(cDerivedObject* pThis); // retail 8246FDA0
extern void* const g_vtbl_820ADEA8[]; // retail 820ADEA8
extern void BodyDtor_8246FE88(cDerivedObject* pThis); // retail 8246FE88
extern void* const g_vtbl_820ADEAC[]; // retail 820ADEAC
extern void BodyDtor_8246FF68(cDerivedObject* pThis); // retail 8246FF68
extern void* const g_vtbl_820ADEB0[]; // retail 820ADEB0
extern void BodyDtor_8254A190(cDerivedObject* pThis); // retail 8254A190
extern void* const g_vtbl_820C7438[]; // retail 820C7438
extern void BodyDtor_82580360(cDerivedObject* pThis); // retail 82580360
extern void* const g_vtbl_820CA8E8[]; // retail 820CA8E8
extern void BodyDtor_825FA170(cDerivedObject* pThis); // retail 825FA170
extern void* const g_vtbl_820D95A0[]; // retail 820D95A0
extern void BodyDtor_825FA970(cDerivedObject* pThis); // retail 825FA970
extern void* const g_vtbl_820D95B4[]; // retail 820D95B4
extern void BodyDtor_825FAC98(cDerivedObject* pThis); // retail 825FAC98
extern void* const g_vtbl_820DAC6C[]; // retail 820DAC6C
extern void BodyDtor_825FADE8(cDerivedObject* pThis); // retail 825FADE8
extern void* const g_vtbl_820DAC70[]; // retail 820DAC70
extern void BodyDtor_82710A90(cDerivedObject* pThis); // retail 82710A90
extern void* const g_vtbl_820EC3FC[]; // retail 820EC3FC
extern void BodyDtor_82710E58(cDerivedObject* pThis); // retail 82710E58
extern void* const g_vtbl_820EC3F8[]; // retail 820EC3F8
extern void BodyDtor_827130C0(cDerivedObject* pThis); // retail 827130C0
extern void* const g_vtbl_820EC598[]; // retail 820EC598
cDerivedObject* DeletingDtor_821FDA78(cDerivedObject* pThis, unsigned nFlags) // retail 821FDA78
{
    pThis->m_pVTable = (void*)g_vtbl_82082FB0;
    BodyDtor_821FDBF8(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8220F4D0(cDerivedObject* pThis, unsigned nFlags) // retail 8220F4D0
{
    pThis->m_pVTable = (void*)g_vtbl_82084188;
    BodyDtor_8220F900(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8220F548(cDerivedObject* pThis, unsigned nFlags) // retail 8220F548
{
    pThis->m_pVTable = (void*)g_vtbl_8208418C;
    BodyDtor_8220FB08(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82249170(cDerivedObject* pThis, unsigned nFlags) // retail 82249170
{
    pThis->m_pVTable = (void*)g_vtbl_82084C38;
    BodyDtor_82249790(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8224DA78(cDerivedObject* pThis, unsigned nFlags) // retail 8224DA78
{
    pThis->m_pVTable = (void*)g_vtbl_82085018;
    BodyDtor_8224DAF0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_823167A8(cDerivedObject* pThis, unsigned nFlags) // retail 823167A8
{
    pThis->m_pVTable = (void*)g_vtbl_8208A74C;
    BodyDtor_82316900(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82316820(cDerivedObject* pThis, unsigned nFlags) // retail 82316820
{
    pThis->m_pVTable = (void*)g_vtbl_8208A750;
    BodyDtor_82316A00(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234EDE8(cDerivedObject* pThis, unsigned nFlags) // retail 8234EDE8
{
    pThis->m_pVTable = (void*)g_vtbl_82096EC4;
    VehicleDamageManager_ReleaseAll_8234F300(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234EEC8(cDerivedObject* pThis, unsigned nFlags) // retail 8234EEC8
{
    pThis->m_pVTable = (void*)g_vtbl_82096FBC;
    VehicleDamageManager_ReleaseAll_8234F3F8(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234EF40(cDerivedObject* pThis, unsigned nFlags) // retail 8234EF40
{
    pThis->m_pVTable = (void*)g_vtbl_82096FC0;
    VehicleDamageManager_ReleaseAll_8234F548(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234EFB8(cDerivedObject* pThis, unsigned nFlags) // retail 8234EFB8
{
    pThis->m_pVTable = (void*)g_vtbl_82096FC4;
    VehicleDamageManager_ReleaseAll_8234F7A0(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F030(cDerivedObject* pThis, unsigned nFlags) // retail 8234F030
{
    pThis->m_pVTable = (void*)g_vtbl_82096FC8;
    VehicleDamageManager_ReleaseAll_8234F900(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F0A8(cDerivedObject* pThis, unsigned nFlags) // retail 8234F0A8
{
    pThis->m_pVTable = (void*)g_vtbl_82096FCC;
    VehicleDamageManager_ReleaseAll_8234FB40(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F120(cDerivedObject* pThis, unsigned nFlags) // retail 8234F120
{
    pThis->m_pVTable = (void*)g_vtbl_82096FD0;
    VehicleDamageManager_ReleaseAll_8234FD48(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F198(cDerivedObject* pThis, unsigned nFlags) // retail 8234F198
{
    pThis->m_pVTable = (void*)g_vtbl_82096FD4;
    VehicleDamageManager_ReleaseAll_82350028(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F210(cDerivedObject* pThis, unsigned nFlags) // retail 8234F210
{
    pThis->m_pVTable = (void*)g_vtbl_82096FD8;
    VehicleDamageManager_ReleaseAll_82350290(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8234F288(cDerivedObject* pThis, unsigned nFlags) // retail 8234F288
{
    pThis->m_pVTable = (void*)g_vtbl_82096FDC;
    VehicleDamageManager_ReleaseAll_823504F8(reinterpret_cast<char*>(pThis));
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8236B0D0(cDerivedObject* pThis, unsigned nFlags) // retail 8236B0D0
{
    pThis->m_pVTable = (void*)g_vtbl_82099D88;
    BodyDtor_8236B1C0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8236B148(cDerivedObject* pThis, unsigned nFlags) // retail 8236B148
{
    pThis->m_pVTable = (void*)g_vtbl_82099D8C;
    BodyDtor_823C7408(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82370D80(cDerivedObject* pThis, unsigned nFlags) // retail 82370D80
{
    pThis->m_pVTable = (void*)g_vtbl_8209DD18;
    BodyDtor_82371090(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82375F30(cDerivedObject* pThis, unsigned nFlags) // retail 82375F30
{
    pThis->m_pVTable = (void*)g_vtbl_8209E018;
    BodyDtor_82376350(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82383A78(cDerivedObject* pThis, unsigned nFlags) // retail 82383A78
{
    pThis->m_pVTable = (void*)g_vtbl_8209EE50;
    BodyDtor_82384590(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8239C2E0(cDerivedObject* pThis, unsigned nFlags) // retail 8239C2E0
{
    pThis->m_pVTable = (void*)g_vtbl_820A1904;
    BodyDtor_8239DF58(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8239D7E8(cDerivedObject* pThis, unsigned nFlags) // retail 8239D7E8
{
    pThis->m_pVTable = (void*)g_vtbl_820A1AAC;
    BodyDtor_8239E1B0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_823BEB78(cDerivedObject* pThis, unsigned nFlags) // retail 823BEB78
{
    pThis->m_pVTable = (void*)g_vtbl_820A40F4;
    BodyDtor_823BECE0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_823BEBF0(cDerivedObject* pThis, unsigned nFlags) // retail 823BEBF0
{
    pThis->m_pVTable = (void*)g_vtbl_820A4150;
    BodyDtor_823BEE38(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_823BEC68(cDerivedObject* pThis, unsigned nFlags) // retail 823BEC68
{
    pThis->m_pVTable = (void*)g_vtbl_820A4154;
    BodyDtor_823BF118(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_823C7390(cDerivedObject* pThis, unsigned nFlags) // retail 823C7390
{
    pThis->m_pVTable = (void*)g_vtbl_820A48F8;
    BodyDtor_823C7640(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246E750(cDerivedObject* pThis, unsigned nFlags) // retail 8246E750
{
    pThis->m_pVTable = (void*)g_vtbl_820ADFF8;
    BodyDtor_8246E7C8(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246EDE8(cDerivedObject* pThis, unsigned nFlags) // retail 8246EDE8
{
    pThis->m_pVTable = (void*)g_vtbl_820ADE98;
    BodyDtor_8246F598(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246EE60(cDerivedObject* pThis, unsigned nFlags) // retail 8246EE60
{
    pThis->m_pVTable = (void*)g_vtbl_820ADE9C;
    BodyDtor_8246F860(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246EED8(cDerivedObject* pThis, unsigned nFlags) // retail 8246EED8
{
    pThis->m_pVTable = (void*)g_vtbl_820ADEA0;
    BodyDtor_8246F9F0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246EF50(cDerivedObject* pThis, unsigned nFlags) // retail 8246EF50
{
    pThis->m_pVTable = (void*)g_vtbl_820ADEA4;
    BodyDtor_8246FCA8(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246EFC8(cDerivedObject* pThis, unsigned nFlags) // retail 8246EFC8
{
    pThis->m_pVTable = (void*)g_vtbl_820ADEA8;
    BodyDtor_8246FDA0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246F040(cDerivedObject* pThis, unsigned nFlags) // retail 8246F040
{
    pThis->m_pVTable = (void*)g_vtbl_820ADEAC;
    BodyDtor_8246FE88(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8246F0B8(cDerivedObject* pThis, unsigned nFlags) // retail 8246F0B8
{
    pThis->m_pVTable = (void*)g_vtbl_820ADEB0;
    BodyDtor_8246FF68(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_8254A118(cDerivedObject* pThis, unsigned nFlags) // retail 8254A118
{
    pThis->m_pVTable = (void*)g_vtbl_820C7438;
    BodyDtor_8254A190(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_825802E8(cDerivedObject* pThis, unsigned nFlags) // retail 825802E8
{
    pThis->m_pVTable = (void*)g_vtbl_820CA8E8;
    BodyDtor_82580360(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_825F84D0(cDerivedObject* pThis, unsigned nFlags) // retail 825F84D0
{
    pThis->m_pVTable = (void*)g_vtbl_820D95A0;
    BodyDtor_825FA170(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_825F8548(cDerivedObject* pThis, unsigned nFlags) // retail 825F8548
{
    pThis->m_pVTable = (void*)g_vtbl_820D95B4;
    BodyDtor_825FA970(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_825F85C0(cDerivedObject* pThis, unsigned nFlags) // retail 825F85C0
{
    pThis->m_pVTable = (void*)g_vtbl_820DAC6C;
    BodyDtor_825FAC98(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_825F8638(cDerivedObject* pThis, unsigned nFlags) // retail 825F8638
{
    pThis->m_pVTable = (void*)g_vtbl_820DAC70;
    BodyDtor_825FADE8(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_827109A0(cDerivedObject* pThis, unsigned nFlags) // retail 827109A0
{
    pThis->m_pVTable = (void*)g_vtbl_820EC3FC;
    BodyDtor_82710A90(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82710A18(cDerivedObject* pThis, unsigned nFlags) // retail 82710A18
{
    pThis->m_pVTable = (void*)g_vtbl_820EC3F8;
    BodyDtor_82710E58(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cDerivedObject* DeletingDtor_82713048(cDerivedObject* pThis, unsigned nFlags) // retail 82713048
{
    pThis->m_pVTable = (void*)g_vtbl_820EC598;
    BodyDtor_827130C0(pThis);
    BaseDtor_8234E560(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
