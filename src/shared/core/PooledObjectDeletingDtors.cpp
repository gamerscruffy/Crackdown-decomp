// Deleting destructors of pooled objects whose vptr is reset to the generic base vtable 820E5958, then freed through the
// global block allocator (PROVISIONAL names; owner classes unidentified). The last argument is the memory type.
#include "core/cBlockAllocator.h"

extern char Vtbl_820E5958[]; // retail 820E5958

// retail 8296CC38
char* PooledObjectDeletingDtor_8296CC38(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x24);
    return pThis;
}

// retail 8297C168
char* PooledObjectDeletingDtor_8297C168(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x1c);
    return pThis;
}

// retail 82989618
char* PooledObjectDeletingDtor_82989618(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x2b);
    return pThis;
}

// retail 82993F40
char* PooledObjectDeletingDtor_82993F40(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x28);
    return pThis;
}

// retail 8299C020
char* PooledObjectDeletingDtor_8299C020(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x1f);
    return pThis;
}

// retail 8299EA20
char* PooledObjectDeletingDtor_8299EA20(char* pThis, unsigned flags)
{
    *(char**)pThis = Vtbl_820E5958;
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, *(unsigned short*)(pThis + 4), 0x12);
    return pThis;
}

extern void sub_8213CCC8(void* pThis);

// retail 8213CC58
char* PooledObjectDeletingDtor_8213CC58(char* pThis, unsigned flags)
{
    sub_8213CCC8(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x8, 0x1c);
    return pThis;
}

extern void sub_82297B80(void* pThis);

// retail 82297B10
char* PooledObjectDeletingDtor_82297B10(char* pThis, unsigned flags)
{
    sub_82297B80(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x8, 0x1c);
    return pThis;
}

extern void sub_82297F10(void* pThis);

// retail 82297EA0
char* PooledObjectDeletingDtor_82297EA0(char* pThis, unsigned flags)
{
    sub_82297F10(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x8, 0x1c);
    return pThis;
}

extern void sub_82951F08(void* pThis);

// retail 82951F90
char* PooledObjectDeletingDtor_82951F90(char* pThis, unsigned flags)
{
    sub_82951F08(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x50, 0x18);
    return pThis;
}

extern void sub_8295D2D0(void* pThis);

// retail 8295D400
char* PooledObjectDeletingDtor_8295D400(char* pThis, unsigned flags)
{
    sub_8295D2D0(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x48, 0x22);
    return pThis;
}

extern void sub_829978F0(void* pThis);

// retail 82980578
char* PooledObjectDeletingDtor_82980578(char* pThis, unsigned flags)
{
    sub_829978F0(pThis);
    if (flags & 1)
        g_pBlockAllocator_82D1AEE8->Free(pThis, 0x2c, 0x2c);
    return pThis;
}
