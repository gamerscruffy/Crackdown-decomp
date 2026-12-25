// .\visualdebugger\viewer\hkSweptTransformDisplayViewer.cpp (Havok 4.x), raw-offset style like the other havok files.
// An hkArray<T*> is {data, size, capacityAndFlags}; bit 31 of the capacity word means the storage is not owned.
// Object layout (primary base at +0, secondary bases at +8 / +0x20 / +0x28 / +0x2C): +0x18 display handler, +0x30 list of world entries
// {world, id list} (data/size/capacity at +0x30/+0x34/+0x38). Every entity is shown twice (ids entity+0x15 and entity+0x16).
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_8294E030(void* pDst, int nValue, unsigned nSize);                      // retail 8294E030 (memset)
extern void sub_8294EAC8(void* pArray, int nCapacity, int nElemSize);                  // retail 8294EAC8 (hkArray reserve)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void sub_82980978(void* pWorld, void* pListener);                               // retail 82980978 (hkWorld: remove entity listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void sub_82982198(void* pWorld, void* pListener);                               // retail 82982198 (hkWorld: add entity listener)
extern void sub_82982278(void* pWorld, void* pListener);                               // retail 82982278 (hkWorld: add post-simulation listener)
extern void sub_829A2148(float* pMatrix, const float* pQuaternion);                    // retail 829A2148 (rotation quaternion -> the three matrix rows)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (hkWorldViewerBase destructor body)
extern void* PoolDeletingDtor_829E1758(void* pThis, unsigned nFlags);                  // retail 829E1758 (deleting destructor)
extern void* hkConvexRadiusViewer_WorldEntryDelete_829E21F0(char* pEntry, unsigned nFlags); // retail 829E21F0 (shared world-entry deleting destructor)
extern void** g_pUnknown82D1AEE8;                                                      // retail 82D1AEE8: the Havok allocator (vslot 4 alloc(size, type))
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag);        // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                           // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                               // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                                      // retail 82D1AF94: the Havok error handler
extern void sub_829E6748(void* pBuilder);                                              // retail 829E6748
extern void sub_829E6758(void* pBuilder, void* pInit);                                 // retail 829E6758
extern void sub_829E7F08(void* pBuilder, void* pShape, void* pGeometries);             // retail 829E7F08: shape -> display geometries
extern char Vtbl_820E5958[];                                                           // retail 820E5958
extern int g_nUnknown82D1C3A0, g_nUnknown82D1C3A4;                                     // retail 82D1C3A0 / 82D1C3A4 (display colours)
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0 (r13+0): hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8 (pointer to the 64-bit value stamped into timer commands)
extern int g_nUnknown82D1C39C;                                                         // retail 82D1C39C: the viewer's type / display tag
extern float g_fUnknown820ED650;                                                       // retail 820ED650
extern char Vtbl_8204F928[], Vtbl_8204F910[], Vtbl_8204F908[], Vtbl_8204F8F4[], Vtbl_8204F8E8[]; // retail vtables of this viewer's bases
extern char Vtbl_8204F798[], Vtbl_82096FF0[];                                          // retail 8204F798 / 82096FF0 (base-class vtables)

namespace
{
inline void AddTimerCommand(const char* pName)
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

// Shows one end of the swept transform: the rotation matrix comes from the quaternion at pState+nQuat, the translation row is
// the position at pState+nPos minus the rotated centre of mass (pState+0x40); handler vslot 3 updates the display nId.
inline void BuildSweptMatrix(float* aMatrix, char* pState, int nQuat, int nPos)
{
    for (int k = 0; k < 16; k++)
        aMatrix[k] = g_fUnknown820ED650;
    sub_8294E030(aMatrix, 0xFF, 0x30);
    sub_8294E030(aMatrix + 12, 0xFF, 0x10);
    sub_829A2148(aMatrix, (const float*)(pState + nQuat));
    const float* pCentre = (const float*)(pState + 0x40);
    const float* pPos = (const float*)(pState + nPos);
    for (int k = 0; k < 4; k++)
        aMatrix[12 + k] = pPos[k] - (aMatrix[k] * pCentre[0] + aMatrix[4 + k] * pCentre[1] + aMatrix[8 + k] * pCentre[2]);
}

inline void UpdateSweptDisplay(void** pHandler, char* pEntity, char* pState, int nQuat, int nPos, int nId)
{
    float aMatrix[16];
    BuildSweptMatrix(aMatrix, pState, nQuat, nPos);
    ((void (*)(void*, float*, char*, int))(*(void***)pHandler)[0xC / 4])(pHandler, aMatrix, pEntity + nId, g_nUnknown82D1C39C);
}

// Registers one swept display (geometry list pGeoms, id pEntity+nId) with the world entry's id list and the handler (vslot 1 add, vslot 2 colour).
inline void AddSweptDisplay(char* pEntry, void** pHandler, void* pGeoms, char* pEntity, char* pState, int nQuat, int nPos, int nId, int nColour)
{
    char* pId = pEntity + nId;
    int* pList = (int*)(pEntry + 4);
    if (pList[1] == (int)((unsigned)pList[2] & 0x3FFFFFFF))
        Grow_8294EB50(pList, 4);
    ((char**)pList[0])[pList[1]] = pId;
    ++pList[1];
    float aMatrix[16];
    BuildSweptMatrix(aMatrix, pState, nQuat, nPos);
    ((void (*)(void*, void*, float*, char*, int))(*(void***)pHandler)[1])(pHandler, pGeoms, aMatrix, pId, g_nUnknown82D1C39C);
    ((void (*)(void*, int, char*, int))(*(void***)pHandler)[2])(pHandler, nColour, pId, g_nUnknown82D1C39C);
}

inline void UpdateEntity(void** pHandler, char* pEntity)
{
    char* pState = *(char**)(pEntity + 0x50) + 0x50;
    UpdateSweptDisplay(pHandler, pEntity, pState, 0x20, 0x00, 0x15);
    UpdateSweptDisplay(pHandler, pEntity, pState, 0x30, 0x10, 0x16);
}
}

// retail 829E05A8 (PROVISIONAL name): post-simulation callback (base at +0x2C): timer "TthkSweptTransformDisplayViewer"; updates
// both swept-transform displays of every entity of every simulation island of pWorld (+0x38 list / +0x3C count, entity list at
// +0x34/+0x38) through the handler at this-0x14.
void hkSweptTransformDisplayViewer_PostSimulation_829E05A8(char* pThis, char* pWorld)
{
    AddTimerCommand("TthkSweptTransformDisplayViewer");
    for (int i = 0; i < *(int*)(pWorld + 0x3C); i++)
    {
        char* pIsland = (*(char***)(pWorld + 0x38))[i];
        for (int j = 0; j < *(int*)(pIsland + 0x38); j++)
            UpdateEntity(*(void***)(pThis - 0x14), (*(char***)(pIsland + 0x34))[j]);
    }
    AddTimerCommand("Te");
}

// retail 829E08C0 (PROVISIONAL name): updates both swept-transform displays of one entity (handler at this-0x14).
void hkSweptTransformDisplayViewer_UpdateEntityDisplay_829E08C0(char* pThis, char* pEntity)
{
    UpdateEntity(*(void***)(pThis - 0x14), pEntity);
}

// retail 829E0B50 (PROVISIONAL name): hkProcess::getType.
int hkSweptTransformDisplayViewer_GetType_829E0B50()
{
    return g_nUnknown82D1C39C;
}

// retail 829E0B60 / 829E0B68 / 829E0B70: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkSweptTransformDisplayViewer_DeletingDtorThunk_829E0B60(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E1758(pThis - 0x8, nFlags); }
void* hkSweptTransformDisplayViewer_DeletingDtorThunk_829E0B68(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E1758(pThis - 0x28, nFlags); }
void* hkSweptTransformDisplayViewer_DeletingDtorThunk_829E0B70(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E1758(pThis - 0x2C, nFlags); }

// retail 829E0B78 (PROVISIONAL name): entity listener (+0x28) entityRemoved: removes both displays of the entity (ids entity+0x15
// and entity+0x16) from the handler at this-0x10 (vslot 4) and swap-removes the ids from the id list of its world entry.
void hkSweptTransformDisplayViewer_RemoveEntityDisplay_829E0B78(char* pThis, char* pEntity)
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

    int* pArray = (int*)(pEntry + 4); // {data, size, capacityAndFlags}
    for (int n = 0x15; n <= 0x16; n++)
    {
        char* pId = pEntity + n;
        void* pHandler = *(void**)(pThis - 0x10);
        ((void (*)(void*, char*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, pId, g_nUnknown82D1C39C);

        int nIds = pArray[1];
        char** ppIds = (char**)pArray[0];
        int nIndex = 0;
        for (; nIndex < nIds; nIndex++)
        {
            if (ppIds[nIndex] == pId)
                break;
        }
        if (nIndex < nIds)
        {
            pArray[1] = nIds - 1;
            ppIds[nIndex] = ppIds[nIds - 1];
        }
    }
}

// retail 829E0CF0 (PROVISIONAL name): removes every display of the world entry nIndex from the handler at this+0x18 (vslot 4)
// and empties the entry's id list.
void hkSweptTransformDisplayViewer_ClearWorldDisplays_829E0CF0(char* pThis, int nIndex)
{
    char* pEntry = (*(char***)(pThis + 0x30))[nIndex];
    for (int i = 0; i < *(int*)(pEntry + 8); i++)
    {
        void* pHandler = *(void**)(pThis + 0x18);
        ((void (*)(void*, void*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, (*(void***)(pEntry + 4))[i], g_nUnknown82D1C39C);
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

// retail 829E0E38 (PROVISIONAL name): adds a world to the viewer: registers the entity listener (+0x28) and post-simulation
// listener (+0x2C), appends a new entry {world, id list} to the list at this+0x30 and reports every entity of the world to
// entityAdded (listener vslot 1).
void hkSweptTransformDisplayViewer_AddWorld_829E0E38(char* pThis, char* pWorld)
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
    // ORIGINAL BUG: the list at world+0x30 is dereferenced without a null check here (the sibling viewers check it).
    char* pInner = *(char**)(pWorld + 0x30) + 0x34;
    for (int j = 0; j < *(int*)(pInner + 4); j++)
        ((void (*)(void*, void*))(*(void***)pListener)[1])(pListener, (*(void***)pInner)[j]);
}

// retail 829E1060 (PROVISIONAL name): entity listener (+0x28) entityAdded: for an entity with a shape and a known world builds the
// display geometry from the shape (empty ones are dropped with "Unable to build display geometry from hkShape geometry data") and,
// when entity+0x91 is clear, registers the two swept displays (ids entity+0x15 / +0x16, colours C3A4 / C3A0) with the handler at this-0x10.
void hkSweptTransformDisplayViewer_AddEntityDisplay_829E1060(char* pThis, char* pEntity)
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

    char aBuilderInit[0x10];
    char aBuilder[0x10];
    sub_829E6748(aBuilderInit);
    sub_829E6758(aBuilder, aBuilderInit);
    sub_829E7F08(aBuilder, *(void**)(pEntity + 0x14), &geoms);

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
                g_pUnknown82D1AF94, 0, -1, aText, ".\\visualdebugger\\viewer\\hkSweptTransformDisplayViewer.cpp", 0xA8);
            sub_8294F000(aStream);
            --geoms.m_nSize;
            geoms.m_pData[i] = geoms.m_pData[geoms.m_nSize];
        }
    }
    *(char**)aBuilder = Vtbl_820E5958;

    if (geoms.m_nSize > 0 && *(signed char*)(pEntity + 0x91) == 0)
    {
        void** pHandler = *(void***)(pThis - 0x10);
        char* pState = *(char**)(pEntity + 0x50) + 0x50;
        AddSweptDisplay(pEntry, pHandler, &geoms, pEntity, pState, 0x20, 0x00, 0x15, g_nUnknown82D1C3A4);
        AddSweptDisplay(pEntry, pHandler, &geoms, pEntity, pState, 0x30, 0x10, 0x16, g_nUnknown82D1C3A0);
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

// retail 829E1528 (PROVISIONAL name): init: adds every world of the context (context at this+0x1C: world array +0x5C, count +0x60)
// by calling AddWorld on the primary base.
void hkSweptTransformDisplayViewer_Init_829E1528(char* pThis)
{
    char* pContext = *(char**)(pThis + 0x1C);
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            hkSweptTransformDisplayViewer_AddWorld_829E0E38(pThis - 0x8, (*(char***)(pContext + 0x5C))[i]);
            pContext = *(char**)(pThis + 0x1C);
        }
    }
}

// retail 829E1590 (PROVISIONAL name): thunk of the base at +0x20 to AddWorld.
void hkSweptTransformDisplayViewer_AddWorldThunk_829E1590(char* pThis, char* pWorld)
{
    hkSweptTransformDisplayViewer_AddWorld_829E0E38(pThis - 0x20, pWorld);
}

// retail 829E1598 (PROVISIONAL name): removes world entry nIndex: unregisters the listeners from its world, removes its displays,
// deletes the entry and swap-removes it from the list at this+0x30.
void hkSweptTransformDisplayViewer_RemoveWorldAt_829E1598(char* pThis, int nIndex)
{
    char* pListener = pThis ? pThis + 0x28 : 0;
    int* pList = (int*)(pThis + 0x30);
    sub_82980978(*(void**)(*(char***)pList)[nIndex], pListener);
    sub_82980A08(*(void**)(*(char***)pList)[nIndex], pThis + 0x2C);
    hkSweptTransformDisplayViewer_ClearWorldDisplays_829E0CF0(pThis, nIndex);
    char* pEntry = (*(char***)pList)[nIndex];
    if (pEntry)
        hkConvexRadiusViewer_WorldEntryDelete_829E21F0(pEntry, 1);
    int nLast = pList[1] - 1;
    pList[1] = nLast;
    (*(char***)pList)[nIndex] = (*(char***)pList)[nLast];
}

// retail 829E1630 (PROVISIONAL name): destructor body: installs the vtables, removes every world entry (last to first), frees the
// entry list and runs the base destructor.
void hkSweptTransformDisplayViewer_Destroy_829E1630(char* pThis)
{
    int nLast = *(int*)(pThis + 0x34) - 1;
    *(char**)(pThis + 0x8) = Vtbl_8204F910;
    *(char**)(pThis + 0x20) = Vtbl_8204F908;
    *(char**)(pThis + 0x28) = Vtbl_8204F8F4;
    *(char**)(pThis + 0x0) = Vtbl_8204F928;
    *(char**)(pThis + 0x2C) = Vtbl_8204F8E8;
    for (int i = nLast; i >= 0; i--)
        hkSweptTransformDisplayViewer_RemoveWorldAt_829E1598(pThis, i);
    unsigned nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    sub_829E6500(pThis);
}

// retail 829E1708 (PROVISIONAL name): world-deleted callback of the base at +0x20: removes the entry of the given world, if any.
void hkSweptTransformDisplayViewer_RemoveWorld_829E1708(char* pThis, void* pWorld)
{
    pThis -= 0x20;
    int nCount = *(int*)(pThis + 0x34);
    char** ppEntries = *(char***)(pThis + 0x30);
    for (int i = 0; i < nCount; i++)
    {
        if (**(void***)(ppEntries + i) == pWorld)
        {
            hkSweptTransformDisplayViewer_RemoveWorldAt_829E1598(pThis, i);
            return;
        }
    }
}
