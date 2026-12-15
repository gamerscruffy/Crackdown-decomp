// Scalar deleting destructors reached through a secondary-base pointer: adjust this back to the full object,
// run the destructor body, free the block when bit 0 of flags is set (PROVISIONAL grouping/names).
#include "fundamental/Memory.h"

extern char Vtbl_820E5958[]; // retail 820E5958
extern void sub_82418C10(void* pThis); // retail 82418C10

extern void sub_82609EB0(void* pThis); // retail 82609EB0
// retail 8260A358: this - 0x20
void* AdjustedDeletingDtor_8260A358(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x20;
    sub_82609EB0(pBase);
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}

extern void sub_8260F700(void* pThis); // retail 8260F700
// retail 8260F5E8: this - 0x140
void* AdjustedDeletingDtor_8260F5E8(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x140;
    sub_8260F700(pBase);
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}

extern void sub_8261E8E8(void* pThis); // retail 8261E8E8
// retail 8261E878: this - 0x48
void* AdjustedDeletingDtor_8261E878(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x48;
    sub_8261E8E8(pBase);
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}

// retail 82418BA8: secondary-base thunk (this - 0x78); resets the secondary vtable before freeing
void* AdjustedDeletingDtor_82418BA8(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x78;
    char* pSec = pBase + 0x78;
    sub_82418C10(pSec);
    *(unsigned int*)pSec = (unsigned int)Vtbl_820E5958;
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}

// retail 82419390: secondary-base thunk (this - 0x84); resets the secondary vtable before freeing
void* AdjustedDeletingDtor_82419390(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x84;
    char* pSec = pBase + 0x84;
    sub_82418C10(pSec - 0xC);
    *(unsigned int*)pSec = (unsigned int)Vtbl_820E5958;
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}

// retail 8241B1A8: secondary-base thunk (this - 0x474); resets the secondary vtable before freeing
void* AdjustedDeletingDtor_8241B1A8(char* pThis, unsigned flags)
{
    char* pBase = pThis - 0x474;
    char* pSec = pBase + 0x474;
    sub_82418C10(pSec - 0x3FC);
    *(unsigned int*)pSec = (unsigned int)Vtbl_820E5958;
    if ((flags & 1) && pBase)
    {
        Fun_Runtime::cMemoryBlock block(pBase, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pBase;
}
