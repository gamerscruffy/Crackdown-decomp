// .\visualdebugger\viewer\hkConstraintViewer.cpp (Havok 4.x), raw-offset style like the other viewer files.
// Owner evidence: timer string "TthkConstraintViewer" (8204FD70) in 829E5B08 and the viewer registry name "Constraint" (8204FD28,
// registered by 829E5E00); the neighbouring functions share its vtables (8204FD68/8204FD50/8204FD48/8204FD3C). The file name is
// derived from the timer string only (no assert string names it).
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0: hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8
extern int g_nUnknown82D1C3D8;                                                         // retail 82D1C3D8 (type id / display id)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (viewer base destructor body)
extern void sub_829E65C0(void* pThis);                                                 // retail 829E65C0 (viewer base constructor)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void* PoolDeletingDtor_829E5D98(void* pThis, unsigned nFlags);                  // retail 829E5D98 (deleting destructor)
extern void sub_829E94A8(void* pObj);                                                  // retail 829E94A8 (constraint draw state constructor)
extern void sub_829F5390(void* pObj);                                                  // retail 829F5390 (0x90-byte sub-object constructor)
extern void sub_829F3650(void* pObj);                                                  // retail 829F3650 (sub-object destructor)
extern int Linear_829E5628(int p0);                                                // retail 829E5628 (Linear_829E5628: 0x290-byte draw state constructor)
extern void sub_829EB8B8(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EB8B8 (draw, constraint type 0)
extern void sub_829EB660(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EB660 (draw, constraint type 1)
extern void sub_829EB1F0(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EB1F0 (draw, constraint types 2 / 4)
extern void sub_829EA2E0(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EA2E0 (draw, constraint type 3)
extern void sub_829E98F8(void* pState, void* pEntry, void* pParam, int nId);           // retail 829E98F8 (draw, constraint types 5 / 7)
extern void sub_829EADA0(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EADA0 (draw, constraint type 6)
extern void sub_829EAB70(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EAB70 (draw, constraint type 8)
extern void sub_829EA608(void* pState, void* pEntry, void* pParam, int nId);           // retail 829EA608 (draw, constraint type 9)
extern void sub_829E9EE8(void* pState, void* pEntry, void* pParam, int nId);           // retail 829E9EE8 (draw, constraint type 14)
extern void sub_8298AB28(void* pOut, int nA, int nB, int nC, int nD, int nE);          // retail 8298AB28 (builds a temporary constraint entry)
extern void sub_8298AA20(void* pObj);                                                  // retail 8298AA20 (temporary constraint entry destructor)
extern int sub_8294F0D8(void* pObj);                                                   // retail 8294F0D8
extern char Vtbl_8204FD68[], Vtbl_8204FD50[], Vtbl_8204FD48[], Vtbl_8204FD3C[], Vtbl_8204F798[]; // retail vtables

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

// retail 829E5678 (PROVISIONAL name): draws one constraint entry. Dispatches on the constraint's type (vslot 3 of the object at
// entry+0xC; jump table 8204FD18) to the per-type draw functions, each with its own draw-state temporary. Types 12 / 13 build a
// temporary entry from the constraint's data (entry+0x10 / +0x14) and recurse; types 10 / 11 draw nothing.
void hkConstraintViewer_DrawConstraint_829E5678(char* pThis, char* pEntry, void* pParam)
{
    hkMonitorStream_AddTimerCommand("Ttdraw");
    void** pConstraint = *(void***)(pEntry + 0xC);
    int nType = ((int (*)(void*))(*(void***)pConstraint)[3])(pConstraint);
    char aState[0xB10];
    char aSub[0x90];
    char aTemp[0x30];
    switch (nType)
    {
    case 0:
        sub_829E94A8(aState);
        sub_829EB8B8(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 1:
        sub_829E94A8(aState);
        sub_829EB660(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 2:
    case 4:
        sub_829E94A8(aState);
        sub_829F5390(aSub);
        sub_829EB1F0(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        sub_829F3650(aSub);
        break;
    case 3:
        sub_829E94A8(aState);
        sub_829EA2E0(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 5:
    case 7:
        Linear_829E5628((int)aState);
        sub_829E98F8(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        sub_829F3650(aState + 0x4A0);
        sub_829F3650(aState + 0x410);
        sub_829F3650(aState + 0x380);
        sub_829F3650(aState + 0x2F0);
        break;
    case 6:
        sub_829E94A8(aState);
        sub_829EADA0(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 8:
        sub_829E94A8(aState);
        sub_829EAB70(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 9:
        sub_829E94A8(aState);
        sub_829EA608(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 14:
        sub_829E94A8(aState);
        sub_829E9EE8(aState, pEntry, pParam, g_nUnknown82D1C3D8);
        break;
    case 12:
    {
        void** pData = *(void***)(pEntry + 0xC);
        sub_8298AB28(aTemp, *(int*)(pEntry + 0x10), *(int*)(pEntry + 0x14), ((int*)pData)[3], 1, 1);
        hkConstraintViewer_DrawConstraint_829E5678(pThis, aTemp, pParam);
        sub_8298AA20(aTemp);
        break;
    }
    case 13:
    {
        void* pData = *(void**)(pEntry + 0xC);
        int nA = *(int*)(pEntry + 0x14);
        int nB = *(int*)(pEntry + 0x10);
        int nC = sub_8294F0D8(pData);
        sub_8298AB28(aTemp, nB, nA, nC, 1, 1);
        hkConstraintViewer_DrawConstraint_829E5678(pThis, aTemp, pParam);
        sub_8298AA20(aTemp);
        break;
    }
    default:
        break;
    }
    hkMonitorStream_AddTimerCommand("Te");
}

// retail 829E5950 (PROVISIONAL name): constructor body: runs the base constructor, installs the vtables, clears the array at
// +0x2C (data / size / capacity flag) and adds the post-simulation listener (+0x28) to every world of the context (+0x24).
char* hkConstraintViewer_Construct_829E5950(char* pThis)
{
    sub_829E65C0(pThis);
    char* pListener = pThis + 0x28;
    *(char**)(pThis + 0x28) = Vtbl_8204F798;
    *(char**)(pThis + 0x0) = Vtbl_8204FD68;
    *(char**)(pThis + 0x8) = Vtbl_8204FD50;
    *(char**)(pThis + 0x20) = Vtbl_8204FD48;
    *(char**)(pThis + 0x28) = Vtbl_8204FD3C;
    *(int*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(unsigned*)(pThis + 0x34) = 0x80000000;
    char* pContext = *(char**)(pThis + 0x24);
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            sub_82982278((*(void***)(pContext + 0x5C))[i], pListener);
            pContext = *(char**)(pThis + 0x24);
        }
    }
    return pThis;
}

// retail 829E5A10 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkConstraintViewer_GetType_829E5A10()
{
    return g_nUnknown82D1C3D8;
}

// retail 829E5A20 / 829E5A28: deleting-destructor thunks of the secondary bases at +8 and +0x28.
void* hkConstraintViewer_DeletingDtorThunk_829E5A20(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E5D98(pThis - 0x8, nFlags); }
void* hkConstraintViewer_DeletingDtorThunk_829E5A28(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E5D98(pThis - 0x28, nFlags); }

// retail 829E5A30 (PROVISIONAL name): destructor body: installs the vtables, removes the post-simulation listener from every
// world of the context, frees the array at +0x2C and runs the base destructor.
void hkConstraintViewer_Destroy_829E5A30(char* pThis)
{
    char* pListener = pThis + 0x28;
    *(char**)(pThis + 0x0) = Vtbl_8204FD68;
    char* pContext = *(char**)(pThis + 0x24);
    *(char**)(pThis + 0x8) = Vtbl_8204FD50;
    *(char**)(pThis + 0x20) = Vtbl_8204FD48;
    *(char**)(pThis + 0x28) = Vtbl_8204FD3C;
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            sub_82980A08((*(void***)(pContext + 0x5C))[i], pListener);
            pContext = *(char**)(pThis + 0x24);
        }
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x34);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x2C), nCapacity << 2, 0x14);
    *(char**)(pListener) = Vtbl_8204F798;
    sub_829E6500(pThis);
}

// retail 829E5B08 (PROVISIONAL name): post-simulation callback (listener at +0x28). Draws every constraint of every entity of
// the world's two island arrays (+0x38 and +0x44; island entity array +0x34 / count +0x38; entity constraints +0x68 / count
// +0x6C, 0x1C bytes each), passing the viewer's field at this-0x10.
void hkConstraintViewer_PostSimulation_829E5B08(char* pThis, char* pWorld)
{
    hkMonitorStream_AddTimerCommand("TthkConstraintViewer");
    for (int nArray = 0; nArray < 2; nArray++)
    {
        int* pIslands = (int*)(pWorld + (nArray == 0 ? 0x38 : 0x44));
        for (int i = 0; i < pIslands[1]; i++)
        {
            char* pIsland = ((char**)pIslands[0])[i];
            for (int j = 0; j < *(int*)(pIsland + 0x38); j++)
            {
                char* pEntity = (*(char***)(pIsland + 0x34))[j];
                for (int k = 0; k < *(int*)(pEntity + 0x6C); k++)
                    hkConstraintViewer_DrawConstraint_829E5678(pThis - 0x28, *(char**)(pEntity + 0x68) + k * 0x1C,
                                                               *(void**)(pThis - 0x10));
            }
        }
    }
    hkMonitorStream_AddTimerCommand("Te");
}
