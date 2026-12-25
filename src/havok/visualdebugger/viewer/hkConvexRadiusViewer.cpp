// .\visualdebugger\viewer\hkConvexRadiusViewer.cpp (Havok 4.x), raw-offset style like the other havok files.
// An hkArray<T*> is {data, size, capacityAndFlags}; bit 31 of the capacity word means the storage is not owned.
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag);        // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                           // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                               // retail 8294F000 (hkOstream destructor)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void** g_pUnknown82D1AF94;                                                      // retail 82D1AF94: the Havok error handler
extern void sub_829E8018(void* pBuilder);                                              // retail 829E8018
extern void sub_829E8028(void* pBuilder, void* pInit);                                 // retail 829E8028
extern void sub_829E9398(void* pBuilder, void* pShape, void* pGeometries);             // retail 829E9398: shape -> display geometries
extern char Vtbl_820E5958[];                                                           // retail 820E5958
extern int g_nUnknown82D1C3A8, g_nUnknown82D1C3AC, g_nUnknown82D1C3B0;                 // retail 82D1C3A8/AC/B0 (display ids / colours)

static const char s_szHkConvexRadiusViewerFile[] = ".\\visualdebugger\\viewer\\hkConvexRadiusViewer.cpp";

extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0 (r13+0): hkMonitorStream, cursor at +0xC, end at +0x10
extern void sub_8294E030(void* pDst, int nValue, unsigned nSize);                      // retail 8294E030 (memset)
extern void sub_82988AD0(void* pBody, float fRadius, void* pOut);                      // retail 82988AD0 (builds the display transform for a body at the given radius)
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8 (pointer to the 64-bit value stamped into timer commands)
extern float g_fUnknown820ED650;                                                       // retail 820ED650
extern void** g_pUnknown82D1AEE8;                                                      // retail 82D1AEE8: the Havok allocator (vslot 4 alloc(size, type), vslot 5 free(ptr, size, type))
extern void sub_8294EAC8(void* pArray, int nCapacity, int nElemSize);                  // retail 8294EAC8 (hkArray reserve)
extern void sub_82982198(void* pWorld, void* pListener);                               // retail 82982198 (hkWorld: add entity listener)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern void sub_82980978(void* pWorld, void* pListener);                               // retail 82980978 (hkWorld: remove entity listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (hkWorldViewerBase destructor body)
extern void* PoolDeletingDtor_829E2448(void* pThis, unsigned nFlags);                  // retail 829E2448 (deleting destructor)
extern char Vtbl_8204FA14[], Vtbl_8204F9FC[], Vtbl_8204F9F4[], Vtbl_8204F9E0[], Vtbl_8204F9D4[]; // retail vtables of the six bases
extern char Vtbl_8204F798[], Vtbl_82096FF0[];                                          // retail 8204F798 / 82096FF0 (base-class vtables the destructor leaves behind)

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

// retail 829E17C0 (PROVISIONAL name): asks the display handler at this-0x14 (vslot 3) to update the display of the entity's body.
void hkConvexRadiusViewer_UpdateEntityDisplay_829E17C0(char* pThis, char* pEntity)
{
    void* pHandler = *(void**)(pThis - 0x14);
    ((void (*)(void*, char*, char*, int))(*(void***)pHandler)[0xC / 4])(pHandler, *(char**)(pEntity + 0x50) + 0x10, pEntity + 0x17, g_nUnknown82D1C3A8);
}

// retail 829E17E8 (PROVISIONAL name): timer "TthkConvexRadiusViewer" (monitor-stream commands bracket the body; the end command
// name is the string at retail 82089B7C); for every body in every collidable list of the world pWorld (+0x38 array / +0x3C count,
// each holding a body array at +0x34/+0x38) asks the display handler at this-0x14 (vslot 3) to update the display of body+0x17.
void hkConvexRadiusViewer_UpdateDisplays_829E17E8(char* pThis, char* pWorld)
{
    hkMonitorStream_AddTimerCommand("TthkConvexRadiusViewer");
    float fRadius = *(float*)(pWorld + 0x10);
    for (int i = 0; i < *(int*)(pWorld + 0x3C); i++)
    {
        char* pList = (*(char***)(pWorld + 0x38))[i];
        for (int j = 0; j < *(int*)(pList + 0x38); j++)
        {
            char* pEntity = (*(char***)(pList + 0x34))[j];
            char* pBody = *(char**)(pEntity + 0x50);
            float aTransform[16];
            char* pOut;
            if (fRadius == *(float*)(pBody + 0x5C))
                pOut = pBody + 0x10;
            else
            {
                for (int k = 0; k < 16; k++)
                    aTransform[k] = g_fUnknown820ED650;
                sub_8294E030(aTransform, 0xFF, 0x30);
                sub_8294E030(aTransform + 12, 0xFF, 0x10);
                sub_82988AD0(pBody, fRadius, aTransform);
                pOut = (char*)aTransform;
            }
            void* pHandler = *(void**)(pThis - 0x14);
            ((void (*)(void*, char*, char*, int))(*(void***)pHandler)[0xC / 4])(pHandler, pOut, pEntity + 0x17, g_nUnknown82D1C3A8);
        }
    }
    hkMonitorStream_AddTimerCommand("Te");
}

// retail 829E1A80 (PROVISIONAL name): hkProcess::getType, the viewer's type id.
int hkConvexRadiusViewer_GetType_829E1A80()
{
    return g_nUnknown82D1C3A8;
}

// retail 829E1A90 / 829E1A98 / 829E1AA0: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkConvexRadiusViewer_DeletingDtorThunk_829E1A90(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E2448(pThis - 0x8, nFlags); }
void* hkConvexRadiusViewer_DeletingDtorThunk_829E1A98(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E2448(pThis - 0x28, nFlags); }
void* hkConvexRadiusViewer_DeletingDtorThunk_829E1AA0(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E2448(pThis - 0x2C, nFlags); }

// retail 829E1AA8 (PROVISIONAL name): entity listener (+0x28) entityRemoved: for an entity with a shape whose world is known,
// removes its display from the handler at this-0x10 (vslot 4) and swap-removes its id from the world entry's id list.
void hkConvexRadiusViewer_RemoveEntityDisplay_829E1AA8(char* pThis, char* pEntity)
{
    if (*(void**)(pEntity + 0x14) == 0)
        return;

    int nFound = -1;
    int nCount = *(int*)(pThis + 0xC);
    char** ppEntries = *(char***)(pThis + 8);
    for (int i = 0; i < nCount; i++)
    {
        if (**(int**)(ppEntries + i) == *(int*)(pEntity + 8))
        {
            nFound = i;
            break;
        }
    }
    if (nFound < 0)
        return;
    char* pEntry = ppEntries[nFound];

    char* pId = pEntity + 0x17;
    void* pHandler = *(void**)(pThis - 0x10);
    ((void (*)(void*, char*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, pId, g_nUnknown82D1C3A8);

    int* pArray = (int*)(pEntry + 4); // {data, size, capacityAndFlags}
    int nIds = pArray[1];
    char** ppIds = (char**)pArray[0];
    int nIndex = 0;
    for (; nIndex < nIds; nIndex++)
    {
        if (ppIds[nIndex] == pId)
            break;
    }
    if (nIndex >= nIds)
        return;
    pArray[1] = nIds - 1;
    ppIds[nIndex] = ppIds[nIds - 1];
}

// retail 829E1BB8 (PROVISIONAL name): removes every display of the world entry nIndex (this+0x30 list) from the handler at this+0x18
// (vslot 4) and empties the entry's id list.
void hkConvexRadiusViewer_ClearWorldDisplays_829E1BB8(char* pThis, int nIndex)
{
    char* pEntry = (*(char***)(pThis + 0x30))[nIndex];
    for (int i = 0; i < *(int*)(pEntry + 8); i++)
    {
        void* pHandler = *(void**)(pThis + 0x18);
        ((void (*)(void*, void*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, (*(void***)(pEntry + 4))[i], g_nUnknown82D1C3A8);
    }
    unsigned* pArray = (unsigned*)(pEntry + 4); // hkArray::setSize(0)
    int nCapacity = (int)(pArray[2] & 0x3FFFFFFF);
    if (0 > nCapacity)
    {
        int nNew = nCapacity * 2;
        if (nNew <= 0)
            nNew = 0;
        sub_8294EAC8(pArray, nNew, 4);
    }
    pArray[1] = 0;
}

// retail 829E1D00 (PROVISIONAL name): adds a world to the viewer: registers the entity listener (+0x28) and post-simulation
// listener (+0x2C) with it, appends a new entry {world, id list} to the list at this+0x30 and reports every entity of the world
// to entityAdded (listener vslot 1). Retail folds the identical bodies of the other world viewers into this one (hkShapeDisplayViewer).
void hkConvexRadiusViewer_AddWorld_829E1D00(char* pThis, char* pWorld)
{
    sub_82982198(pWorld, pThis ? pThis + 0x28 : 0);
    sub_82982278(pWorld, pThis ? pThis + 0x2C : 0);

    char* pEntry = ((char* (*)(void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x10 / 4])(g_pUnknown82D1AEE8, 0x10, 0x32);
    if (pEntry)
    {
        *(int*)(pEntry + 4) = 0;
        *(int*)(pEntry + 8) = 0;
        *(unsigned*)(pEntry + 0xC) = 0x80000000;
    }
    *(char**)pEntry = pWorld;

    void* pArray = pThis + 0x30;
    if (*(int*)((char*)pArray + 4) == (int)(*(unsigned*)((char*)pArray + 8) & 0x3FFFFFFF))
        Grow_8294EB50(pArray, 4);
    (*(char***)pArray)[*(int*)((char*)pArray + 4)] = pEntry;
    ++*(int*)((char*)pArray + 4);

    char* pListener = pThis + 0x28;
    int* pLists[2] = { (int*)(pWorld + 0x38), (int*)(pWorld + 0x44) };
    for (int k = 0; k < 2; k++)
    {
        int* pOuter = pLists[k];
        for (int i = 0; i < pOuter[1]; i++)
        {
            char* pInner = ((char**)pOuter[0])[i] + 0x34;
            for (int j = 0; j < *(int*)(pInner + 4); j++)
                ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, (*(void***)pInner)[j]);
        }
    }
    char* pExtra = *(char**)(pWorld + 0x30);
    if (pExtra)
    {
        char* pInner = pExtra + 0x34;
        for (int j = 0; j < *(int*)(pInner + 4); j++)
            ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, (*(void***)pInner)[j]);
    }
}

// retail 829E1F30 (PROVISIONAL name): for an entity that has a shape and whose owner (compared by first word of the
// viewer's list entries at +8/+0xC) is known, builds the display geometries of its shape, drops the ones that came out
// empty (reporting "Unable to build display geometry"), registers them with the display handler at this-0x10 and
// releases the temporary array.
void hkConvexRadiusViewer_AddEntityDisplay_829E1F30(char* pThis, char* pEntity)
{
    if (*(void**)(pEntity + 0x14) == 0)
        return;

    int nFound = -1;
    int nCount = *(int*)(pThis + 0xC);
    char** ppEntries = *(char***)(pThis + 8);
    for (int i = 0; i < nCount; i++)
    {
        if (**(int**)(ppEntries + i) == *(int*)(pEntity + 8))
        {
            nFound = i;
            break;
        }
    }
    if (nFound < 0)
        return;
    char* pEntry = ppEntries[nFound];

    struct { char** m_pData; int m_nSize; unsigned m_nCapacity; } geoms = { 0, 0, 0x80000000 };
    char aBuilderInit[0x1C];
    char aBuilder[0x10];
    sub_829E8018(aBuilderInit);
    sub_829E8028(aBuilder, aBuilderInit);
    sub_829E9398(aBuilder, *(void**)(pEntity + 0x14), &geoms);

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
                g_pUnknown82D1AF94, 0, -1, aText, s_szHkConvexRadiusViewerFile, 0xA6);
            sub_8294F000(aStream);
            --geoms.m_nSize;
            geoms.m_pData[i] = geoms.m_pData[geoms.m_nSize];
        }
    }
    *(char**)aBuilder = Vtbl_820E5958;

    if (geoms.m_nSize > 0)
    {
        // ORIGINAL BUG?: the id stored in the entry list and passed to the handler is entity+0x17, not entity+0x14.
        char* pId = pEntity + 0x17;
        void* pArray = pEntry + 4;
        if (*(int*)((char*)pArray + 4) == (int)(*(unsigned*)((char*)pArray + 8) & 0x3FFFFFFF))
            Grow_8294EB50(pArray, 4);
        (*(char***)pArray)[*(int*)((char*)pArray + 4)] = pId;
        ++*(int*)((char*)pArray + 4);

        void** pHandler = *(void***)(pThis - 0x10);
        ((void (*)(void*, void*, char*, char*, int))(*(void***)pHandler)[1])(
            pHandler, &geoms, *(char**)(pEntity + 0x50) + 0x10, pId, g_nUnknown82D1C3A8);
        int nColour = (*(signed char*)(pEntity + 0x91) != 0) ? g_nUnknown82D1C3B0 : g_nUnknown82D1C3AC;
        ((void (*)(void*, int, char*, int))(*(void***)pHandler)[2])(pHandler, nColour, pId, g_nUnknown82D1C3A8);
    }

    for (int i = 0; i < geoms.m_nSize; i++)
    {
        void* pGeom = geoms.m_pData[i];
        if (pGeom)
            ((void (*)(void*, int))(*(void***)pGeom)[0])(pGeom, 1);
    }
    if (!(geoms.m_nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, geoms.m_pData, geoms.m_nCapacity << 2, 0x14);
}

// retail 829E21F0 (PROVISIONAL name): scalar deleting destructor of a world entry {world, id list}.
void* hkConvexRadiusViewer_WorldEntryDelete_829E21F0(char* pThis, unsigned nFlags)
{
    unsigned nCapacity = *(unsigned*)(pThis + 0xC);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 4), nCapacity << 2, 0x14);
    if (nFlags & 1)
        ((void (*)(void*, void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x14 / 4])(g_pUnknown82D1AEE8, pThis, 0x10, 0x32);
    return pThis;
}

// retail 829E2280 (PROVISIONAL name): thunk of the base at +0x20 to AddWorld.
void hkConvexRadiusViewer_AddWorldThunk_829E2280(char* pThis, char* pWorld)
{
    hkConvexRadiusViewer_AddWorld_829E1D00(pThis - 0x20, pWorld);
}

// retail 829E2288 (PROVISIONAL name): removes world entry nIndex: unregisters the listeners from its world, removes its displays,
// deletes the entry and swap-removes it from the list at this+0x30.
void hkConvexRadiusViewer_RemoveWorldAt_829E2288(char* pThis, int nIndex)
{
    char* pListener = pThis ? pThis + 0x28 : 0;
    int* pList = (int*)(pThis + 0x30);
    sub_82980978(*(void**)(*(char***)pList)[nIndex], pListener);
    sub_82980A08(*(void**)(*(char***)pList)[nIndex], pThis + 0x2C);
    hkConvexRadiusViewer_ClearWorldDisplays_829E1BB8(pThis, nIndex);
    char* pEntry = (*(char***)pList)[nIndex];
    if (pEntry)
        hkConvexRadiusViewer_WorldEntryDelete_829E21F0(pEntry, 1);
    int nLast = pList[1] - 1;
    pList[1] = nLast;
    (*(char***)pList)[nIndex] = (*(char***)pList)[nLast];
}

// retail 829E2320 (PROVISIONAL name): destructor body: installs the vtables, removes every world entry (last to first), frees the
// entry list and runs the base destructor.
void hkConvexRadiusViewer_Destroy_829E2320(char* pThis)
{
    int nLast = *(int*)(pThis + 0x34) - 1;
    *(char**)(pThis + 0x8) = Vtbl_8204F9FC;
    *(char**)(pThis + 0x20) = Vtbl_8204F9F4;
    *(char**)(pThis + 0x28) = Vtbl_8204F9E0;
    *(char**)(pThis + 0x0) = Vtbl_8204FA14;
    *(char**)(pThis + 0x2C) = Vtbl_8204F9D4;
    for (int i = nLast; i >= 0; i--)
        hkConvexRadiusViewer_RemoveWorldAt_829E2288(pThis, i);
    unsigned nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    sub_829E6500(pThis);
}

// retail 829E23F8 (PROVISIONAL name): world-deleted callback of the base at +0x20: removes the entry of the given world, if any.
void hkConvexRadiusViewer_RemoveWorld_829E23F8(char* pThis, void* pWorld)
{
    pThis -= 0x20;
    int nCount = *(int*)(pThis + 0x34);
    char** ppEntries = *(char***)(pThis + 0x30);
    for (int i = 0; i < nCount; i++)
    {
        if (**(void***)(ppEntries + i) == pWorld)
        {
            hkConvexRadiusViewer_RemoveWorldAt_829E2288(pThis, i);
            return;
        }
    }
}
