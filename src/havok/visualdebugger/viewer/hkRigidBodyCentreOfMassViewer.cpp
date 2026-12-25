// .\visualdebugger\viewer\hkRigidBodyCentreOfMassViewer.cpp (Havok 4.x), raw-offset style like the other viewer files.
// Owner evidence: timer strings "TthkRigidBodyCentreOfMassViewer" (8204FB44), "TtgetMassAndLines" (8204FB20) and "Ttdisplay3lines" (8204FB34)
// are referenced from 829E3350; the neighbouring functions share its vtables (8204FB9C/8204FB84/8204F840/8204FB70/8204FB64).
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0: hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8
extern float g_fUnknown820ED650;                                                       // retail 820ED650
extern float g_fUnknown82000A94;                                                       // retail 82000A94
extern float sub_82988A48(void* pBody);                                                // retail 82988A48 (rigid body mass)
extern void sub_829DF780(void* pThis, void* pWorld);                                   // retail 829DF780 (add world)
extern void sub_829DF5D8(void* pThis, void* pWorld);                                   // retail 829DF5D8 (remove world)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (viewer base destructor body)
extern void sub_829809C0(void* pWorld, void* pListener);                               // retail 829809C0 (hkWorld: remove listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void sub_82982208(void* pWorld, void* pListener);                               // retail 82982208 (hkWorld: add listener)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern int g_nUnknown82D1C3C0, g_nUnknown82D1C3C8;                                     // retail 82D1C3C0 / 82D1C3C8 (type id / display id)
extern void* PoolDeletingDtor_829E3960(void* pThis, unsigned nFlags);                  // retail 829E3960 (deleting destructor)
extern char Vtbl_8204FB9C[], Vtbl_8204FB84[], Vtbl_8204F840[], Vtbl_8204FB70[], Vtbl_8204FB64[]; // retail vtables of the bases
extern char Vtbl_8204F798[], Vtbl_82096FF0[], Vtbl_820E5958[];                         // retail 8204F798 / 82096FF0 / 820E5958

static __forceinline void hkMonitorStream_AddTimerCommand(const char* pName)
{
    char* pStream = t_pMonitorStream;
    unsigned* pCmd = *(unsigned**)(pStream + 0xC);
    if (pCmd < *(unsigned**)(pStream + 0x10))
    {
        pCmd[0] = (unsigned)pName;
        pCmd[1] = (unsigned)__mftb();
        pCmd[2] = (unsigned)(*g_pUnknown82BA1BE8 >> 32);
        *(unsigned**)(pStream + 0xC) = pCmd + 3;
    }
}

// retail 829E3350 (PROVISIONAL name): post-simulation callback. For every body entity (array this+4 / count this+8) with a
// non-trivial mass, draws three lines from the centre of mass along the body's axes through the display handler at this-0x14
// (vslot 7), coloured red/green/blue.
void hkRigidBodyCentreOfMassViewer_PostSimulation_829E3350(char* pThis)
{
    hkMonitorStream_AddTimerCommand("TthkRigidBodyCentreOfMassViewer");
    for (int i = 0; i < *(int*)(pThis + 8); i++)
    {
        char* pEntity = (*(char***)(pThis + 4))[i];
        if (sub_82988A48(*(char**)(pEntity + 0x50)) == g_fUnknown82000A94)
            continue;

        hkMonitorStream_AddTimerCommand("TtgetMassAndLines");
        float aEnds[3][4];
        float aOrigin[4];
        for (int k = 0; k < 3; k++)
            for (int c = 0; c < 4; c++)
                aEnds[k][c] = g_fUnknown820ED650;
        char* pBody = *(char**)(pEntity + 0x50);
        for (int c = 0; c < 4; c++)
            aOrigin[c] = ((float*)(pBody + 0x60))[c];
        for (int k = 0; k < 3; k++)
            for (int c = 0; c < 4; c++)
                aEnds[k][c] = ((float*)(pBody + 0x60))[c] + ((float*)(pBody + 0x10 + 0x10 * k))[c];
        hkMonitorStream_AddTimerCommand("Te");

        hkMonitorStream_AddTimerCommand("Ttdisplay3lines");
        void* pHandler = *(void**)(pThis - 0x14);
        typedef void (*DisplayLineFn)(void*, void*, void*, unsigned, int);
        ((DisplayLineFn)(*(void***)pHandler)[0x1C / 4])(pHandler, aOrigin, aEnds[0], 0xFFFF0000, g_nUnknown82D1C3C0);
        ((DisplayLineFn)(*(void***)pHandler)[0x1C / 4])(pHandler, aOrigin, aEnds[1], 0xFF008000, g_nUnknown82D1C3C0);
        ((DisplayLineFn)(*(void***)pHandler)[0x1C / 4])(pHandler, aOrigin, aEnds[2], 0xFF0000FF, g_nUnknown82D1C3C0);
        hkMonitorStream_AddTimerCommand("Te");
    }
    hkMonitorStream_AddTimerCommand("Te");
}

// retail 829E3740 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkRigidBodyCentreOfMassViewer_GetType_829E3740()
{
    return g_nUnknown82D1C3C0;
}

// retail 829E3750 / 829E3758 / 829E3760: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkRigidBodyCentreOfMassViewer_DeletingDtorThunk_829E3750(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3960(pThis - 0x8, nFlags); }
void* hkRigidBodyCentreOfMassViewer_DeletingDtorThunk_829E3758(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3960(pThis - 0x28, nFlags); }
void* hkRigidBodyCentreOfMassViewer_DeletingDtorThunk_829E3760(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3960(pThis - 0x2C, nFlags); }

// retail 829E3768 (PROVISIONAL name): init; adds every world of the context (+0x1C; worlds at +0x5C / count +0x60).
void hkRigidBodyCentreOfMassViewer_Init_829E3768(char* pThis)
{
    char* pContext = *(char**)(pThis + 0x1C);
    if (!pContext)
        return;
    for (int i = 0; i < *(int*)(pContext + 0x60); i++)
    {
        sub_829DF780(pThis - 8, (*(void***)(pContext + 0x5C))[i]);
        pContext = *(char**)(pThis + 0x1C);
    }
}

// retail 829E37D0 (PROVISIONAL name): destructor body: installs the vtables, removes every world of the context, frees the
// body array (+0x30) and runs the base destructor.
void hkRigidBodyCentreOfMassViewer_Destroy_829E37D0(char* pThis)
{
    *(char**)(pThis + 0x0) = Vtbl_8204FB9C;
    *(char**)(pThis + 0x8) = Vtbl_8204FB84;
    *(char**)(pThis + 0x20) = Vtbl_8204F840;
    *(char**)(pThis + 0x28) = Vtbl_8204FB70;
    *(char**)(pThis + 0x2C) = Vtbl_8204FB64;
    char* pContext = *(char**)(pThis + 0x24);
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            sub_829DF5D8(pThis, (*(void***)(pContext + 0x5C))[i]);
            pContext = *(char**)(pThis + 0x24);
        }
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    sub_829E6500(pThis);
}

// retail 829E39C8 (PROVISIONAL name): removes the viewer's listeners (+0x28 / +0x2C) from the world and reports every entity of
// the world (array +0xB8 / count +0xBC) to the listener's removal slot (vslot 2).
void hkRigidBodyCentreOfMassViewer_RemoveWorld_829E39C8(char* pThis, char* pWorld)
{
    sub_829809C0(pWorld, pThis ? pThis + 0x28 : 0);
    sub_82980A08(pWorld, pThis ? pThis + 0x2C : 0);
    int* pArray = (int*)(pWorld + 0xB8);
    char* pListener = pThis + 0x28;
    for (int i = 0; i < pArray[1]; i++)
        ((void (*)(void*, void*))(*(void***)pListener)[2])(pListener, ((void**)pArray[0])[i]);
}

// retail 829E3A60 (PROVISIONAL name): adds the viewer's listeners (+0x28 / +0x2C) to the world and reports every entity of the
// world (array +0xB8 / count +0xBC) to the listener's add slot (vslot 1).
void hkRigidBodyCentreOfMassViewer_AddWorld_829E3A60(char* pThis, char* pWorld)
{
    sub_82982208(pWorld, pThis ? pThis + 0x28 : 0);
    sub_82982278(pWorld, pThis ? pThis + 0x2C : 0);
    int* pArray = (int*)(pWorld + 0xB8);
    char* pListener = pThis + 0x28;
    for (int i = 0; i < pArray[1]; i++)
        ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, ((void**)pArray[0])[i]);
}

// retail 829E3AF8 (PROVISIONAL name): entity removed: swap-removes the entity from the array at this+8 and asks the display
// handler at this-0x10 (vslot 4) to drop its display (id entity+0x14).
void hkRigidBodyCentreOfMassViewer_RemoveEntity_829E3AF8(char* pThis, char* pEntity)
{
    int* pArray = (int*)(pThis + 8);
    int nCount = pArray[1];
    char** ppData = (char**)pArray[0];
    for (int i = 0; i < nCount; i++)
    {
        if (ppData[i] == pEntity)
        {
            pArray[1] = nCount - 1;
            ppData[i] = ppData[nCount - 1];
            break;
        }
    }
    void* pHandler = *(void**)(pThis - 0x10);
    ((void (*)(void*, char*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, pEntity + 0x14, g_nUnknown82D1C3C8);
}

// retail 829E3B80 (PROVISIONAL name): destructor of the entity-array base: frees the array at +8 (capacity +0x10) and leaves vtable 820E5958.
void hkRigidBodyCentreOfMassViewer_BaseDestroy_829E3B80(char* pThis)
{
    unsigned nCapacity = *(unsigned*)(pThis + 0x10);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 8), nCapacity << 2, 0x14);
    *(char**)pThis = Vtbl_820E5958;
}
