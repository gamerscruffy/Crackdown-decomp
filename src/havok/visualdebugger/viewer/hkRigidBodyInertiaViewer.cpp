// .\visualdebugger\viewer\hkRigidBodyInertiaViewer.cpp (Havok 4.x), raw-offset style like the other viewer files.
// Owner evidence: timer string "TthkRigidBodyInertiaViewer" (8204F894) in 829DFDD8, which also uses the type id 82D1C398 returned by
// 829DFB08; 829DFB30 (destructor body) calls 829DF5D8 and shares vtables 8204F860/8204F848/8204F840/8204F82C/8204F820 with it.
// 829DF5D8 is also called by hkRigidBodyCentreOfMassViewer_Destroy (identical-code fold with this class's listener function).
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (viewer base destructor body)
extern void sub_82980978(void* pWorld, void* pListener);                               // retail 82980978 (hkWorld: remove island activation listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void sub_82982198(void* pWorld, void* pListener);                               // retail 82982198 (hkWorld: add island activation listener)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern int g_nUnknown82D1C398;                                                         // retail 82D1C398 (type id)
extern void* PoolDeletingDtor_829DFD70(void* pThis, unsigned nFlags);                  // retail 829DFD70 (deleting destructor)
extern char Vtbl_8204F860[], Vtbl_8204F848[], Vtbl_8204F840[], Vtbl_8204F82C[], Vtbl_8204F820[]; // retail vtables of the bases
extern char Vtbl_8204F798[], Vtbl_82096FF0[];                                          // retail 8204F798 / 82096FF0

// retail 829DF5D8 (PROVISIONAL name): removes the viewer's listeners (+0x28 / +0x2C) from the world and reports every entity of
// the world's active islands (+0x38), inactive islands (+0x44) and fixed island (+0x30) to the listener's removal slot (vslot 2).
void hkRigidBodyInertiaViewer_RemoveWorld_829DF5D8(char* pThis, char* pWorld)
{
    sub_82980978(pWorld, pThis ? pThis + 0x28 : 0);
    sub_82980A08(pWorld, pThis ? pThis + 0x2C : 0);
    for (int nArray = 0; nArray < 2; nArray++)
    {
        int* pIslands = (int*)(pWorld + (nArray == 0 ? 0x38 : 0x44));
        for (int i = 0; i < pIslands[1]; i++)
        {
            int* pEntities = (int*)(((char**)pIslands[0])[i] + 0x34);
            for (int j = 0; j < pEntities[1]; j++)
            {
                void** pListener = (void**)(pThis + 0x28);
                ((void (*)(void*, void*))(*(void***)pListener)[2])(pListener, ((void**)pEntities[0])[j]);
            }
        }
    }
    char* pFixed = *(char**)(pWorld + 0x30);
    if (pFixed)
    {
        int* pEntities = (int*)(pFixed + 0x34);
        for (int j = 0; j < pEntities[1]; j++)
        {
            void** pListener = (void**)(pThis + 0x28);
            ((void (*)(void*, void*))(*(void***)pListener)[2])(pListener, ((void**)pEntities[0])[j]);
        }
    }
}

// retail 829DF780 (PROVISIONAL name): the mirror of the above: adds the listeners (+0x28 / +0x2C) to the world and reports every
// entity to the listener's add slot (vslot 1).
void hkRigidBodyInertiaViewer_AddWorld_829DF780(char* pThis, char* pWorld)
{
    sub_82982198(pWorld, pThis ? pThis + 0x28 : 0);
    sub_82982278(pWorld, pThis ? pThis + 0x2C : 0);
    for (int nArray = 0; nArray < 2; nArray++)
    {
        int* pIslands = (int*)(pWorld + (nArray == 0 ? 0x38 : 0x44));
        for (int i = 0; i < pIslands[1]; i++)
        {
            int* pEntities = (int*)(((char**)pIslands[0])[i] + 0x34);
            for (int j = 0; j < pEntities[1]; j++)
            {
                void** pListener = (void**)(pThis + 0x28);
                ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, ((void**)pEntities[0])[j]);
            }
        }
    }
    char* pFixed = *(char**)(pWorld + 0x30);
    if (pFixed)
    {
        int* pEntities = (int*)(pFixed + 0x34);
        for (int j = 0; j < pEntities[1]; j++)
        {
            void** pListener = (void**)(pThis + 0x28);
            ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, ((void**)pEntities[0])[j]);
        }
    }
}

// retail 829DF928 (PROVISIONAL name): removes an entity from the viewer's body array (this+8: data / size) by swapping in the
// last element; does nothing when it is not in the array.
void hkRigidBodyInertiaViewer_RemoveEntity_829DF928(char* pThis, void* pEntity)
{
    int* pArray = (int*)(pThis + 8);
    int nIndex = 0;
    for (; nIndex < pArray[1]; nIndex++)
        if (((void**)pArray[0])[nIndex] == pEntity)
            break;
    if (nIndex >= pArray[1])
        nIndex = -1;
    if (nIndex < 0)
        return;
    int nLast = pArray[1] - 1;
    pArray[1] = nLast;
    ((void**)pArray[0])[nIndex] = ((void**)pArray[0])[nLast];
}

// retail 829DF990 (PROVISIONAL name): init; adds every world of the context (+0x1C; worlds at +0x5C / count +0x60).
void hkRigidBodyInertiaViewer_Init_829DF990(char* pThis)
{
    char* pContext = *(char**)(pThis + 0x1C);
    if (!pContext)
        return;
    int nWorlds = *(int*)(pContext + 0x60);
    for (int i = 0; i < nWorlds; i++)
        hkRigidBodyInertiaViewer_AddWorld_829DF780(pThis - 8, (*(char***)(*(char**)(pThis + 0x1C) + 0x5C))[i]);
}

// retail 829DF9E8 / 829DF9F0: thunks of the listener at +0x20 to the remove / add world functions.
void hkRigidBodyInertiaViewer_RemoveWorldThunk_829DF9E8(char* pThis, char* pWorld) { hkRigidBodyInertiaViewer_RemoveWorld_829DF5D8(pThis - 0x20, pWorld); }
void hkRigidBodyInertiaViewer_AddWorldThunk_829DF9F0(char* pThis, char* pWorld) { hkRigidBodyInertiaViewer_AddWorld_829DF780(pThis - 0x20, pWorld); }

// retail 829DF9F8 (PROVISIONAL name): appends an entity to the viewer's body array (this+8: data / size / capacity).
void hkRigidBodyInertiaViewer_AddEntity_829DF9F8(char* pThis, void* pEntity)
{
    char* pArray = pThis + 8;
    if (*(int*)(pArray + 4) == (int)(*(unsigned*)(pArray + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pArray, 4);
    (*(void***)pArray)[*(int*)(pArray + 4)] = pEntity;
    ++*(int*)(pArray + 4);
}

// retail 829DFB08 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkRigidBodyInertiaViewer_GetType_829DFB08()
{
    return g_nUnknown82D1C398;
}

// retail 829DFB18 / 829DFB20 / 829DFB28: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkRigidBodyInertiaViewer_DeletingDtorThunk_829DFB18(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829DFD70(pThis - 0x8, nFlags); }
void* hkRigidBodyInertiaViewer_DeletingDtorThunk_829DFB20(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829DFD70(pThis - 0x28, nFlags); }
void* hkRigidBodyInertiaViewer_DeletingDtorThunk_829DFB28(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829DFD70(pThis - 0x2C, nFlags); }

// retail 829DFB30 (PROVISIONAL name): destructor body: installs the vtables, removes every world of the context, destroys and
// frees the 0x70-byte display entries (+0x3C / count +0x40 / capacity +0x44), frees the body array (+0x30) and runs the base
// destructor.
void hkRigidBodyInertiaViewer_Destroy_829DFB30(char* pThis)
{
    *(char**)(pThis + 0x0) = Vtbl_8204F860;
    *(char**)(pThis + 0x8) = Vtbl_8204F848;
    *(char**)(pThis + 0x20) = Vtbl_8204F840;
    *(char**)(pThis + 0x28) = Vtbl_8204F82C;
    *(char**)(pThis + 0x2C) = Vtbl_8204F820;
    char* pContext = *(char**)(pThis + 0x24);
    if (pContext)
    {
        int nWorlds = *(int*)(pContext + 0x60);
        for (int i = 0; i < nWorlds; i++)
            hkRigidBodyInertiaViewer_RemoveWorld_829DF5D8(pThis, (*(char***)(pContext + 0x5C))[i]);
    }
    int nSize = *(int*)(pThis + 0x40);
    for (int n = 0; nSize > 0; nSize--, n += 0x70)
    {
        void** pEntry = (void**)(*(char**)(pThis + 0x3C) + n);
        ((void (*)(void*, int))(*(void***)*pEntry)[0])(pEntry, 0);
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x44);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x3C), (nCapacity & 0x3FFFFFFF) * 0x70, 0x14);
    nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    sub_829E6500(pThis);
}
