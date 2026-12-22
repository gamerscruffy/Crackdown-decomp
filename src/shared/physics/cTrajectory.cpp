// cTrajectory.cpp - owner of the trajectory constructor at 82498170 (not yet modeled)

extern int* g_pAllocator_82D1AEE8;
extern void sub_82498170(char* pThis, int nArg, char* pSrc);

// PROVISIONAL name: allocates a 0xC0-byte cTrajectory and constructs it from a source at +0x30
void cTrajectory_Create_82498DB0(char* pSrc, int** ppArg)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0xC0, 0x26);
    *(short*)(pBlock + 4) = 0xC0;
    sub_82498170(pBlock, **ppArg, pSrc + 0x30);
}
