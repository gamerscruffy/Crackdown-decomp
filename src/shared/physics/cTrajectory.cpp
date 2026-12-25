// cTrajectory.cpp - owner of the trajectory constructor at 82498170 (not yet modeled)

extern int* g_pAllocator_82D1AEE8;
extern void sub_82498170(char* pThis, int nArg, char* pSrc);
extern char g_Vtbl_82096E80[]; // base vtable (written then overwritten at +0x1C)
extern char g_Vtbl_820B804C[]; // cTrajectory primary vtable
extern char g_Vtbl_820B8068[]; // cTrajectory secondary vtable (+0x1C)
extern float g_f82C626C0;
extern void sub_8298C6C8(char* pThis, int nArg, int nZero);
extern void sub_8298B688(char* pObj);
extern void sub_8298B220(char* pObj);
extern void sub_8298C730(char* pThis);
extern void sub_82498390(char* pThis);

// PROVISIONAL name: allocates a 0xC0-byte cTrajectory and constructs it from a source at +0x30
void cTrajectory_Create_82498DB0(char* pSrc, int** ppArg)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0xC0, 0x26);
    *(short*)(pBlock + 4) = 0xC0;
    sub_82498170(pBlock, **ppArg, pSrc + 0x30);
}

// retail 82498170: cTrajectory constructor. pObj is an optional owner (its +0x50 block supplies the start vector).
void sub_82498170(char* pThis, int nArg, char* pSrc)
{
    char* pObj = (char*)nArg;
    unsigned int* p = (unsigned int*)pThis;
    sub_8298C6C8(pThis, nArg, 0);
    p[7] = (unsigned int)g_Vtbl_82096E80;
    p[0] = (unsigned int)g_Vtbl_820B804C;
    p[7] = (unsigned int)g_Vtbl_820B8068;
    *(float*)&p[8] = g_f82C626C0;
    *(float*)&p[9] = g_f82C626C0;
    p[0xC] = ((unsigned int*)pSrc)[0];
    p[0xD] = ((unsigned int*)pSrc)[1];
    p[0xE] = ((unsigned int*)pSrc)[2];
    p[0xF] = 0x3F800000;
    p[0x10] = 0; p[0x11] = 0; p[0x12] = 0;
    p[0x14] = 0; p[0x15] = 0; p[0x16] = 0;
    p[0x18] = 0; p[0x19] = 0; p[0x1A] = 0;
    p[0x1C] = 0;
    p[0x20] = 0x3F800000; p[0x21] = 0; p[0x22] = 0;
    p[0x24] = 0; p[0x25] = 0x3F800000; p[0x26] = 0;
    p[0x28] = 0; p[0x29] = 0; p[0x2A] = 0x3F800000;
    p[0x2C] = 0; p[0x2D] = 0; p[0x2E] = 0;
    p[5] = (unsigned int)"cTrajectory";
    if (pObj)
    {
        sub_8298B688(pObj);
        sub_8298B220(pObj);
        char* pBlk = *(char**)(pObj + 0x50);
        unsigned int z = *(unsigned int*)(pBlk + 0x48);
        unsigned int y = *(unsigned int*)(pBlk + 0x44);
        unsigned int x = *(unsigned int*)(pBlk + 0x40);
        p[0x10] = x; p[0x12] = z; p[0x11] = y;
        p[0x2C] = x; p[0x2E] = z; p[0x2D] = y;
    }
}

// retail 82498328: cTrajectory destructor body (called from PoolDeletingDtor_824982B8).
void sub_82498328(char* pThis)
{
    unsigned int* p = (unsigned int*)pThis;
    p[0] = (unsigned int)g_Vtbl_820B804C;
    p[7] = (unsigned int)g_Vtbl_820B8068;
    if (p[6] != 0)
        sub_82498390(pThis);
    p[7] = (unsigned int)g_Vtbl_82096E80;
    sub_8298C730(pThis);
}

extern void sub_82498390(void* pObj); // retail 82498390

// retail 82498E20: vtable 820B8068 slot 0 - when the field at this-0x14 is non-zero, forwards the sub-object at this-0x1C to 82498390 (PROVISIONAL name)
void cTrajectory_Slot0_82498E20(char* pThis)
{
    if (*(int*)(pThis - 0x14) == 0)
        return;
    sub_82498390(pThis - 0x1C);
}
