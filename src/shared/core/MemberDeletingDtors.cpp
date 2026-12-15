// Deleting destructors that destroy 1-2 embedded 0x4800-style members, then the 823D6078 base (PROVISIONAL names; owners unidentified).
#include "fundamental/Memory.h"

extern void sub_82404800(char* pThis);
extern void sub_823D6078(char* pThis);
extern char Vtbl_820A7BC8[];
extern char Vtbl_820A7BDC[];
extern char Vtbl_820A7BEC[];
extern char Vtbl_820A7BFC[];
extern char Vtbl_820A7C1C[];

// retail 823D6178
char* MemberDeletingDtor_823D6178(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820A7BC8;
    sub_82404800(pThis + 0x18);
    sub_823D6078(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 823D6270
char* MemberDeletingDtor_823D6270(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820A7BDC;
    sub_82404800(pThis + 0x24);
    sub_82404800(pThis + 0x1c);
    sub_823D6078(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 823D6400
char* MemberDeletingDtor_823D6400(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820A7BEC;
    sub_82404800(pThis + 0x24);
    sub_82404800(pThis + 0x1c);
    sub_823D6078(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 823D65E8
char* MemberDeletingDtor_823D65E8(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820A7BFC;
    sub_82404800(pThis + 0x24);
    sub_82404800(pThis + 0x1c);
    sub_823D6078(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 823D68A0
char* MemberDeletingDtor_823D68A0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820A7C1C;
    sub_82404800(pThis + 0x20);
    sub_82404800(pThis + 0x18);
    sub_823D6078(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
