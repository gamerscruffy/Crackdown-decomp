// Scalar deleting destructors of classes with only their own destructor body (PROVISIONAL grouping and names). Each sets its
// vtable, runs its own destructor body and frees the object when bit 0 of the flags is set
// (cMemoryBlock + Deallocate inlined). Destructor bodies and vtables keep their retail addresses.
#include "fundamental/Memory.h"
struct cBodyObject { void* m_pVTable; };

extern void BodyDtor_82134D80(cBodyObject* pThis); // retail 82134D80
extern void* const g_vtbl_82074D6C[]; // retail 82074D6C
extern void BodyDtor_82AB4678(cBodyObject* pThis); // retail 82AB4678
extern void* const g_vtbl_8207CC9C[]; // retail 8207CC9C
extern void BodyDtor_821CB420(cBodyObject* pThis); // retail 821CB420
extern void* const g_vtbl_8207F840[]; // retail 8207F840
extern void BodyDtor_82407E38(cBodyObject* pThis); // retail 82407E38
extern void* const g_vtbl_820A7F9C[]; // retail 820A7F9C
extern void BodyDtor_8245B890(cBodyObject* pThis); // retail 8245B890
extern void* const g_vtbl_820ACB50[]; // retail 820ACB50
extern void BodyDtor_8245B9B8(cBodyObject* pThis); // retail 8245B9B8
extern void* const g_vtbl_820ACE24[]; // retail 820ACE24
extern void BodyDtor_8245B938(cBodyObject* pThis); // retail 8245B938
extern void* const g_vtbl_820ACE50[]; // retail 820ACE50
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DACBC[]; // retail 820DACBC
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAD34[]; // retail 820DAD34
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAD88[]; // retail 820DAD88
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAEB8[]; // retail 820DAEB8
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAF28[]; // retail 820DAF28
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAF7C[]; // retail 820DAF7C
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DAFAC[]; // retail 820DAFAC
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DB024[]; // retail 820DB024
extern void BodyDtor_825E97C0(cBodyObject* pThis); // retail 825E97C0
extern void* const g_vtbl_820DB07C[]; // retail 820DB07C
extern void BodyDtor_82697740(cBodyObject* pThis); // retail 82697740
extern void* const g_vtbl_820E6040[]; // retail 820E6040
extern void BodyDtor_82695258(cBodyObject* pThis); // retail 82695258
extern void* const g_vtbl_820E6068[]; // retail 820E6068
extern void BodyDtor_82695300(cBodyObject* pThis); // retail 82695300
extern void* const g_vtbl_820E681C[]; // retail 820E681C
extern void BodyDtor_82695370(cBodyObject* pThis); // retail 82695370
extern void* const g_vtbl_820E68C0[]; // retail 820E68C0
extern void BodyDtor_826977E8(cBodyObject* pThis); // retail 826977E8
extern void* const g_vtbl_820E7078[]; // retail 820E7078
cBodyObject* DeletingDtor_82135DF0(cBodyObject* pThis, unsigned nFlags) // retail 82135DF0
{
    pThis->m_pVTable = (void*)g_vtbl_82074D6C;
    BodyDtor_82134D80(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82189810(cBodyObject* pThis, unsigned nFlags) // retail 82189810
{
    pThis->m_pVTable = (void*)g_vtbl_8207CC9C;
    BodyDtor_82AB4678(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_821CADE8(cBodyObject* pThis, unsigned nFlags) // retail 821CADE8
{
    pThis->m_pVTable = (void*)g_vtbl_8207F840;
    BodyDtor_821CB420(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82406AC0(cBodyObject* pThis, unsigned nFlags) // retail 82406AC0
{
    pThis->m_pVTable = (void*)g_vtbl_820A7F9C;
    BodyDtor_82407E38(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82459E08(cBodyObject* pThis, unsigned nFlags) // retail 82459E08
{
    pThis->m_pVTable = (void*)g_vtbl_820ACB50;
    BodyDtor_8245B890(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82459EE0(cBodyObject* pThis, unsigned nFlags) // retail 82459EE0
{
    pThis->m_pVTable = (void*)g_vtbl_820ACE24;
    BodyDtor_8245B9B8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82459F50(cBodyObject* pThis, unsigned nFlags) // retail 82459F50
{
    pThis->m_pVTable = (void*)g_vtbl_820ACE50;
    BodyDtor_8245B938(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825E8598(cBodyObject* pThis, unsigned nFlags) // retail 825E8598
{
    pThis->m_pVTable = (void*)g_vtbl_820DACBC;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825E8B90(cBodyObject* pThis, unsigned nFlags) // retail 825E8B90
{
    pThis->m_pVTable = (void*)g_vtbl_820DAD34;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825E91A0(cBodyObject* pThis, unsigned nFlags) // retail 825E91A0
{
    pThis->m_pVTable = (void*)g_vtbl_820DAD88;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825EBA30(cBodyObject* pThis, unsigned nFlags) // retail 825EBA30
{
    pThis->m_pVTable = (void*)g_vtbl_820DAEB8;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825ED6D8(cBodyObject* pThis, unsigned nFlags) // retail 825ED6D8
{
    pThis->m_pVTable = (void*)g_vtbl_820DAF28;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825EDB28(cBodyObject* pThis, unsigned nFlags) // retail 825EDB28
{
    pThis->m_pVTable = (void*)g_vtbl_820DAF7C;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825EDF18(cBodyObject* pThis, unsigned nFlags) // retail 825EDF18
{
    pThis->m_pVTable = (void*)g_vtbl_820DAFAC;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825EE5E8(cBodyObject* pThis, unsigned nFlags) // retail 825EE5E8
{
    pThis->m_pVTable = (void*)g_vtbl_820DB024;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_825EFB48(cBodyObject* pThis, unsigned nFlags) // retail 825EFB48
{
    pThis->m_pVTable = (void*)g_vtbl_820DB07C;
    BodyDtor_825E97C0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82693DD0(cBodyObject* pThis, unsigned nFlags) // retail 82693DD0
{
    pThis->m_pVTable = (void*)g_vtbl_820E6040;
    BodyDtor_82697740(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82693E40(cBodyObject* pThis, unsigned nFlags) // retail 82693E40
{
    pThis->m_pVTable = (void*)g_vtbl_820E6068;
    BodyDtor_82695258(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82693F80(cBodyObject* pThis, unsigned nFlags) // retail 82693F80
{
    pThis->m_pVTable = (void*)g_vtbl_820E681C;
    BodyDtor_82695300(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_82693FF0(cBodyObject* pThis, unsigned nFlags) // retail 82693FF0
{
    pThis->m_pVTable = (void*)g_vtbl_820E68C0;
    BodyDtor_82695370(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cBodyObject* DeletingDtor_826943D8(cBodyObject* pThis, unsigned nFlags) // retail 826943D8
{
    pThis->m_pVTable = (void*)g_vtbl_820E7078;
    BodyDtor_826977E8(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
