// Deleting destructors of counted objects: run the base destructor, reset the vtable at a fixed offset,
// decrement the shared instance counter and free on flag (PROVISIONAL names; owners unidentified).
#include "fundamental/Memory.h"

extern char Vtbl_820E61E8[];
extern char Vtbl_820E5958[];
extern int g_InstanceCount_82DE44A8;
extern void sub_8261B1C0(char* pThis);
extern void sub_8261B080(char* pThis);
extern void sub_826191E0(char* pThis);
extern void sub_82623970(char* pThis);
extern void sub_826505D0(char* pThis);
extern void sub_82651348(char* pThis);
extern void sub_82652A60(char* pThis);
extern void sub_826603C0(char* pThis);
extern void sub_82660AE8(char* pThis);
extern void sub_8266DBE8(char* pThis);
extern void sub_8266EC78(char* pThis);
extern void sub_82673CA8(char* pThis);
extern void sub_82673FB0(char* pThis);
extern void sub_826770E0(char* pThis);
extern void sub_8269C5B0(char* pThis);

// retail 82619160
char* CountedObjectDeletingDtor_82619160(char* pThis, unsigned flags)
{
    sub_826191E0(pThis);
    *(char**)(pThis + 0x20) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 826238F0
char* CountedObjectDeletingDtor_826238F0(char* pThis, unsigned flags)
{
    sub_82623970(pThis);
    *(char**)(pThis + 0xe4) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82650550
char* CountedObjectDeletingDtor_82650550(char* pThis, unsigned flags)
{
    sub_826505D0(pThis);
    *(char**)(pThis + 0x4c) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 826512C8
char* CountedObjectDeletingDtor_826512C8(char* pThis, unsigned flags)
{
    sub_82651348(pThis);
    *(char**)(pThis + 0x74) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 826529E0
char* CountedObjectDeletingDtor_826529E0(char* pThis, unsigned flags)
{
    sub_82652A60(pThis);
    *(char**)(pThis + 0x78) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82660340
char* CountedObjectDeletingDtor_82660340(char* pThis, unsigned flags)
{
    sub_826603C0(pThis);
    *(char**)(pThis + 0x9c) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82660A68
char* CountedObjectDeletingDtor_82660A68(char* pThis, unsigned flags)
{
    sub_82660AE8(pThis);
    *(char**)(pThis + 0x54) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8266DB68
char* CountedObjectDeletingDtor_8266DB68(char* pThis, unsigned flags)
{
    sub_8266DBE8(pThis);
    *(char**)(pThis + 0xf0) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8266EBF8
char* CountedObjectDeletingDtor_8266EBF8(char* pThis, unsigned flags)
{
    sub_8266EC78(pThis);
    *(char**)(pThis + 0x68) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82673938
char* CountedObjectDeletingDtor_82673938(char* pThis, unsigned flags)
{
    sub_82673CA8(pThis);
    *(char**)(pThis + 0x20) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82673F30
char* CountedObjectDeletingDtor_82673F30(char* pThis, unsigned flags)
{
    sub_82673FB0(pThis);
    *(char**)(pThis + 0xa0) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82677060
char* CountedObjectDeletingDtor_82677060(char* pThis, unsigned flags)
{
    sub_826770E0(pThis);
    *(char**)(pThis + 0x50) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8269C500
char* CountedObjectDeletingDtor_8269C500(char* pThis, unsigned flags)
{
    sub_8269C5B0(pThis);
    *(char**)(pThis + 0x18c) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8263E230
char* CountedObjectDeletingDtor_8263E230(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B1C0(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0x18) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 826580E8
char* CountedObjectDeletingDtor_826580E8(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B080(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0x14) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8266C5B8
char* CountedObjectDeletingDtor_8266C5B8(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B080(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0x10) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8266EF60
char* CountedObjectDeletingDtor_8266EF60(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B1C0(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0x10) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82694610
char* CountedObjectDeletingDtor_82694610(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B1C0(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0xc) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82694798
char* CountedObjectDeletingDtor_82694798(char* pThis, unsigned flags)
{
    char* pBase = pThis ? pThis + 4 : 0;
    sub_8261B080(pBase + 8);
    *(char**)pThis = Vtbl_820E5958;
    *(char**)(pThis + 0xc) = Vtbl_820E61E8;
    --g_InstanceCount_82DE44A8;
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
