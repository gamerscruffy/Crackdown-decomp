// Deleting-destructor thunks of iostream-derived objects (ios_base virtual base at the subtracted offset). PROVISIONAL names; owners unidentified.
#include "fundamental/Memory.h"

extern char Vtbl_8207CC9C[];
extern void sub_82AB4678(char* pThis);
extern void sub_821874C0(char* pThis);
extern void sub_821D20C0(char* pThis);
extern void sub_821D2DC8(char* pThis);
extern void sub_8239BF58(char* pThis);

// retail 82187DF8
char* IosDeletingThunk_82187DF8(char* pBase, unsigned flags)
{
    char* pThis = pBase - 0xc;
    char* pIos = pThis + 0xc;
    sub_821874C0(pIos);
    *(char**)pIos = Vtbl_8207CC9C;
    sub_82AB4678(pIos);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 821D3558
char* IosDeletingThunk_821D3558(char* pBase, unsigned flags)
{
    char* pThis = pBase - 0x58;
    char* pIos = pThis + 0x58;
    sub_821D20C0(pIos);
    *(char**)pIos = Vtbl_8207CC9C;
    sub_82AB4678(pIos);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 821D3630
char* IosDeletingThunk_821D3630(char* pBase, unsigned flags)
{
    char* pThis = pBase - 0x54;
    char* pIos = pThis + 0x54;
    sub_821D2DC8(pIos);
    *(char**)pIos = Vtbl_8207CC9C;
    sub_82AB4678(pIos);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8239C358
char* IosDeletingThunk_8239C358(char* pBase, unsigned flags)
{
    char* pThis = pBase - 0x448;
    char* pIos = pThis + 0x448;
    sub_8239BF58(pIos);
    *(char**)pIos = Vtbl_8207CC9C;
    sub_82AB4678(pIos);
    if ((flags & 1) && pThis)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
