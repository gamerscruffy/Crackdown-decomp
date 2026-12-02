// Scalar deleting destructors of classes with four vtables (at +0x00/+0x18/+0x20/+0x34; PROVISIONAL grouping and names).
// Each resets all four vtables, runs its destructor body and frees the object when bit 0 of the flags is set.
#include "fundamental/Memory.h"
struct cMultiBase { void* m_pVTable0; char pad0[0x14]; void* m_pVTable18; char pad1[4]; void* m_pVTable20; char pad2[0x10]; void* m_pVTable34; };

extern void BodyDtor_8226F5A8(cMultiBase* pThis); // retail 8226F5A8
extern void* const g_vtbl_82088074[]; // retail 82088074
extern void* const g_vtbl_820880AC[]; // retail 820880AC
extern void* const g_vtbl_820880C4[]; // retail 820880C4
extern void* const g_vtbl_820880DC[]; // retail 820880DC
extern void* const g_vtbl_82087848[]; // retail 82087848
extern void* const g_vtbl_82087880[]; // retail 82087880
extern void* const g_vtbl_82087898[]; // retail 82087898
extern void* const g_vtbl_820878B0[]; // retail 820878B0
extern void* const g_vtbl_82087D48[]; // retail 82087D48
extern void* const g_vtbl_82087D80[]; // retail 82087D80
extern void* const g_vtbl_82087D98[]; // retail 82087D98
extern void* const g_vtbl_82087DB0[]; // retail 82087DB0
extern void* const g_vtbl_82087E3C[]; // retail 82087E3C
extern void* const g_vtbl_82087E74[]; // retail 82087E74
extern void* const g_vtbl_82087E8C[]; // retail 82087E8C
extern void* const g_vtbl_82087EA4[]; // retail 82087EA4
extern void BodyDtor_82271DD8(cMultiBase* pThis); // retail 82271DD8
extern void* const g_vtbl_820879A8[]; // retail 820879A8
extern void* const g_vtbl_820879EC[]; // retail 820879EC
extern void* const g_vtbl_82087A04[]; // retail 82087A04
extern void* const g_vtbl_82087A1C[]; // retail 82087A1C
extern void* const g_vtbl_82087F1C[]; // retail 82087F1C
extern void* const g_vtbl_82087F54[]; // retail 82087F54
extern void* const g_vtbl_82087F6C[]; // retail 82087F6C
extern void* const g_vtbl_82087F84[]; // retail 82087F84
extern void* const g_vtbl_82087FFC[]; // retail 82087FFC
extern void* const g_vtbl_82088034[]; // retail 82088034
extern void* const g_vtbl_8208804C[]; // retail 8208804C
extern void* const g_vtbl_82088064[]; // retail 82088064
extern void* const g_vtbl_82088284[]; // retail 82088284
extern void* const g_vtbl_820882BC[]; // retail 820882BC
extern void* const g_vtbl_820882D4[]; // retail 820882D4
extern void* const g_vtbl_820882EC[]; // retail 820882EC
extern void* const g_vtbl_820880FC[]; // retail 820880FC
extern void* const g_vtbl_82088134[]; // retail 82088134
extern void* const g_vtbl_8208814C[]; // retail 8208814C
extern void* const g_vtbl_82088164[]; // retail 82088164
extern void* const g_vtbl_82087F8C[]; // retail 82087F8C
extern void* const g_vtbl_82087FC4[]; // retail 82087FC4
extern void* const g_vtbl_82087FDC[]; // retail 82087FDC
extern void* const g_vtbl_82087FF4[]; // retail 82087FF4
extern void* const g_vtbl_82087A94[]; // retail 82087A94
extern void* const g_vtbl_82087ACC[]; // retail 82087ACC
extern void* const g_vtbl_82087AE4[]; // retail 82087AE4
extern void* const g_vtbl_82087AFC[]; // retail 82087AFC
extern void* const g_vtbl_82087C68[]; // retail 82087C68
extern void* const g_vtbl_82087CA0[]; // retail 82087CA0
extern void* const g_vtbl_82087CB8[]; // retail 82087CB8
extern void* const g_vtbl_82087CD0[]; // retail 82087CD0
extern void* const g_vtbl_82087B04[]; // retail 82087B04
extern void* const g_vtbl_82087B3C[]; // retail 82087B3C
extern void* const g_vtbl_82087B54[]; // retail 82087B54
extern void* const g_vtbl_82087B6C[]; // retail 82087B6C
extern void* const g_vtbl_820878B8[]; // retail 820878B8
extern void* const g_vtbl_820878F0[]; // retail 820878F0
extern void* const g_vtbl_82087908[]; // retail 82087908
extern void* const g_vtbl_82087920[]; // retail 82087920
extern void* const g_vtbl_82087B74[]; // retail 82087B74
extern void* const g_vtbl_82087BAC[]; // retail 82087BAC
extern void* const g_vtbl_82087BC4[]; // retail 82087BC4
extern void* const g_vtbl_82087BDC[]; // retail 82087BDC
extern void* const g_vtbl_8208816C[]; // retail 8208816C
extern void* const g_vtbl_820881A4[]; // retail 820881A4
extern void* const g_vtbl_820881BC[]; // retail 820881BC
extern void* const g_vtbl_820881D4[]; // retail 820881D4
extern void* const g_vtbl_820881DC[]; // retail 820881DC
extern void* const g_vtbl_82088214[]; // retail 82088214
extern void* const g_vtbl_8208822C[]; // retail 8208822C
extern void* const g_vtbl_82088244[]; // retail 82088244

cMultiBase* DeletingDtor_8226F930(cMultiBase* pThis, unsigned nFlags) // retail 8226F930
{
    pThis->m_pVTable0 = (void*)g_vtbl_82088074;
    pThis->m_pVTable18 = (void*)g_vtbl_820880AC;
    pThis->m_pVTable20 = (void*)g_vtbl_820880C4;
    pThis->m_pVTable34 = (void*)g_vtbl_820880DC;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82270050(cMultiBase* pThis, unsigned nFlags) // retail 82270050
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087848;
    pThis->m_pVTable18 = (void*)g_vtbl_82087880;
    pThis->m_pVTable20 = (void*)g_vtbl_82087898;
    pThis->m_pVTable34 = (void*)g_vtbl_820878B0;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82270328(cMultiBase* pThis, unsigned nFlags) // retail 82270328
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087D48;
    pThis->m_pVTable18 = (void*)g_vtbl_82087D80;
    pThis->m_pVTable20 = (void*)g_vtbl_82087D98;
    pThis->m_pVTable34 = (void*)g_vtbl_82087DB0;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82270558(cMultiBase* pThis, unsigned nFlags) // retail 82270558
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087E3C;
    pThis->m_pVTable18 = (void*)g_vtbl_82087E74;
    pThis->m_pVTable20 = (void*)g_vtbl_82087E8C;
    pThis->m_pVTable34 = (void*)g_vtbl_82087EA4;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82270FF8(cMultiBase* pThis, unsigned nFlags) // retail 82270FF8
{
    pThis->m_pVTable0 = (void*)g_vtbl_820879A8;
    pThis->m_pVTable18 = (void*)g_vtbl_820879EC;
    pThis->m_pVTable20 = (void*)g_vtbl_82087A04;
    pThis->m_pVTable34 = (void*)g_vtbl_82087A1C;
    BodyDtor_82271DD8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_822742E8(cMultiBase* pThis, unsigned nFlags) // retail 822742E8
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087F1C;
    pThis->m_pVTable18 = (void*)g_vtbl_82087F54;
    pThis->m_pVTable20 = (void*)g_vtbl_82087F6C;
    pThis->m_pVTable34 = (void*)g_vtbl_82087F84;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82274668(cMultiBase* pThis, unsigned nFlags) // retail 82274668
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087FFC;
    pThis->m_pVTable18 = (void*)g_vtbl_82088034;
    pThis->m_pVTable20 = (void*)g_vtbl_8208804C;
    pThis->m_pVTable34 = (void*)g_vtbl_82088064;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82276BA8(cMultiBase* pThis, unsigned nFlags) // retail 82276BA8
{
    pThis->m_pVTable0 = (void*)g_vtbl_82088284;
    pThis->m_pVTable18 = (void*)g_vtbl_820882BC;
    pThis->m_pVTable20 = (void*)g_vtbl_820882D4;
    pThis->m_pVTable34 = (void*)g_vtbl_820882EC;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82278A80(cMultiBase* pThis, unsigned nFlags) // retail 82278A80
{
    pThis->m_pVTable0 = (void*)g_vtbl_820880FC;
    pThis->m_pVTable18 = (void*)g_vtbl_82088134;
    pThis->m_pVTable20 = (void*)g_vtbl_8208814C;
    pThis->m_pVTable34 = (void*)g_vtbl_82088164;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82279790(cMultiBase* pThis, unsigned nFlags) // retail 82279790
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087F8C;
    pThis->m_pVTable18 = (void*)g_vtbl_82087FC4;
    pThis->m_pVTable20 = (void*)g_vtbl_82087FDC;
    pThis->m_pVTable34 = (void*)g_vtbl_82087FF4;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_82279E38(cMultiBase* pThis, unsigned nFlags) // retail 82279E38
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087A94;
    pThis->m_pVTable18 = (void*)g_vtbl_82087ACC;
    pThis->m_pVTable20 = (void*)g_vtbl_82087AE4;
    pThis->m_pVTable34 = (void*)g_vtbl_82087AFC;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227A640(cMultiBase* pThis, unsigned nFlags) // retail 8227A640
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087C68;
    pThis->m_pVTable18 = (void*)g_vtbl_82087CA0;
    pThis->m_pVTable20 = (void*)g_vtbl_82087CB8;
    pThis->m_pVTable34 = (void*)g_vtbl_82087CD0;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227CE30(cMultiBase* pThis, unsigned nFlags) // retail 8227CE30
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087B04;
    pThis->m_pVTable18 = (void*)g_vtbl_82087B3C;
    pThis->m_pVTable20 = (void*)g_vtbl_82087B54;
    pThis->m_pVTable34 = (void*)g_vtbl_82087B6C;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227D050(cMultiBase* pThis, unsigned nFlags) // retail 8227D050
{
    pThis->m_pVTable0 = (void*)g_vtbl_820878B8;
    pThis->m_pVTable18 = (void*)g_vtbl_820878F0;
    pThis->m_pVTable20 = (void*)g_vtbl_82087908;
    pThis->m_pVTable34 = (void*)g_vtbl_82087920;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227D480(cMultiBase* pThis, unsigned nFlags) // retail 8227D480
{
    pThis->m_pVTable0 = (void*)g_vtbl_82087B74;
    pThis->m_pVTable18 = (void*)g_vtbl_82087BAC;
    pThis->m_pVTable20 = (void*)g_vtbl_82087BC4;
    pThis->m_pVTable34 = (void*)g_vtbl_82087BDC;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227E098(cMultiBase* pThis, unsigned nFlags) // retail 8227E098
{
    pThis->m_pVTable0 = (void*)g_vtbl_8208816C;
    pThis->m_pVTable18 = (void*)g_vtbl_820881A4;
    pThis->m_pVTable20 = (void*)g_vtbl_820881BC;
    pThis->m_pVTable34 = (void*)g_vtbl_820881D4;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cMultiBase* DeletingDtor_8227E318(cMultiBase* pThis, unsigned nFlags) // retail 8227E318
{
    pThis->m_pVTable0 = (void*)g_vtbl_820881DC;
    pThis->m_pVTable18 = (void*)g_vtbl_82088214;
    pThis->m_pVTable20 = (void*)g_vtbl_8208822C;
    pThis->m_pVTable34 = (void*)g_vtbl_82088244;
    BodyDtor_8226F5A8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
