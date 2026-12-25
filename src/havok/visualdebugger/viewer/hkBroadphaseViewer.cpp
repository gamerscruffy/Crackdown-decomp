// .\visualdebugger\viewer\hkBroadphaseViewer.cpp (Havok 4.x), raw-offset style like the other viewer files.
// Owner evidence: timer string "TthkBroadphaseViewer" (8204FDB8) in 829E6140 and the viewer registry name "Broadphase" (8204A2C0,
// registered by 829E6100); the neighbouring functions share its vtables (8204FDB0/8204FD98/8204FD48/8204FD8C). The file name is
// derived from the timer string only (no assert string names it).
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0: hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8
extern int g_nUnknown82D1C3DC;                                                         // retail 82D1C3DC (type id / display id)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (viewer base destructor body)
extern void sub_829E65C0(void* pThis);                                                 // retail 829E65C0 (viewer base constructor)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void* PoolDeletingDtor_829E6098(void* pThis, unsigned nFlags);                  // retail 829E6098 (deleting destructor)
extern void sub_8294EAC8(void* pArray, int nCount, int nElemSize);                     // retail 8294EAC8 (hkArray reserve)
extern void sub_829F36D8(void* pElem);                                                 // retail 829F36D8 (0x80-byte element constructor)
extern void sub_829F36B8(void* pElem, void* pMin, void* pMax);                         // retail 829F36B8 (element init from an aabb)
extern void sub_829DEBE8(void* pDst, void* pSrc);                                      // retail 829DEBE8 (0x80-byte element copy constructor)
extern char Vtbl_8204FDB0[], Vtbl_8204FD98[], Vtbl_8204FD48[], Vtbl_8204FD8C[], Vtbl_8204F798[]; // retail vtables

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

// retail 829E5E40 (PROVISIONAL name): constructor body: runs the base constructor, installs the vtables, clears the array at
// +0x2C (data / size / capacity flag) and adds the post-simulation listener (+0x28) to every world of the context (+0x24).
char* hkBroadphaseViewer_Construct_829E5E40(char* pThis)
{
    sub_829E65C0(pThis);
    char* pListener = pThis + 0x28;
    *(char**)(pThis + 0x28) = Vtbl_8204F798;
    *(char**)(pThis + 0x0) = Vtbl_8204FDB0;
    *(char**)(pThis + 0x8) = Vtbl_8204FD98;
    *(char**)(pThis + 0x20) = Vtbl_8204FD48;
    *(char**)(pThis + 0x28) = Vtbl_8204FD8C;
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

// retail 829E5F00 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkBroadphaseViewer_GetType_829E5F00()
{
    return g_nUnknown82D1C3DC;
}

// retail 829E5F10 / 829E5F18: deleting-destructor thunks of the secondary bases at +0x28 and +8.
void* hkBroadphaseViewer_DeletingDtorThunk_829E5F10(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E6098(pThis - 0x28, nFlags); }
void* hkBroadphaseViewer_DeletingDtorThunk_829E5F18(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E6098(pThis - 0x8, nFlags); }

// retail 829E5F20 (PROVISIONAL name): destructor body: installs the vtables, removes the post-simulation listener from every
// world of the context, destroys and frees the 0x80-byte entries of the array at +0x2C and runs the base destructor.
void hkBroadphaseViewer_Destroy_829E5F20(char* pThis)
{
    char* pListener = pThis + 0x28;
    *(char**)(pThis + 0x0) = Vtbl_8204FDB0;
    char* pContext = *(char**)(pThis + 0x24);
    *(char**)(pThis + 0x8) = Vtbl_8204FD98;
    *(char**)(pThis + 0x20) = Vtbl_8204FD48;
    *(char**)(pThis + 0x28) = Vtbl_8204FD8C;
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            sub_82980A08((*(void***)(pContext + 0x5C))[i], pListener);
            pContext = *(char**)(pThis + 0x24);
        }
    }
    int nSize = *(int*)(pThis + 0x30);
    for (int n = 0; nSize > 0; nSize--, n += 0x80)
    {
        void** pEntry = (void**)(*(char**)(pThis + 0x2C) + n);
        ((void (*)(void*, int))(*(void***)*pEntry)[0])(pEntry, 0);
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x34);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x2C), nCapacity << 7, 0x14);
    *(char**)(pListener) = Vtbl_8204F798;
    sub_829E6500(pThis);
}

// retail 829E6140 (PROVISIONAL name): post-simulation callback. Asks the world's broadphase (world+0x64, vslot 8) for all its
// aabbs (0x20 bytes each, into a 0x400-element local array), grows the viewer's entry array (this+4: data / size / capacity,
// 0x80 bytes per entry) to that count, rebuilds one entry per aabb and hands the entry pointers to the display handler at
// this-0x10 (vslot 9) with colour 0xFFFF0000.
void hkBroadphaseViewer_PostSimulation_829E6140(char* pThis, char* pWorld)
{
    hkMonitorStream_AddTimerCommand("TthkBroadphaseViewer");

    char aInline[0x8000];
    struct { char* m_pData; int m_nSize; unsigned m_nCapacity; } aabbs = { aInline, 0, 0x80000400 };
    void* pBroadphase = *(void**)(pWorld + 0x64);
    ((void (*)(void*, void*))(*(void***)pBroadphase)[8])(pBroadphase, &aabbs);

    int nCount = aabbs.m_nSize;
    int* pEntries = (int*)(pThis + 4);
    if (nCount > *(int*)(pThis + 8))
    {
        int nOld = pEntries[1];
        if (nCount < nOld)
        {
            // unreachable shrink path of the inlined hkArray::setSize (count > size was tested above)
            char* pData = (char*)pEntries[0];
            for (int n = nCount * 0x80, i = nOld - nCount; i != 0; i--, n += 0x80)
                ((void (*)(void*, int))(*(void***)*(void**)(pData + n))[0])(pData + n, 0);
        }
        else
        {
            unsigned nCap = (unsigned)pEntries[2];
            if (nCount > (int)(nCap & 0x3FFFFFFF))
            {
                int nNew = (int)(nCap & 0x3FFFFFFF) * 2;
                if (nNew < nCount)
                    nNew = nCount;
                char* pOld = (char*)pEntries[0];
                pEntries[0] = 0;
                pEntries[1] = 0;
                pEntries[2] = 0x80000000;
                if (nNew > 0)
                    sub_8294EAC8(pEntries, nNew, 0x80);
                char* pNew = (char*)pEntries[0];
                for (int i = 0; i < nOld; i++)
                    if (pNew + i * 0x80)
                        sub_829DEBE8(pNew + i * 0x80, pOld + i * 0x80);
                pEntries[1] = nOld;
                for (int i = 0; i < nOld; i++)
                {
                    void** pEntry = (void**)(pOld + i * 0x80);
                    ((void (*)(void*, int))(*(void***)*pEntry)[0])(pEntry, 0);
                }
                if (!(nCap & 0x80000000))
                    sub_8294E7F0(t_pThreadPool, pOld, nCap << 7, 0x14);
            }
            char* pData = (char*)pEntries[0];
            for (int i = nOld; i < nCount; i++)
                if (pData + i * 0x80)
                    sub_829F36D8(pData + i * 0x80);
        }
        pEntries[1] = nCount;
    }

    struct { char** m_pData; int m_nSize; unsigned m_nCapacity; } ptrs = { 0, 0, 0x80000000 };
    if (aabbs.m_nSize > 0)
        sub_8294EAC8(&ptrs, aabbs.m_nSize, 4);
    ptrs.m_nSize = nCount;
    for (int i = aabbs.m_nSize - 1; i >= 0; i--)
    {
        sub_829F36B8((char*)pEntries[0] + i * 0x80, aabbs.m_pData + i * 0x20, aabbs.m_pData + i * 0x20 + 0x10);
        ptrs.m_pData[i] = (char*)pEntries[0] + i * 0x80;
    }

    void* pHandler = *(void**)(pThis - 0x10);
    ((void (*)(void*, void*, int, int))(*(void***)pHandler)[9])(pHandler, &ptrs, 0xFFFF0000, g_nUnknown82D1C3DC);
    hkMonitorStream_AddTimerCommand("Te");

    if (!(ptrs.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, ptrs.m_pData, ptrs.m_nCapacity << 2, 0x14);
    if (!(aabbs.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, aabbs.m_pData, aabbs.m_nCapacity << 5, 0x14);
}
