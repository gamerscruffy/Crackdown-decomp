// Scalar deleting destructors of one singleton class (PROVISIONAL name cSingletonObject, vtable 820D845C). Each derived
// destructor resets the vptr, clears its own static instance pointer, runs StaticCall_8293F830 on the member at +0x2C and
// frees the object when bit 0 of the flags is set (cMemoryBlock + Deallocate inlined). Instance pointers keep retail addresses.
#include "fundamental/Memory.h"
class cSingletonObject { public: virtual void* vf0(unsigned nFlags); char pad[0x28]; void* m_pMember; };
extern void* const g_vtbl_cSingletonObject[]; // retail 820D845C
extern void StaticCall_8293F830(void*); // retail 8293F830

extern void* g_pSingleton_82DE2808; // retail 82DE2808
extern void* g_pSingleton_82DE280C; // retail 82DE280C
extern void* g_pSingleton_82DE2810; // retail 82DE2810
extern void* g_pSingleton_82DE2814; // retail 82DE2814
extern void* g_pSingleton_82DE2818; // retail 82DE2818
extern void* g_pSingleton_82DE40CC; // retail 82DE40CC
extern void* g_pSingleton_82DE40D0; // retail 82DE40D0
extern void* g_pSingleton_82DE40D4; // retail 82DE40D4
extern void* g_pSingleton_82DE40D8; // retail 82DE40D8
extern void* g_pSingleton_82DE40DC; // retail 82DE40DC
extern void* g_pSingleton_82DE418C; // retail 82DE418C
extern void* g_pSingleton_82DE4194; // retail 82DE4194
extern void* g_pSingleton_82DE4204; // retail 82DE4204
extern void* g_pSingleton_82DE422C; // retail 82DE422C
extern void* g_pSingleton_82DE4230; // retail 82DE4230
extern void* g_pSingleton_82DE4234; // retail 82DE4234
extern void* g_pSingleton_82DE4238; // retail 82DE4238
extern void* g_pSingleton_82DE423C; // retail 82DE423C
extern void* g_pSingleton_82DE4240; // retail 82DE4240
extern void* g_pSingleton_82DE4244; // retail 82DE4244
extern void* g_pSingleton_82DE4248; // retail 82DE4248
extern void* g_pSingleton_82DE424C; // retail 82DE424C
extern void* g_pSingleton_82DE4250; // retail 82DE4250
extern void* g_pSingleton_82DE4254; // retail 82DE4254
extern void* g_pSingleton_82DE4258; // retail 82DE4258
extern void* g_pSingleton_82DE4288; // retail 82DE4288
extern void* g_pSingleton_82DE4290; // retail 82DE4290
extern void* g_pSingleton_82DE4294; // retail 82DE4294
extern void* g_pSingleton_82DE42A4; // retail 82DE42A4
extern void* g_pSingleton_82DE42B0; // retail 82DE42B0
extern void* g_pSingleton_82DE42B4; // retail 82DE42B4
extern void* g_pSingleton_82DE42B8; // retail 82DE42B8
extern void* g_pSingleton_82DE42BC; // retail 82DE42BC
extern void* g_pSingleton_82DE42C0; // retail 82DE42C0
extern void* g_pSingleton_82DE42C4; // retail 82DE42C4
extern void* g_pSingleton_82DE42C8; // retail 82DE42C8
extern void* g_pSingleton_82DE42CC; // retail 82DE42CC
extern void* g_pSingleton_82DE42D0; // retail 82DE42D0
extern void* g_pSingleton_82DE42D4; // retail 82DE42D4
extern void* g_pSingleton_82DE42D8; // retail 82DE42D8
extern void* g_pSingleton_82DE42DC; // retail 82DE42DC
extern void* g_pSingleton_82DE42E0; // retail 82DE42E0
extern void* g_pSingleton_82DE42E4; // retail 82DE42E4
extern void* g_pSingleton_82DE42E8; // retail 82DE42E8
extern void* g_pSingleton_82DE42FC; // retail 82DE42FC
extern void* g_pSingleton_82DE4310; // retail 82DE4310
extern void* g_pSingleton_82DE4314; // retail 82DE4314
extern void* g_pSingleton_82DE4320; // retail 82DE4320
extern void* g_pSingleton_82DE4324; // retail 82DE4324
extern void* g_pSingleton_82DE4328; // retail 82DE4328
extern void* g_pSingleton_82DE432C; // retail 82DE432C
extern void* g_pSingleton_82DE4330; // retail 82DE4330
extern void* g_pSingleton_82DE4334; // retail 82DE4334
extern void* g_pSingleton_82DE4348; // retail 82DE4348
extern void* g_pSingleton_82DE434C; // retail 82DE434C
extern void* g_pSingleton_82DE4350; // retail 82DE4350
extern void* g_pSingleton_82DE4354; // retail 82DE4354
extern void* g_pSingleton_82DE4358; // retail 82DE4358
extern void* g_pSingleton_82DE435C; // retail 82DE435C
extern void* g_pSingleton_82DE4360; // retail 82DE4360
extern void* g_pSingleton_82DE4364; // retail 82DE4364
extern void* g_pSingleton_82DE4368; // retail 82DE4368
extern void* g_pSingleton_82DE439C; // retail 82DE439C
extern void* g_pSingleton_82DE43A0; // retail 82DE43A0
extern void* g_pSingleton_82DE43A4; // retail 82DE43A4
extern void* g_pSingleton_82DE43A8; // retail 82DE43A8
extern void* g_pSingleton_82DE43AC; // retail 82DE43AC
extern void* g_pSingleton_82DE43B0; // retail 82DE43B0
extern void* g_pSingleton_82DE43B4; // retail 82DE43B4
extern void* g_pSingleton_82DE43B8; // retail 82DE43B8
extern void* g_pSingleton_82DE43BC; // retail 82DE43BC
extern void* g_pSingleton_82DE43C0; // retail 82DE43C0
extern void* g_pSingleton_82DE43C4; // retail 82DE43C4
extern void* g_pSingleton_82DE43C8; // retail 82DE43C8
extern void* g_pSingleton_82DE43CC; // retail 82DE43CC
extern void* g_pSingleton_82DE43D0; // retail 82DE43D0
extern void* g_pSingleton_82DE43D4; // retail 82DE43D4
extern void* g_pSingleton_82DE43D8; // retail 82DE43D8
extern void* g_pSingleton_82DE43DC; // retail 82DE43DC
extern void* g_pSingleton_82DE43E0; // retail 82DE43E0
extern void* g_pSingleton_82DE43E4; // retail 82DE43E4
extern void* g_pSingleton_82DE43E8; // retail 82DE43E8
extern void* g_pSingleton_82DE43EC; // retail 82DE43EC
extern void* g_pSingleton_82DE43F0; // retail 82DE43F0
extern void* g_pSingleton_82DE43F4; // retail 82DE43F4
extern void* g_pSingleton_82DE43F8; // retail 82DE43F8
extern void* g_pSingleton_82DE43FC; // retail 82DE43FC
extern void* g_pSingleton_82DE4400; // retail 82DE4400
extern void* g_pSingleton_82DE4404; // retail 82DE4404
extern void* g_pSingleton_82DE4408; // retail 82DE4408
extern void* g_pSingleton_82DE440C; // retail 82DE440C
extern void* g_pSingleton_82DE4410; // retail 82DE4410
extern void* g_pSingleton_82DE4414; // retail 82DE4414
extern void* g_pSingleton_82DE4418; // retail 82DE4418
extern void* g_pSingleton_82DE441C; // retail 82DE441C
extern void* g_pSingleton_82DE4420; // retail 82DE4420
extern void* g_pSingleton_82DE4424; // retail 82DE4424
extern void* g_pSingleton_82DE4428; // retail 82DE4428
extern void* g_pSingleton_82DE442C; // retail 82DE442C
extern void* g_pSingleton_82DE4430; // retail 82DE4430
extern void* g_pSingleton_82DE4434; // retail 82DE4434
extern void* g_pSingleton_82DE4438; // retail 82DE4438
extern void* g_pSingleton_82DE443C; // retail 82DE443C
extern void* g_pSingleton_82DE4440; // retail 82DE4440
extern void* g_pSingleton_82DE4444; // retail 82DE4444
extern void* g_pSingleton_82DE4488; // retail 82DE4488

cSingletonObject* DeletingDtor_823D1558(cSingletonObject* pThis, unsigned nFlags) // retail 823D1558
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE2808 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_823D19F0(cSingletonObject* pThis, unsigned nFlags) // retail 823D19F0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE280C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_823D26A8(cSingletonObject* pThis, unsigned nFlags) // retail 823D26A8
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE2810 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_823D3550(cSingletonObject* pThis, unsigned nFlags) // retail 823D3550
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE2814 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_823D35D0(cSingletonObject* pThis, unsigned nFlags) // retail 823D35D0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE2818 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_8259F780(cSingletonObject* pThis, unsigned nFlags) // retail 8259F780
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE40CC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_8259F880(cSingletonObject* pThis, unsigned nFlags) // retail 8259F880
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE40D0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_8259F980(cSingletonObject* pThis, unsigned nFlags) // retail 8259F980
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE40D4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_8259FA80(cSingletonObject* pThis, unsigned nFlags) // retail 8259FA80
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE40D8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_8259FB80(cSingletonObject* pThis, unsigned nFlags) // retail 8259FB80
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE40DC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825AC110(cSingletonObject* pThis, unsigned nFlags) // retail 825AC110
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE418C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825AC210(cSingletonObject* pThis, unsigned nFlags) // retail 825AC210
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4194 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825AE278(cSingletonObject* pThis, unsigned nFlags) // retail 825AE278
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4204 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0418(cSingletonObject* pThis, unsigned nFlags) // retail 825B0418
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE422C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0498(cSingletonObject* pThis, unsigned nFlags) // retail 825B0498
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4230 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0518(cSingletonObject* pThis, unsigned nFlags) // retail 825B0518
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4234 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0598(cSingletonObject* pThis, unsigned nFlags) // retail 825B0598
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4238 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0618(cSingletonObject* pThis, unsigned nFlags) // retail 825B0618
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE423C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0698(cSingletonObject* pThis, unsigned nFlags) // retail 825B0698
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4240 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0718(cSingletonObject* pThis, unsigned nFlags) // retail 825B0718
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4244 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0798(cSingletonObject* pThis, unsigned nFlags) // retail 825B0798
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4248 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0818(cSingletonObject* pThis, unsigned nFlags) // retail 825B0818
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE424C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0898(cSingletonObject* pThis, unsigned nFlags) // retail 825B0898
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4250 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0998(cSingletonObject* pThis, unsigned nFlags) // retail 825B0998
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4254 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B0C40(cSingletonObject* pThis, unsigned nFlags) // retail 825B0C40
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4258 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B2618(cSingletonObject* pThis, unsigned nFlags) // retail 825B2618
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4288 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B4C30(cSingletonObject* pThis, unsigned nFlags) // retail 825B4C30
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4290 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B4D30(cSingletonObject* pThis, unsigned nFlags) // retail 825B4D30
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4294 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825B88B0(cSingletonObject* pThis, unsigned nFlags) // retail 825B88B0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42A4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BD8F0(cSingletonObject* pThis, unsigned nFlags) // retail 825BD8F0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42B0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BDA88(cSingletonObject* pThis, unsigned nFlags) // retail 825BDA88
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42B4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BDF30(cSingletonObject* pThis, unsigned nFlags) // retail 825BDF30
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42B8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BE1E0(cSingletonObject* pThis, unsigned nFlags) // retail 825BE1E0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42BC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BE8E0(cSingletonObject* pThis, unsigned nFlags) // retail 825BE8E0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42C0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BE960(cSingletonObject* pThis, unsigned nFlags) // retail 825BE960
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42C4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BE9E0(cSingletonObject* pThis, unsigned nFlags) // retail 825BE9E0
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42C8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BEA60(cSingletonObject* pThis, unsigned nFlags) // retail 825BEA60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42CC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BEB60(cSingletonObject* pThis, unsigned nFlags) // retail 825BEB60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42D0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BEC60(cSingletonObject* pThis, unsigned nFlags) // retail 825BEC60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42D4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BED60(cSingletonObject* pThis, unsigned nFlags) // retail 825BED60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42D8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BEE60(cSingletonObject* pThis, unsigned nFlags) // retail 825BEE60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42DC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BEF60(cSingletonObject* pThis, unsigned nFlags) // retail 825BEF60
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42E0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BF060(cSingletonObject* pThis, unsigned nFlags) // retail 825BF060
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42E4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825BF160(cSingletonObject* pThis, unsigned nFlags) // retail 825BF160
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42E8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC440(cSingletonObject* pThis, unsigned nFlags) // retail 825CC440
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE42FC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC540(cSingletonObject* pThis, unsigned nFlags) // retail 825CC540
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4310 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC640(cSingletonObject* pThis, unsigned nFlags) // retail 825CC640
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4314 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC740(cSingletonObject* pThis, unsigned nFlags) // retail 825CC740
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4320 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC840(cSingletonObject* pThis, unsigned nFlags) // retail 825CC840
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4324 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CC940(cSingletonObject* pThis, unsigned nFlags) // retail 825CC940
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4328 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CCA40(cSingletonObject* pThis, unsigned nFlags) // retail 825CCA40
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE432C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CCB40(cSingletonObject* pThis, unsigned nFlags) // retail 825CCB40
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4330 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825CCC40(cSingletonObject* pThis, unsigned nFlags) // retail 825CCC40
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4334 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D6F28(cSingletonObject* pThis, unsigned nFlags) // retail 825D6F28
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4348 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D7028(cSingletonObject* pThis, unsigned nFlags) // retail 825D7028
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE434C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D7128(cSingletonObject* pThis, unsigned nFlags) // retail 825D7128
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4350 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D7228(cSingletonObject* pThis, unsigned nFlags) // retail 825D7228
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4354 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D7328(cSingletonObject* pThis, unsigned nFlags) // retail 825D7328
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4358 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825D7428(cSingletonObject* pThis, unsigned nFlags) // retail 825D7428
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE435C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DB160(cSingletonObject* pThis, unsigned nFlags) // retail 825DB160
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4360 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DB260(cSingletonObject* pThis, unsigned nFlags) // retail 825DB260
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4364 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DB360(cSingletonObject* pThis, unsigned nFlags) // retail 825DB360
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4368 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DD750(cSingletonObject* pThis, unsigned nFlags) // retail 825DD750
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE439C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DD850(cSingletonObject* pThis, unsigned nFlags) // retail 825DD850
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43A0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DD950(cSingletonObject* pThis, unsigned nFlags) // retail 825DD950
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43A4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDA50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDA50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43A8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDB50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDB50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43AC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDC50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDC50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43B0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDD50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDD50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43B4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDE50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDE50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43B8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DDF50(cSingletonObject* pThis, unsigned nFlags) // retail 825DDF50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43BC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE050(cSingletonObject* pThis, unsigned nFlags) // retail 825DE050
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43C0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE150(cSingletonObject* pThis, unsigned nFlags) // retail 825DE150
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43C4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE250(cSingletonObject* pThis, unsigned nFlags) // retail 825DE250
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43C8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE350(cSingletonObject* pThis, unsigned nFlags) // retail 825DE350
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43CC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE450(cSingletonObject* pThis, unsigned nFlags) // retail 825DE450
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43D0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE550(cSingletonObject* pThis, unsigned nFlags) // retail 825DE550
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43D4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE650(cSingletonObject* pThis, unsigned nFlags) // retail 825DE650
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43D8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE750(cSingletonObject* pThis, unsigned nFlags) // retail 825DE750
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43DC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE850(cSingletonObject* pThis, unsigned nFlags) // retail 825DE850
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43E0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DE950(cSingletonObject* pThis, unsigned nFlags) // retail 825DE950
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43E4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DEA50(cSingletonObject* pThis, unsigned nFlags) // retail 825DEA50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43E8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DEB50(cSingletonObject* pThis, unsigned nFlags) // retail 825DEB50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43EC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DEC50(cSingletonObject* pThis, unsigned nFlags) // retail 825DEC50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43F0 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DED50(cSingletonObject* pThis, unsigned nFlags) // retail 825DED50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43F4 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DEE50(cSingletonObject* pThis, unsigned nFlags) // retail 825DEE50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43F8 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DEF50(cSingletonObject* pThis, unsigned nFlags) // retail 825DEF50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE43FC = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF050(cSingletonObject* pThis, unsigned nFlags) // retail 825DF050
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4400 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF150(cSingletonObject* pThis, unsigned nFlags) // retail 825DF150
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4404 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF250(cSingletonObject* pThis, unsigned nFlags) // retail 825DF250
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4408 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF350(cSingletonObject* pThis, unsigned nFlags) // retail 825DF350
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE440C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF450(cSingletonObject* pThis, unsigned nFlags) // retail 825DF450
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4410 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF550(cSingletonObject* pThis, unsigned nFlags) // retail 825DF550
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4414 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF650(cSingletonObject* pThis, unsigned nFlags) // retail 825DF650
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4418 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF750(cSingletonObject* pThis, unsigned nFlags) // retail 825DF750
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE441C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF850(cSingletonObject* pThis, unsigned nFlags) // retail 825DF850
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4420 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DF950(cSingletonObject* pThis, unsigned nFlags) // retail 825DF950
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4424 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFA50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFA50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4428 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFB50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFB50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE442C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFC50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFC50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4430 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFD50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFD50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4434 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFE50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFE50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4438 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825DFF50(cSingletonObject* pThis, unsigned nFlags) // retail 825DFF50
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE443C = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825E0050(cSingletonObject* pThis, unsigned nFlags) // retail 825E0050
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4440 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825E0150(cSingletonObject* pThis, unsigned nFlags) // retail 825E0150
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4444 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

cSingletonObject* DeletingDtor_825F2C80(cSingletonObject* pThis, unsigned nFlags) // retail 825F2C80
{
    *(void* const**)pThis = g_vtbl_cSingletonObject;
    g_pSingleton_82DE4488 = 0;
    StaticCall_8293F830(pThis->m_pMember);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
