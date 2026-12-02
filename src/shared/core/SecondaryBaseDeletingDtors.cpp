// Scalar deleting destructors of secondary bases at +0x7C (PROVISIONAL grouping and names). Each runs the base destructor
// body, resets the vptr, decrements the live-object counter at 82DE44A8 and frees the outer object (this - 0x7C) when
// bit 0 of the flags is set. FUNCTIONAL: retail keeps the null test of the adjusted pointer, ours folds it (108 vs 116 bytes). Returns the outer object. Destructor bodies and vtables keep their retail addresses.
#include "fundamental/Memory.h"
struct cSubBase { void* m_pVTable; };
struct cOuterObject { char pad[0x7C]; cSubBase m_Sub; };
extern int g_nLiveObjects_82DE44A8; // retail 82DE44A8

extern void BaseDtor_82615F28(cSubBase* pSub); // retail 82615F28
extern void* const g_vtbl_FF84007C[]; // retail FF84007C
extern void BaseDtor_82612810(cSubBase* pSub); // retail 82612810
extern void* const g_vtbl_FFD80028[]; // retail FFD80028
extern void BaseDtor_8261B080(cSubBase* pSub); // retail 8261B080
extern void* const g_vtbl_FFF80008[]; // retail FFF80008
extern void BaseDtor_8261B1C0(cSubBase* pSub); // retail 8261B1C0
extern void* const g_vtbl_FFF80008[]; // retail FFF80008
extern void BaseDtor_826273B8(cSubBase* pSub); // retail 826273B8
extern void* const g_vtbl_FF680098[]; // retail FF680098
extern void BaseDtor_82627640(cSubBase* pSub); // retail 82627640
extern void* const g_vtbl_FF780088[]; // retail FF780088
extern void BaseDtor_82627BA0(cSubBase* pSub); // retail 82627BA0
extern void* const g_vtbl_FF5C00A4[]; // retail FF5C00A4
extern void BaseDtor_82679CA0(cSubBase* pSub); // retail 82679CA0
extern void* const g_vtbl_FF1400EC[]; // retail FF1400EC
extern void BaseDtor_8262E928(cSubBase* pSub); // retail 8262E928
extern void* const g_vtbl_FE800180[]; // retail FE800180
extern void BaseDtor_8262EF08(cSubBase* pSub); // retail 8262EF08
extern void* const g_vtbl_FF6C0094[]; // retail FF6C0094
extern void BaseDtor_82631790(cSubBase* pSub); // retail 82631790
extern void* const g_vtbl_FF3000D0[]; // retail FF3000D0
extern void BaseDtor_82631B80(cSubBase* pSub); // retail 82631B80
extern void* const g_vtbl_FF0C00F4[]; // retail FF0C00F4
extern void BaseDtor_82634148(cSubBase* pSub); // retail 82634148
extern void* const g_vtbl_FF3C00C4[]; // retail FF3C00C4
extern void BaseDtor_82634938(cSubBase* pSub); // retail 82634938
extern void* const g_vtbl_FFA00060[]; // retail FFA00060
extern void BaseDtor_826340F0(cSubBase* pSub); // retail 826340F0
extern void* const g_vtbl_FFE80018[]; // retail FFE80018
extern void BaseDtor_826355A0(cSubBase* pSub); // retail 826355A0
extern void* const g_vtbl_FFB80048[]; // retail FFB80048
extern void BaseDtor_82635970(cSubBase* pSub); // retail 82635970
extern void* const g_vtbl_FFB80048[]; // retail FFB80048
extern void BaseDtor_82638208(cSubBase* pSub); // retail 82638208
extern void* const g_vtbl_FF700090[]; // retail FF700090
extern void BaseDtor_8263D168(cSubBase* pSub); // retail 8263D168
extern void* const g_vtbl_FEC00140[]; // retail FEC00140
extern void BaseDtor_8263E8B0(cSubBase* pSub); // retail 8263E8B0
extern void* const g_vtbl_FF700090[]; // retail FF700090
extern void BaseDtor_826421D8(cSubBase* pSub); // retail 826421D8
extern void* const g_vtbl_FEF00110[]; // retail FEF00110
extern void BaseDtor_82643778(cSubBase* pSub); // retail 82643778
extern void* const g_vtbl_FEA80158[]; // retail FEA80158
extern void BaseDtor_82647880(cSubBase* pSub); // retail 82647880
extern void* const g_vtbl_FD1002F0[]; // retail FD1002F0
extern void BaseDtor_826483B8(cSubBase* pSub); // retail 826483B8
extern void* const g_vtbl_FFD4002C[]; // retail FFD4002C
extern void BaseDtor_82648D78(cSubBase* pSub); // retail 82648D78
extern void* const g_vtbl_FD5402AC[]; // retail FD5402AC
extern void BaseDtor_8264C4C8(cSubBase* pSub); // retail 8264C4C8
extern void* const g_vtbl_FCF4030C[]; // retail FCF4030C
extern void BaseDtor_8264D2A8(cSubBase* pSub); // retail 8264D2A8
extern void* const g_vtbl_FFC00040[]; // retail FFC00040
extern void BaseDtor_8264DD18(cSubBase* pSub); // retail 8264DD18
extern void* const g_vtbl_FE680198[]; // retail FE680198
extern void BaseDtor_82651C70(cSubBase* pSub); // retail 82651C70
extern void* const g_vtbl_FEC80138[]; // retail FEC80138
extern void BaseDtor_82652468(cSubBase* pSub); // retail 82652468
extern void* const g_vtbl_FF000100[]; // retail FF000100
extern void BaseDtor_82653E38(cSubBase* pSub); // retail 82653E38
extern void* const g_vtbl_FEE80118[]; // retail FEE80118
extern void BaseDtor_82654BE0(cSubBase* pSub); // retail 82654BE0
extern void* const g_vtbl_FFF00010[]; // retail FFF00010
extern void BaseDtor_82655538(cSubBase* pSub); // retail 82655538
extern void* const g_vtbl_FF7C0084[]; // retail FF7C0084
extern void BaseDtor_826559A8(cSubBase* pSub); // retail 826559A8
extern void* const g_vtbl_FFDC0024[]; // retail FFDC0024
extern void BaseDtor_82656368(cSubBase* pSub); // retail 82656368
extern void* const g_vtbl_FFAC0054[]; // retail FFAC0054
extern void BaseDtor_82656D58(cSubBase* pSub); // retail 82656D58
extern void* const g_vtbl_FED4012C[]; // retail FED4012C
extern void BaseDtor_82657220(cSubBase* pSub); // retail 82657220
extern void* const g_vtbl_FF3400CC[]; // retail FF3400CC
extern void BaseDtor_826585D8(cSubBase* pSub); // retail 826585D8
extern void* const g_vtbl_FED4012C[]; // retail FED4012C
extern void BaseDtor_82658B78(cSubBase* pSub); // retail 82658B78
extern void* const g_vtbl_FF1C00E4[]; // retail FF1C00E4
extern void BaseDtor_82659040(cSubBase* pSub); // retail 82659040
extern void* const g_vtbl_FF2800D8[]; // retail FF2800D8
extern void BaseDtor_82659E18(cSubBase* pSub); // retail 82659E18
extern void* const g_vtbl_FEEC0114[]; // retail FEEC0114
extern void BaseDtor_8265A480(cSubBase* pSub); // retail 8265A480
extern void* const g_vtbl_FF6000A0[]; // retail FF6000A0
extern void BaseDtor_8265B830(cSubBase* pSub); // retail 8265B830
extern void* const g_vtbl_FD3C02C4[]; // retail FD3C02C4
extern void BaseDtor_8265C948(cSubBase* pSub); // retail 8265C948
extern void* const g_vtbl_FF4800B8[]; // retail FF4800B8
extern void BaseDtor_8265E630(cSubBase* pSub); // retail 8265E630
extern void* const g_vtbl_FEEC0114[]; // retail FEEC0114
extern void BaseDtor_8265EF40(cSubBase* pSub); // retail 8265EF40
extern void* const g_vtbl_FE4401BC[]; // retail FE4401BC
extern void BaseDtor_8265FF68(cSubBase* pSub); // retail 8265FF68
extern void* const g_vtbl_FE5C01A4[]; // retail FE5C01A4
extern void BaseDtor_82661A00(cSubBase* pSub); // retail 82661A00
extern void* const g_vtbl_FEC80138[]; // retail FEC80138
extern void BaseDtor_82663360(cSubBase* pSub); // retail 82663360
extern void* const g_vtbl_FE3801C8[]; // retail FE3801C8
extern void BaseDtor_82664008(cSubBase* pSub); // retail 82664008
extern void* const g_vtbl_FF3400CC[]; // retail FF3400CC
extern void BaseDtor_82664CB0(cSubBase* pSub); // retail 82664CB0
extern void* const g_vtbl_FE1801E8[]; // retail FE1801E8
extern void BaseDtor_82666F88(cSubBase* pSub); // retail 82666F88
extern void* const g_vtbl_FFB80048[]; // retail FFB80048
extern void BaseDtor_82667400(cSubBase* pSub); // retail 82667400
extern void* const g_vtbl_FF680098[]; // retail FF680098
extern void BaseDtor_826685C0(cSubBase* pSub); // retail 826685C0
extern void* const g_vtbl_FF2000E0[]; // retail FF2000E0
extern void BaseDtor_82668F88(cSubBase* pSub); // retail 82668F88
extern void* const g_vtbl_FF5000B0[]; // retail FF5000B0
extern void BaseDtor_8266AB80(cSubBase* pSub); // retail 8266AB80
extern void* const g_vtbl_FF4400BC[]; // retail FF4400BC
extern void BaseDtor_8266BFD8(cSubBase* pSub); // retail 8266BFD8
extern void* const g_vtbl_FF2400DC[]; // retail FF2400DC
extern void BaseDtor_82670248(cSubBase* pSub); // retail 82670248
extern void* const g_vtbl_FDE4021C[]; // retail FDE4021C
extern void BaseDtor_82671890(cSubBase* pSub); // retail 82671890
extern void* const g_vtbl_FEFC0104[]; // retail FEFC0104
extern void BaseDtor_82672210(cSubBase* pSub); // retail 82672210
extern void* const g_vtbl_FF4000C0[]; // retail FF4000C0
extern void BaseDtor_82672BF8(cSubBase* pSub); // retail 82672BF8
extern void* const g_vtbl_FF6C0094[]; // retail FF6C0094
extern void BaseDtor_82673C08(cSubBase* pSub); // retail 82673C08
extern void* const g_vtbl_FF64009C[]; // retail FF64009C
extern void BaseDtor_82674948(cSubBase* pSub); // retail 82674948
extern void* const g_vtbl_FED4012C[]; // retail FED4012C
extern void BaseDtor_82675520(cSubBase* pSub); // retail 82675520
extern void* const g_vtbl_FEC80138[]; // retail FEC80138
extern void BaseDtor_82676348(cSubBase* pSub); // retail 82676348
extern void* const g_vtbl_FF64009C[]; // retail FF64009C
extern void BaseDtor_82676818(cSubBase* pSub); // retail 82676818
extern void* const g_vtbl_FF64009C[]; // retail FF64009C
extern void BaseDtor_82677E18(cSubBase* pSub); // retail 82677E18
extern void* const g_vtbl_FE9C0164[]; // retail FE9C0164
extern void BaseDtor_82679170(cSubBase* pSub); // retail 82679170
extern void* const g_vtbl_FF2800D8[]; // retail FF2800D8
extern void BaseDtor_82679528(cSubBase* pSub); // retail 82679528
extern void* const g_vtbl_FF0400FC[]; // retail FF0400FC
extern void BaseDtor_8267A280(cSubBase* pSub); // retail 8267A280
extern void* const g_vtbl_FF2800D8[]; // retail FF2800D8
extern void BaseDtor_8267A4E0(cSubBase* pSub); // retail 8267A4E0
extern void* const g_vtbl_FF1800E8[]; // retail FF1800E8
extern void BaseDtor_8267A7D0(cSubBase* pSub); // retail 8267A7D0
extern void* const g_vtbl_FF5800A8[]; // retail FF5800A8
static __forceinline cOuterObject* Dtor_8260F830(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82615F28(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF84007C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8260F830(cSubBase* pSub, unsigned nFlags) // retail 8260F830
{
    return Dtor_8260F830((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82612798(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82612810(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFD80028;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82612798(cSubBase* pSub, unsigned nFlags) // retail 82612798
{
    return Dtor_82612798((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8261B008(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8261B080(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFF80008;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8261B008(cSubBase* pSub, unsigned nFlags) // retail 8261B008
{
    return Dtor_8261B008((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8261B148(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8261B1C0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFF80008;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8261B148(cSubBase* pSub, unsigned nFlags) // retail 8261B148
{
    return Dtor_8261B148((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82627340(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826273B8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF680098;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82627340(cSubBase* pSub, unsigned nFlags) // retail 82627340
{
    return Dtor_82627340((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826274B0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82627640(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF780088;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826274B0(cSubBase* pSub, unsigned nFlags) // retail 826274B0
{
    return Dtor_826274B0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82627B28(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82627BA0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF5C00A4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82627B28(cSubBase* pSub, unsigned nFlags) // retail 82627B28
{
    return Dtor_82627B28((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8262A278(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82679CA0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF1400EC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8262A278(cSubBase* pSub, unsigned nFlags) // retail 8262A278
{
    return Dtor_8262A278((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8262E8B0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8262E928(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE800180;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8262E8B0(cSubBase* pSub, unsigned nFlags) // retail 8262E8B0
{
    return Dtor_8262E8B0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8262EE90(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8262EF08(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF6C0094;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8262EE90(cSubBase* pSub, unsigned nFlags) // retail 8262EE90
{
    return Dtor_8262EE90((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82631458(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82631790(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF3000D0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82631458(cSubBase* pSub, unsigned nFlags) // retail 82631458
{
    return Dtor_82631458((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82631B08(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82631B80(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF0C00F4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82631B08(cSubBase* pSub, unsigned nFlags) // retail 82631B08
{
    return Dtor_82631B08((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82634078(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82634148(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF3C00C4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82634078(cSubBase* pSub, unsigned nFlags) // retail 82634078
{
    return Dtor_82634078((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826348C0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82634938(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFA00060;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826348C0(cSubBase* pSub, unsigned nFlags) // retail 826348C0
{
    return Dtor_826348C0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82635310(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826340F0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFE80018;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82635310(cSubBase* pSub, unsigned nFlags) // retail 82635310
{
    return Dtor_82635310((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82635528(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826355A0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFB80048;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82635528(cSubBase* pSub, unsigned nFlags) // retail 82635528
{
    return Dtor_82635528((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826358F8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82635970(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFB80048;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826358F8(cSubBase* pSub, unsigned nFlags) // retail 826358F8
{
    return Dtor_826358F8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82638190(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82638208(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF700090;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82638190(cSubBase* pSub, unsigned nFlags) // retail 82638190
{
    return Dtor_82638190((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8263CE10(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8263D168(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEC00140;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8263CE10(cSubBase* pSub, unsigned nFlags) // retail 8263CE10
{
    return Dtor_8263CE10((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8263E838(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8263E8B0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF700090;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8263E838(cSubBase* pSub, unsigned nFlags) // retail 8263E838
{
    return Dtor_8263E838((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82642020(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826421D8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEF00110;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82642020(cSubBase* pSub, unsigned nFlags) // retail 82642020
{
    return Dtor_82642020((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82643700(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82643778(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEA80158;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82643700(cSubBase* pSub, unsigned nFlags) // retail 82643700
{
    return Dtor_82643700((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82646BE8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82647880(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FD1002F0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82646BE8(cSubBase* pSub, unsigned nFlags) // retail 82646BE8
{
    return Dtor_82646BE8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82647FB8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826483B8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFD4002C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82647FB8(cSubBase* pSub, unsigned nFlags) // retail 82647FB8
{
    return Dtor_82647FB8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82648810(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82648D78(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FD5402AC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82648810(cSubBase* pSub, unsigned nFlags) // retail 82648810
{
    return Dtor_82648810((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8264AA90(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8264C4C8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FCF4030C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8264AA90(cSubBase* pSub, unsigned nFlags) // retail 8264AA90
{
    return Dtor_8264AA90((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8264CB90(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8264D2A8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFC00040;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8264CB90(cSubBase* pSub, unsigned nFlags) // retail 8264CB90
{
    return Dtor_8264CB90((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8264DCA0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8264DD18(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE680198;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8264DCA0(cSubBase* pSub, unsigned nFlags) // retail 8264DCA0
{
    return Dtor_8264DCA0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82651B88(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82651C70(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEC80138;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82651B88(cSubBase* pSub, unsigned nFlags) // retail 82651B88
{
    return Dtor_82651B88((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826523F0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82652468(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF000100;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826523F0(cSubBase* pSub, unsigned nFlags) // retail 826523F0
{
    return Dtor_826523F0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82653DC0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82653E38(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEE80118;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82653DC0(cSubBase* pSub, unsigned nFlags) // retail 82653DC0
{
    return Dtor_82653DC0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82654B68(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82654BE0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFF00010;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82654B68(cSubBase* pSub, unsigned nFlags) // retail 82654B68
{
    return Dtor_82654B68((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826554C0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82655538(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF7C0084;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826554C0(cSubBase* pSub, unsigned nFlags) // retail 826554C0
{
    return Dtor_826554C0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82655930(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826559A8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFDC0024;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82655930(cSubBase* pSub, unsigned nFlags) // retail 82655930
{
    return Dtor_82655930((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826562F0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82656368(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFAC0054;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826562F0(cSubBase* pSub, unsigned nFlags) // retail 826562F0
{
    return Dtor_826562F0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82656CE0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82656D58(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FED4012C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82656CE0(cSubBase* pSub, unsigned nFlags) // retail 82656CE0
{
    return Dtor_82656CE0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826571A8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82657220(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF3400CC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826571A8(cSubBase* pSub, unsigned nFlags) // retail 826571A8
{
    return Dtor_826571A8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82658560(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826585D8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FED4012C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82658560(cSubBase* pSub, unsigned nFlags) // retail 82658560
{
    return Dtor_82658560((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82658B00(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82658B78(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF1C00E4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82658B00(cSubBase* pSub, unsigned nFlags) // retail 82658B00
{
    return Dtor_82658B00((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82658FC8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82659040(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF2800D8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82658FC8(cSubBase* pSub, unsigned nFlags) // retail 82658FC8
{
    return Dtor_82658FC8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82659DA0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82659E18(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEEC0114;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82659DA0(cSubBase* pSub, unsigned nFlags) // retail 82659DA0
{
    return Dtor_82659DA0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265A408(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265A480(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF6000A0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265A408(cSubBase* pSub, unsigned nFlags) // retail 8265A408
{
    return Dtor_8265A408((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265AFF0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265B830(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FD3C02C4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265AFF0(cSubBase* pSub, unsigned nFlags) // retail 8265AFF0
{
    return Dtor_8265AFF0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265C8D0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265C948(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF4800B8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265C8D0(cSubBase* pSub, unsigned nFlags) // retail 8265C8D0
{
    return Dtor_8265C8D0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265E5B8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265E630(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEEC0114;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265E5B8(cSubBase* pSub, unsigned nFlags) // retail 8265E5B8
{
    return Dtor_8265E5B8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265EEC8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265EF40(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE4401BC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265EEC8(cSubBase* pSub, unsigned nFlags) // retail 8265EEC8
{
    return Dtor_8265EEC8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8265FEF0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8265FF68(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE5C01A4;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8265FEF0(cSubBase* pSub, unsigned nFlags) // retail 8265FEF0
{
    return Dtor_8265FEF0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82661988(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82661A00(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEC80138;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82661988(cSubBase* pSub, unsigned nFlags) // retail 82661988
{
    return Dtor_82661988((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826632E8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82663360(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE3801C8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826632E8(cSubBase* pSub, unsigned nFlags) // retail 826632E8
{
    return Dtor_826632E8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82663ED0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82664008(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF3400CC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82663ED0(cSubBase* pSub, unsigned nFlags) // retail 82663ED0
{
    return Dtor_82663ED0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82664C38(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82664CB0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE1801E8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82664C38(cSubBase* pSub, unsigned nFlags) // retail 82664C38
{
    return Dtor_82664C38((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82666F10(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82666F88(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FFB80048;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82666F10(cSubBase* pSub, unsigned nFlags) // retail 82666F10
{
    return Dtor_82666F10((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82667388(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82667400(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF680098;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82667388(cSubBase* pSub, unsigned nFlags) // retail 82667388
{
    return Dtor_82667388((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82668548(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_826685C0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF2000E0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82668548(cSubBase* pSub, unsigned nFlags) // retail 82668548
{
    return Dtor_82668548((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82668F10(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82668F88(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF5000B0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82668F10(cSubBase* pSub, unsigned nFlags) // retail 82668F10
{
    return Dtor_82668F10((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8266AB08(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8266AB80(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF4400BC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8266AB08(cSubBase* pSub, unsigned nFlags) // retail 8266AB08
{
    return Dtor_8266AB08((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8266BE78(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8266BFD8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF2400DC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8266BE78(cSubBase* pSub, unsigned nFlags) // retail 8266BE78
{
    return Dtor_8266BE78((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826701D0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82670248(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FDE4021C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826701D0(cSubBase* pSub, unsigned nFlags) // retail 826701D0
{
    return Dtor_826701D0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82671800(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82671890(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEFC0104;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82671800(cSubBase* pSub, unsigned nFlags) // retail 82671800
{
    return Dtor_82671800((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82672198(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82672210(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF4000C0;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82672198(cSubBase* pSub, unsigned nFlags) // retail 82672198
{
    return Dtor_82672198((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826728B0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82672BF8(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF6C0094;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826728B0(cSubBase* pSub, unsigned nFlags) // retail 826728B0
{
    return Dtor_826728B0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826738C0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82673C08(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF64009C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826738C0(cSubBase* pSub, unsigned nFlags) // retail 826738C0
{
    return Dtor_826738C0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826747C0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82674948(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FED4012C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826747C0(cSubBase* pSub, unsigned nFlags) // retail 826747C0
{
    return Dtor_826747C0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826753C8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82675520(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FEC80138;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826753C8(cSubBase* pSub, unsigned nFlags) // retail 826753C8
{
    return Dtor_826753C8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826762D0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82676348(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF64009C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826762D0(cSubBase* pSub, unsigned nFlags) // retail 826762D0
{
    return Dtor_826762D0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826767A0(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82676818(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF64009C;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826767A0(cSubBase* pSub, unsigned nFlags) // retail 826767A0
{
    return Dtor_826767A0((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82677CB8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82677E18(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FE9C0164;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82677CB8(cSubBase* pSub, unsigned nFlags) // retail 82677CB8
{
    return Dtor_82677CB8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_826790F8(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82679170(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF2800D8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_826790F8(cSubBase* pSub, unsigned nFlags) // retail 826790F8
{
    return Dtor_826790F8((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_82679958(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_82679528(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF0400FC;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_82679958(cSubBase* pSub, unsigned nFlags) // retail 82679958
{
    return Dtor_82679958((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8267A208(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8267A280(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF2800D8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8267A208(cSubBase* pSub, unsigned nFlags) // retail 8267A208
{
    return Dtor_8267A208((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8267A468(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8267A4E0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF1800E8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8267A468(cSubBase* pSub, unsigned nFlags) // retail 8267A468
{
    return Dtor_8267A468((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}

static __forceinline cOuterObject* Dtor_8267A758(cOuterObject* pThis, unsigned nFlags)
{
    BaseDtor_8267A7D0(&pThis->m_Sub);
    pThis->m_Sub.m_pVTable = (void*)g_vtbl_FF5800A8;
    g_nLiveObjects_82DE44A8--;
    if ((nFlags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

void* DeletingDtor_8267A758(cSubBase* pSub, unsigned nFlags) // retail 8267A758
{
    return Dtor_8267A758((cOuterObject*)((char*)pSub - 0x7C), nFlags);
}
