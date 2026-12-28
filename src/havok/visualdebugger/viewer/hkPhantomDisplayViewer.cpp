// .\visualdebugger\viewer\hkPhantomDisplayViewer.cpp (Havok 4.x), raw-offset style like the other havok files.
// An hkArray<T*> is {data, size, capacityAndFlags}; bit 31 of the capacity word means the storage is not owned.
#include <ppcintrinsics.h>
class cThreadPool;
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0: hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8
extern float g_fUnknown820ED650;                                                       // retail 820ED650
extern void** g_pUnknown82D1AEE8;                                                      // retail 82D1AEE8: the Havok allocator (vslot 4 alloc(size, type))
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (viewer base destructor body)
extern void sub_829E3A60(void* pThis, void* pWorld);                                   // retail 829E3A60 (add world; shared with hkRigidBodyCentreOfMassViewer)
extern void sub_829E39C8(void* pThis, void* pWorld);                                   // retail 829E39C8 (remove world; shared with hkRigidBodyCentreOfMassViewer)
extern void* PoolDeletingDtor_829E3F48(void* pThis, unsigned nFlags);                  // retail 829E3F48 (deleting destructor)
extern void sub_8294EAC8(void* pArray, int nCount, int nElemSize);                     // retail 8294EAC8 (hkArray reserve)
extern void sub_829F36D8(void* pElem);                                                 // retail 829F36D8 (element constructor, 0x80 bytes)
extern void sub_829F36B8(void* pElem, void* pMin, void* pMax);                         // retail 829F36B8 (element init from an aabb)
extern char Vtbl_8204FBF0[], Vtbl_8204FBD8[], Vtbl_8204FBD0[], Vtbl_8204FBBC[], Vtbl_8204FBB0[], Vtbl_8204FBA8[]; // retail viewer vtables
extern char Vtbl_8204F798[], Vtbl_8204EA8C[];                                          // retail 8204F798 / 8204EA8C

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
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag);        // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                           // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                               // retail 8294F000 (hkOstream destructor)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void** g_pUnknown82D1AF94;                                                      // retail 82D1AF94: the Havok error handler
extern void sub_829E6748(void* pBuilder);                                              // retail 829E6748
extern void sub_829E6758(void* pBuilder, void* pInit);                                 // retail 829E6758
extern void sub_829E7F08(void* pBuilder, void* pShape, void* pGeometries);             // retail 829E7F08: shape -> display geometries
extern char Vtbl_820E5958[];                                                           // retail 820E5958
extern int* g_pUnknown82D1C3C4;                                                        // retail 82D1C3C4: hkArray of the phantom types shown (+8 data, +0xC size)
extern int g_nUnknown82D1C3C8, g_nUnknown82D1C3CC;                                     // retail 82D1C3C8/CC (display ids / colours)

static const char s_szHkPhantomDisplayViewerFile[] = ".\\visualdebugger\\viewer\\hkPhantomDisplayViewer.cpp";

// retail 829E3C80 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkPhantomDisplayViewer_GetType_829E3C80()
{
    return g_nUnknown82D1C3C8;
}

// retail 829E3C90 / 829E3C98 / 829E3CA0: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkPhantomDisplayViewer_DeletingDtorThunk_829E3C90(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3F48(pThis - 0x8, nFlags); }
void* hkPhantomDisplayViewer_DeletingDtorThunk_829E3C98(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3F48(pThis - 0x28, nFlags); }
void* hkPhantomDisplayViewer_DeletingDtorThunk_829E3CA0(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E3F48(pThis - 0x2C, nFlags); }

// retail 829E3CA8 (PROVISIONAL name): init; adds every world of the context (+0x1C; worlds at +0x5C / count +0x60).
void hkPhantomDisplayViewer_Init_829E3CA8(char* pThis)
{
    char* pContext = *(char**)(pThis + 0x1C);
    if (!pContext)
        return;
    for (int i = 0; i < *(int*)(pContext + 0x60); i++)
    {
        sub_829E3A60(pThis - 8, (*(void***)(pContext + 0x5C))[i]);
        pContext = *(char**)(pThis + 0x1C);
    }
}

// retail 829E3D10 (PROVISIONAL name): destructor body: installs the vtables, removes every world of the context, frees the
// phantom array (+0x30) and runs the base destructor.
void hkPhantomDisplayViewer_Destroy_829E3D10(char* pThis)
{
    *(char**)(pThis + 0x0) = Vtbl_8204FBF0;
    *(char**)(pThis + 0x8) = Vtbl_8204FBD8;
    *(char**)(pThis + 0x20) = Vtbl_8204FBD0;
    *(char**)(pThis + 0x28) = Vtbl_8204FBBC;
    *(char**)(pThis + 0x2C) = Vtbl_8204FBB0;
    char* pContext = *(char**)(pThis + 0x24);
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            sub_829E39C8(pThis, (*(void***)(pContext + 0x5C))[i]);
            pContext = *(char**)(pThis + 0x24);
        }
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_8204EA8C;
    sub_829E6500(pThis);
}

// retail 829E3DF8 / 829E3E00: thunks of the listener at +0x20 to the shared remove / add world functions.
void hkPhantomDisplayViewer_RemoveWorldThunk_829E3DF8(char* pThis, char* pWorld) { sub_829E39C8(pThis - 0x20, pWorld); }
void hkPhantomDisplayViewer_AddWorldThunk_829E3E00(char* pThis, char* pWorld) { sub_829E3A60(pThis - 0x20, pWorld); }

// retail 829E3E08 (PROVISIONAL name): allocates (0x14 bytes, type 0x15) and initialises an empty hkArray-like object: vtable
// 8204FBA8, shorts 0x14 / 1 at +4/+6, data = 0, size = 0, capacity flag = not owned.
void* hkPhantomDisplayViewer_CreateTypeList_829E3E08()
{
    char* pObj = ((char* (*)(void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x10 / 4])(g_pUnknown82D1AEE8, 0x14, 0x15);
    *(short*)(pObj + 4) = 0x14;
    *(char**)(pObj + 0) = Vtbl_8204FBA8;
    *(short*)(pObj + 6) = 1;
    *(int*)(pObj + 8) = 0;
    *(int*)(pObj + 0xC) = 0;
    *(unsigned*)(pObj + 0x10) = 0x80000000;
    return pObj;
}

// retail 829E3FB0 (PROVISIONAL name): for a phantom of type 1 or 2 (or one whose type is in the viewer's type list) that has a
// shape, builds the display geometries of the shape, drops the empty ones (reporting "Unable to build display geometry"),
// remembers the phantom in the viewer's list at +8/+0xC/+0x10 and registers the geometries with the display handler at this-0x10.
void hkPhantomDisplayViewer_AddPhantomDisplay_829E3FB0(char* pThis, char* pPhantom)
{
    char* pCollidable = pPhantom + 0x14;
    void* pShape = *(void**)pCollidable;
    int nType = ((int (*)(void*))(*(void***)pPhantom)[4])(pPhantom);

    struct { char** m_pData; int m_nSize; unsigned m_nCapacity; } geoms = { 0, 0, 0x80000000 };

    bool bShow = (nType == 1 || nType == 2);
    if (!bShow)
    {
        int nFound = -1;
        int nCount = g_pUnknown82D1C3C4[3];
        int* pTypes = (int*)g_pUnknown82D1C3C4[2];
        for (int i = 0; i < nCount; i++)
        {
            if (pTypes[i] == nType)
            {
                nFound = i;
                break;
            }
        }
        bShow = (nFound != -1);
    }

    if (bShow && pShape != 0)
    {
        char aBuilderInit[0x1C];
        char aBuilder[0x10];
        sub_829E6748(aBuilderInit);
        sub_829E6758(aBuilder, aBuilderInit);
        sub_829E7F08(aBuilder, pShape, &geoms);

        for (int i = geoms.m_nSize - 1; i >= 0; i--)
        {
            char* pGeom = geoms.m_pData[i];
            if (*(int*)(pGeom + 0x54) == 6 && *(int*)(pGeom + 0x50) == 0)
            {
                char aText[0x200];
                char aStream[0x20];
                sub_8294EF80(aStream, aText, 0x200, true);
                sub_8294ED58(aStream, "Unable to build display geometry from hkShape geometry data");
                ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
                    g_pUnknown82D1AF94, 0, -1, aText, s_szHkPhantomDisplayViewerFile, 0x92);
                sub_8294F000(aStream);
                --geoms.m_nSize;
                geoms.m_pData[i] = geoms.m_pData[geoms.m_nSize];
            }
        }

        void* pArray = pThis + 8;
        if (*(int*)((char*)pArray + 4) == (int)(*(unsigned*)((char*)pArray + 8) & 0x3FFFFFFF))
            Grow_8294EB50(pArray, 4);
        (*(char***)pArray)[*(int*)((char*)pArray + 4)] = pPhantom;
        ++*(int*)((char*)pArray + 4);

        void** pHandler = *(void***)(pThis - 0x10);
        ((void (*)(void*, void*, int, char*, int))(*(void***)pHandler)[1])(
            pHandler, &geoms, *(int*)(pCollidable + 8), pCollidable, g_nUnknown82D1C3C8);
        ((void (*)(void*, int, char*, int))(*(void***)pHandler)[2])(pHandler, g_nUnknown82D1C3CC, pCollidable,
                                                                    g_nUnknown82D1C3C8);

        for (int i = 0; i < geoms.m_nSize; i++)
        {
            void* pGeom = geoms.m_pData[i];
            if (pGeom)
                ((void (*)(void*, int))(*(void***)pGeom)[0])(pGeom, 1);
        }
        *(char**)aBuilder = Vtbl_820E5958;
    }
    if (!(geoms.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, geoms.m_pData, geoms.m_nCapacity << 2, 0x14);
}

// retail 829E42B8 (PROVISIONAL name): post-simulation callback. Builds an aabb-derived 0x80-byte entry for every object of the
// world's array (+0xB8 / count +0xBC; aabb fetched with vslot 5), hands the entry pointers to the display handler at this-0x14
// (vslot 9), then updates the display of every phantom this viewer shows (array this+4 / count this+8, handler vslot 3).
void hkPhantomDisplayViewer_PostSimulation_829E42B8(char* pThis, char* pWorld)
{
    hkMonitorStream_AddTimerCommand("TthkPhantomDisplayViewer");
    int* pObjs = (int*)(pWorld + 0xB8);
    int nCount = pObjs[1];

    struct { char* m_pData; int m_nSize; unsigned m_nCapacity; } entries = { 0, 0, 0x80000000 };
    if (nCount < 0)
    {
        // negative count path destroys entries that were never constructed (inlined hkArray::setSize)
        for (int n = nCount * 0x80; n < 0; n += 0x80)
        {
            void** pEntry = (void**)(entries.m_pData + n);
            ((void (*)(void*, int))(*(void***)*pEntry)[0])(pEntry, 0);
        }
    }
    else if (nCount > 0)
    {
        entries.m_pData = 0;
        entries.m_nSize = 0;
        entries.m_nCapacity = 0x80000000;
        sub_8294EAC8(&entries, nCount, 0x80);
        entries.m_nSize = 0;
        char* pEntry = entries.m_pData;
        for (int n = nCount; n != 0; n--, pEntry += 0x80)
            if (pEntry)
                sub_829F36D8(pEntry);
    }
    entries.m_nSize = nCount;

    struct { char** m_pData; int m_nSize; unsigned m_nCapacity; } ptrs = { 0, 0, 0x80000000 };
    int nPtrCapacity = pObjs[1];
    if (nPtrCapacity > 0)
        sub_8294EAC8(&ptrs, nPtrCapacity < 0 ? 0 : nPtrCapacity, 4);
    ptrs.m_nSize = nPtrCapacity;

    for (int i = 0; i < pObjs[1]; i++)
    {
        float aAabb[8];
        for (int c = 0; c < 8; c++)
            aAabb[c] = g_fUnknown820ED650;
        void* pObj = ((void**)pObjs[0])[i];
        ((void (*)(void*, void*))(*(void***)pObj)[5])(pObj, aAabb);
        sub_829F36B8(entries.m_pData + i * 0x80, aAabb, aAabb + 4);
        ptrs.m_pData[i] = entries.m_pData + i * 0x80;
    }

    void* pHandler = *(void**)(pThis - 0x14);
    ((void (*)(void*, void*, int, int))(*(void***)pHandler)[9])(pHandler, &ptrs, g_nUnknown82D1C3CC, g_nUnknown82D1C3C8);

    if (!(ptrs.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, ptrs.m_pData, ptrs.m_nCapacity << 2, 0x14);
    for (int n = 0, i = entries.m_nSize; i > 0; i--, n += 0x80)
    {
        void** pEntry = (void**)(entries.m_pData + n);
        ((void (*)(void*, int))(*(void***)*pEntry)[0])(pEntry, 0);
    }
    if (!(entries.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, entries.m_pData, entries.m_nCapacity << 7, 0x14);

    for (int i = 0; i < *(int*)(pThis + 8); i++)
    {
        char* pPhantom = (*(char***)(pThis + 4))[i];
        void* pH = *(void**)(pThis - 0x14);
        ((void (*)(void*, int, char*, int))(*(void***)pH)[3])(pH, *(int*)(pPhantom + 0x1C), pPhantom + 0x14, g_nUnknown82D1C3C8);
    }
    hkMonitorStream_AddTimerCommand("Te");
}

// retail 82317448 (PROVISIONAL name; vtable 8204EA8C slot 3): if the argument's count at +8 is non-zero, calls virtual slot 2 then virtual slot 1 (with the argument).
void hkPhantomDisplayViewer_Slot3_82317448(char* pThis, char* pArg)
{
    if (*(int*)(pArg + 8) != 0)
    {
        typedef void (*tFn0)(void*);
        typedef void (*tFn1)(void*, void*);
        (*(tFn0**)pThis)[2](pThis);
        (*(tFn1**)pThis)[1](pThis, pArg);
    }
}

struct sViewerTemp829D4848 { char m[0x1A0]; };
extern "C" void gap_822979C8(void* p);
extern void sub_82297B80(void* p);

// retail 829D4950 (PROVISIONAL name; vtable 8204EA8C slot 19): calls slot 5 with a temporary.
void hkPhantomDisplayViewer_Slot19_829D4950(void* pThis, void* a, void* b)
{
    sViewerTemp829D4848 tmp;
    gap_822979C8(&tmp);
    (*(void (***)(void*, void*, void*, void*))pThis)[5](pThis, a, b, &tmp);
    sub_82297B80(&tmp);
}

// retail 829D4848 (PROVISIONAL name; slot 17): calls slot 3 with two temporaries.
void hkPhantomDisplayViewer_Slot17_829D4848(void* pThis, void* a, void* b)
{
    sViewerTemp829D4848 tmp1;
    gap_822979C8(&tmp1);
    sViewerTemp829D4848 tmp2;
    gap_822979C8(&tmp2);
    (*(void (***)(void*, void*, void*, void*, void*))pThis)[3](pThis, a, b, &tmp1, &tmp2);
    sub_82297B80(&tmp2);
    sub_82297B80(&tmp1);
}
