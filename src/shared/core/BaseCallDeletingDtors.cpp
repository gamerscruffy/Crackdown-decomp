#if 0 // retail keeps flags (r4) live across the base call: custom convention, not matchable yet
// Deleting destructors: store the vtable, run the base destructor body, free on flag (PROVISIONAL names; owners unidentified).
#include "fundamental/Memory.h"

extern void sub_822ECA20(char* pThis);
extern void sub_82348540(char* pThis);
extern void sub_8234D578(char* pThis);
extern char Vtbl_8208D488[];
extern char Vtbl_8208D508[];
extern char Vtbl_82096EB4[];
extern char Vtbl_82096FA4[];

// retail 822F99B8
char* BaseCallDeletingDtor_822F99B8(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_8208D488;
    sub_822ECA20(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82314DF0
char* BaseCallDeletingDtor_82314DF0(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_8208D508;
    sub_822ECA20(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 82347A80
char* BaseCallDeletingDtor_82347A80(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_82096EB4;
    sub_82348540(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8234D518
char* BaseCallDeletingDtor_8234D518(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_82096FA4;
    sub_8234D578(pThis);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
#endif
