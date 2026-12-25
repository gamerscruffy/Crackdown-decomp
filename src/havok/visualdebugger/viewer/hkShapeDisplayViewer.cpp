// .\visualdebugger\viewer\hkShapeDisplayViewer.cpp (Havok 4.x), raw-offset style like the other havok files.
// An hkArray<T*> is {data, size, capacityAndFlags}; bit 31 of the capacity word means the storage is not owned.
// Object layout (primary base at +0, secondary bases at +8 / +0x20 / +0x28 / +0x2C): +0x18 display handler, +0x30 list of world entries
// {world, id list} (data/size/capacity at +0x30/+0x34/+0x38), +0x3C byte (option read from "ShapeDisplayViewerOptions").
#include <ppcintrinsics.h>
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool;                                  // TLS slot 1 (offset 4)
extern void sub_8294E030(void* pDst, int nValue, unsigned nSize);                      // retail 8294E030 (memset)
extern void sub_8294EAC8(void* pArray, int nCapacity, int nElemSize);                  // retail 8294EAC8 (hkArray reserve)
extern int sub_8294DFC8(const char* pA, const char* pB);                               // retail 8294DFC8 (strcmp)
extern void sub_82980978(void* pWorld, void* pListener);                               // retail 82980978 (hkWorld: remove entity listener)
extern void sub_82980A08(void* pWorld, void* pListener);                               // retail 82980A08 (hkWorld: remove post-simulation listener)
extern void sub_82988AD0(void* pBody, float fRadius, void* pOut);                      // retail 82988AD0 (builds the display transform for a body at the given radius)
extern void sub_829E6500(void* pThis);                                                 // retail 829E6500 (hkWorldViewerBase destructor body)
extern void sub_829E65C0(void* pThis, void* pContexts);                                // retail 829E65C0 (hkWorldViewerBase constructor)
extern void* PoolDeletingDtor_829E32E8(void* pThis, unsigned nFlags);                  // retail 829E32E8 (deleting destructor)
extern void* hkConvexRadiusViewer_WorldEntryDelete_829E21F0(char* pEntry, unsigned nFlags); // retail 829E21F0 (shared world-entry deleting destructor)
extern void hkConvexRadiusViewer_AddWorld_829E1D00(char* pThis, char* pWorld);         // retail 829E1D00 (folded with this viewer's AddWorld)
extern void Grow_8294EB50(void* pArray, int nElemSize);                                // retail 8294EB50 (hkArray reserve one more)
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag);        // retail 8294EF80 (hkOstream over a buffer)
extern void* sub_8294ED58(void* pStream, const char* pText);                           // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                               // retail 8294F000 (hkOstream destructor)
extern void** g_pUnknown82D1AF94;                                                      // retail 82D1AF94: the Havok error handler
extern void** g_pUnknown82D1AEE8;                                                      // retail 82D1AEE8: the Havok allocator (vslot 4 alloc(size, type))
extern void sub_82987C00(unsigned long long* pOut, char* pEntity, unsigned nKey);      // retail 82987C00 (hkEntity: remove property nKey, returns its value or 0)
extern void* sub_829F5080(void* pThis, void* pSource);                                 // retail 829F5080 (display geometry constructor from an existing geometry source)
extern void sub_829E6748(void* pBuilder);                                              // retail 829E6748
extern void sub_829E6758(void* pBuilder, void* pInit);                                 // retail 829E6758
extern void sub_829E7F08(void* pBuilder, void* pShape, void* pGeometries);             // retail 829E7F08: shape -> display geometries
extern char Vtbl_820E5958[];                                                           // retail 820E5958
extern int g_nUnknown82D1C3B8, g_nUnknown82D1C3BC;                                     // retail 82D1C3B8 / 82D1C3BC (display colours)
extern __declspec(thread) char* t_pMonitorStream;                                      // TLS slot 0 (r13+0): hkMonitorStream, cursor at +0xC, end at +0x10
extern unsigned long long* g_pUnknown82BA1BE8;                                         // retail 82BA1BE8 (pointer to the 64-bit value stamped into timer commands)
extern int g_nUnknown82D1C3B4;                                                         // retail 82D1C3B4: the viewer's type / display tag
extern float g_fUnknown820ED650, g_fUnknown820ED568;                                   // retail 820ED650 / 820ED568
extern float g_fUnknown82000A94, g_fUnknown82000A90, g_fUnknown82000B88, g_fUnknown82000E2C; // retail 82000A94 / 82000A90 / 82000B88 / 82000E2C
extern char Vtbl_8204FAD0[], Vtbl_8204FAB8[], Vtbl_8204FAB0[], Vtbl_8204FA9C[], Vtbl_8204FA90[]; // retail vtables of this viewer's bases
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
}

// retail 829E24B0 (PROVISIONAL name): the id a viewer shows an entity under: the value of its property 0x1134 (property list at
// +0x44/+0x48, 16-byte entries {key, ..., 64-bit value at +8}), else the entity's collidable (entity+0x14).
char* hkShapeDisplayViewer_GetEntityDisplayId_829E24B0(char* pEntity)
{
    int nCount = *(int*)(pEntity + 0x48);
    char* pProps = *(char**)(pEntity + 0x44);
    for (int i = 0; i < nCount; i++)
    {
        if (*(unsigned*)(pProps + i * 0x10) == 0x1134)
            return (char*)(unsigned)*(unsigned long long*)(pProps + i * 0x10 + 8);
    }
    return pEntity + 0x14;
}

// retail 829E2558 (PROVISIONAL name): for every body of every simulation island of pWorld (+0x38 list / +0x3C count, island entity
// list at +0x34/+0x38) asks the display handler (vslot 3) to update its display; a body whose radius ratio is not near the
// expected value gets a display transform rebuilt for fRadius, other bodies use their own transform (body+0x10).
void hkShapeDisplayViewer_UpdateDisplays_829E2558(void** pHandler, char* pWorld, float fRadius)
{
    if (fRadius < g_fUnknown82000A94)
        fRadius = *(float*)(pWorld + 0x10);
    for (int i = 0; i < *(int*)(pWorld + 0x3C); i++)
    {
        char* pIsland = (*(char***)(pWorld + 0x38))[i];
        for (int j = 0; j < *(int*)(pIsland + 0x38); j++)
        {
            char* pEntity = (*(char***)(pIsland + 0x34))[j];
            char* pId = hkShapeDisplayViewer_GetEntityDisplayId_829E24B0(pEntity);
            char* pBody = *(char**)(pEntity + 0x50);
            float fRatio = (fRadius - *(float*)(pBody + 0x5C)) * *(float*)(pBody + 0x6C);
            float fDiff = fRatio - g_fUnknown82000A90;
            if (fDiff < 0)
                fDiff = -fDiff;
            char* pTransform;
            float aTransform[16];
            if (fDiff < g_fUnknown820ED568 || fRatio > g_fUnknown82000B88)
                pTransform = pBody + 0x10;
            else
            {
                for (int k = 0; k < 16; k++)
                    aTransform[k] = g_fUnknown820ED650;
                sub_8294E030(aTransform, 0xFF, 0x30);
                sub_8294E030(aTransform + 12, 0xFF, 0x10);
                sub_82988AD0(pBody, fRadius, aTransform);
                pTransform = (char*)aTransform;
            }
            ((void (*)(void*, char*, char*, int))(*(void***)pHandler)[0xC / 4])(pHandler, pTransform, pId, g_nUnknown82D1C3B4);
        }
    }
}

// retail 829E2748 (PROVISIONAL name): post-simulation callback (base at +0x2C): timer "TthkShapeDisplayViewer"; when the option
// byte (this+0x10 = viewer +0x3C) is set, updates every display with the default radius (-1 -> the world's own).
void hkShapeDisplayViewer_PostSimulation_829E2748(char* pThis, char* pWorld)
{
    AddTimerCommand("TthkShapeDisplayViewer");
    if (*(signed char*)(pThis + 0x10) != 0)
        hkShapeDisplayViewer_UpdateDisplays_829E2558(*(void***)(pThis - 0x14), pWorld, g_fUnknown82000E2C);
    AddTimerCommand("Te");
}

// retail 829E2830 (PROVISIONAL name): updates the display of one entity (handler at this-0x14, vslot 3).
void hkShapeDisplayViewer_UpdateEntityDisplay_829E2830(char* pThis, char* pEntity)
{
    void** pHandler = *(void***)(pThis - 0x14);
    char* pId = hkShapeDisplayViewer_GetEntityDisplayId_829E24B0(pEntity);
    ((void (*)(void*, char*, char*, int))(*(void***)pHandler)[0xC / 4])(pHandler, *(char**)(pEntity + 0x50) + 0x10, pId, g_nUnknown82D1C3B4);
}

// retail 829E2880 (PROVISIONAL name): constructor: base constructor, vtables, empty world list, and the option byte (default 1)
// taken from the option object named "ShapeDisplayViewerOptions" when pOptions (an hkArray of option objects) holds one.
char* hkShapeDisplayViewer_Construct_829E2880(char* pThis, int* pOptions)
{
    sub_829E65C0(pThis, pOptions);
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x0) = Vtbl_8204FAD0;
    *(char**)(pThis + 0x8) = Vtbl_8204FAB8;
    *(char**)(pThis + 0x20) = Vtbl_8204FAB0;
    *(char**)(pThis + 0x28) = Vtbl_8204FA9C;
    *(char**)(pThis + 0x2C) = Vtbl_8204FA90;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(unsigned*)(pThis + 0x38) = 0x80000000;
    *(char*)(pThis + 0x3C) = 1;
    int nOptions = pOptions[1];
    for (int i = 0; i < nOptions; i++)
    {
        char* pOption = ((char**)pOptions[0])[i];
        const char* pName = ((const char* (*)(void*))(*(void***)pOption)[1])(pOption);
        if (sub_8294DFC8("ShapeDisplayViewerOptions", pName) == 0)
        {
            *(char*)(pThis + 0x3C) = *(char*)(((char**)pOptions[0])[i] + 0x40);
            break;
        }
    }
    return pThis;
}

// retail 829E2988 (PROVISIONAL name): hkProcess::getType.
int hkShapeDisplayViewer_GetType_829E2988()
{
    return g_nUnknown82D1C3B4;
}

// retail 829E2998 / 829E29A0 / 829E29A8: deleting-destructor thunks of the secondary bases at +8, +0x28 and +0x2C.
void* hkShapeDisplayViewer_DeletingDtorThunk_829E2998(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E32E8(pThis - 0x8, nFlags); }
void* hkShapeDisplayViewer_DeletingDtorThunk_829E29A0(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E32E8(pThis - 0x28, nFlags); }
void* hkShapeDisplayViewer_DeletingDtorThunk_829E29A8(char* pThis, unsigned nFlags) { return PoolDeletingDtor_829E32E8(pThis - 0x2C, nFlags); }

// retail 829E29B0 (PROVISIONAL name): entity listener (+0x28) entityRemoved: removes the entity's display from the handler at
// this-0x10 (vslot 4) and swap-removes its id from the id list of its world entry.
void hkShapeDisplayViewer_RemoveEntityDisplay_829E29B0(char* pThis, char* pEntity)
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

    char* pId = hkShapeDisplayViewer_GetEntityDisplayId_829E24B0(pEntity);
    void* pHandler = *(void**)(pThis - 0x10);
    ((void (*)(void*, char*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, pId, g_nUnknown82D1C3B4);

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

// retail 829E2AD0 (PROVISIONAL name): removes every display of the world entry nIndex from the handler at this+0x18 (vslot 4)
// and empties the entry's id list.
void hkShapeDisplayViewer_ClearWorldDisplays_829E2AD0(char* pThis, int nIndex)
{
    char* pEntry = (*(char***)(pThis + 0x30))[nIndex];
    for (int i = 0; i < *(int*)(pEntry + 8); i++)
    {
        void* pHandler = *(void**)(pThis + 0x18);
        ((void (*)(void*, void*, int))(*(void***)pHandler)[0x10 / 4])(pHandler, (*(void***)(pEntry + 4))[i], g_nUnknown82D1C3B4);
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

// retail 829E2C18 (PROVISIONAL name): init: adds every world of the context (context at this+0x1C: world array +0x5C, count +0x60)
// by calling AddWorld on the primary base. Retail shares this body with hkConvexRadiusViewer.
void hkShapeDisplayViewer_Init_829E2C18(char* pThis)
{
    char* pContext = *(char**)(pThis + 0x1C);
    if (pContext)
    {
        for (int i = 0; i < *(int*)(pContext + 0x60); i++)
        {
            hkConvexRadiusViewer_AddWorld_829E1D00(pThis - 0x8, (*(char***)(pContext + 0x5C))[i]);
            pContext = *(char**)(pThis + 0x1C);
        }
    }
}

// Looks up property nKey (16-byte entries {key, ..., 64-bit value at +8}, list at entity+0x44/+0x48).
static inline bool FindProperty(char* pEntity, unsigned nKey, unsigned long long* pValue)
{
    int nCount = *(int*)(pEntity + 0x48);
    char* pProps = *(char**)(pEntity + 0x44);
    for (int i = 0; i < nCount; i++)
    {
        if (*(unsigned*)(pProps + i * 0x10) == nKey)
        {
            *pValue = *(unsigned long long*)(pProps + i * 0x10 + 8);
            return true;
        }
    }
    *pValue = 0;
    return false;
}

// retail 829E2C80 (PROVISIONAL name): entity listener (+0x28) entityAdded: for an entity with a shape (and, when the viewer's
// fields at primary +0x10/+0x14 are both clear, without a non-zero property 0x1234) whose world is known, builds display geometry:
// from a geometry source stored in property 0x1131 (consumed) or else from the shape (empty ones are dropped with
// "Unable to build display geometry"). Registers the id with the world entry and the geometries with the handler at this-0x10
// (vslot 1), then sets the colour (property 0x1130, else by entity+0x91, vslot 2) and releases the temporary array.
void hkShapeDisplayViewer_AddEntityDisplay_829E2C80(char* pThis, char* pEntity)
{
    if (*(void**)(pEntity + 0x14) == 0)
        return;

    unsigned long long nValue;
    if (*(void**)(pThis - 0x18) == 0 && *(void**)(pThis - 0x14) == 0)
    {
        FindProperty(pEntity, 0x1234, &nValue);
        if ((unsigned)nValue != 0)
            return;
    }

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

    char* aLocal[8];
    struct { char** m_pData; int m_nSize; unsigned m_nCapacity; } geoms = { aLocal, 0, 0x80000008 };

    FindProperty(pEntity, 0x1131, &nValue);
    if ((unsigned)nValue != 0)
    {
        unsigned long long nRemoved;
        sub_82987C00(&nRemoved, pEntity, 0x1131);
        char* pGeom = ((char* (*)(void*, int, int))(*(void***)g_pUnknown82D1AEE8)[0x10 / 4])(g_pUnknown82D1AEE8, 0x60, 8);
        *(short*)(pGeom + 4) = 0x60;
        pGeom = (char*)sub_829F5080(pGeom, (void*)(unsigned)nValue);
        float* pMatrix = (float*)(pGeom + 0x10);
        for (int k = 0; k < 16; k++)
            pMatrix[k] = 0.0f;
        pMatrix[0] = g_fUnknown82000A90;
        pMatrix[5] = g_fUnknown82000A90;
        pMatrix[10] = g_fUnknown82000A90;
        geoms.m_pData[geoms.m_nSize++] = pGeom;
    }
    else
    {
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
                    g_pUnknown82D1AF94, 0, -1, aText, ".\\visualdebugger\\viewer\\hkShapeDisplayViewer.cpp", 0xC4);
                sub_8294F000(aStream);
                --geoms.m_nSize;
                geoms.m_pData[i] = geoms.m_pData[geoms.m_nSize];
            }
        }
        *(char**)aBuilder = Vtbl_820E5958;
    }

    if (geoms.m_nSize > 0)
    {
        char* pId = hkShapeDisplayViewer_GetEntityDisplayId_829E24B0(pEntity);
        void* pArray = pEntry + 4;
        if (*(int*)((char*)pArray + 4) == (int)(*(unsigned*)((char*)pArray + 8) & 0x3FFFFFFF))
            Grow_8294EB50(pArray, 4);
        (*(char***)pArray)[*(int*)((char*)pArray + 4)] = pId;
        ++*(int*)((char*)pArray + 4);

        void** pHandler = *(void***)(pThis - 0x10);
        ((void (*)(void*, void*, char*, char*, int))(*(void***)pHandler)[1])(
            pHandler, &geoms, *(char**)(pEntity + 0x50) + 0x10, pId, g_nUnknown82D1C3B4);

        FindProperty(pEntity, 0x1130, &nValue);
        int nColour = (int)(unsigned)nValue;
        if (nColour == 0)
            nColour = (*(signed char*)(pEntity + 0x91) != 0) ? g_nUnknown82D1C3BC : g_nUnknown82D1C3B8;
        ((void (*)(void*, int, char*, int))(*(void***)pHandler)[2])(pHandler, nColour, pId, g_nUnknown82D1C3B4);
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

// retail 829E3128 (PROVISIONAL name): removes world entry nIndex: unregisters the listeners from its world, removes its displays,
// deletes the entry and swap-removes it from the list at this+0x30.
void hkShapeDisplayViewer_RemoveWorldAt_829E3128(char* pThis, int nIndex)
{
    char* pListener = pThis ? pThis + 0x28 : 0;
    int* pList = (int*)(pThis + 0x30);
    sub_82980978(*(void**)(*(char***)pList)[nIndex], pListener);
    sub_82980A08(*(void**)(*(char***)pList)[nIndex], pThis + 0x2C);
    hkShapeDisplayViewer_ClearWorldDisplays_829E2AD0(pThis, nIndex);
    char* pEntry = (*(char***)pList)[nIndex];
    if (pEntry)
        hkConvexRadiusViewer_WorldEntryDelete_829E21F0(pEntry, 1);
    int nLast = pList[1] - 1;
    pList[1] = nLast;
    (*(char***)pList)[nIndex] = (*(char***)pList)[nLast];
}

// retail 829E31C0 (PROVISIONAL name): destructor body: installs the vtables, removes every world entry (last to first), frees the
// entry list and runs the base destructor.
void hkShapeDisplayViewer_Destroy_829E31C0(char* pThis)
{
    int nLast = *(int*)(pThis + 0x34) - 1;
    *(char**)(pThis + 0x8) = Vtbl_8204FAB8;
    *(char**)(pThis + 0x20) = Vtbl_8204FAB0;
    *(char**)(pThis + 0x28) = Vtbl_8204FA9C;
    *(char**)(pThis + 0x0) = Vtbl_8204FAD0;
    *(char**)(pThis + 0x2C) = Vtbl_8204FA90;
    for (int i = nLast; i >= 0; i--)
        hkShapeDisplayViewer_RemoveWorldAt_829E3128(pThis, i);
    unsigned nCapacity = *(unsigned*)(pThis + 0x38);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x30), nCapacity << 2, 0x14);
    *(char**)(pThis + 0x2C) = Vtbl_8204F798;
    *(char**)(pThis + 0x28) = Vtbl_82096FF0;
    sub_829E6500(pThis);
}

// retail 829E3298 (PROVISIONAL name): world-deleted callback of the base at +0x20: removes the entry of the given world, if any.
void hkShapeDisplayViewer_RemoveWorld_829E3298(char* pThis, void* pWorld)
{
    pThis -= 0x20;
    int nCount = *(int*)(pThis + 0x34);
    char** ppEntries = *(char***)(pThis + 0x30);
    for (int i = 0; i < nCount; i++)
    {
        if (**(void***)(ppEntries + i) == pWorld)
        {
            hkShapeDisplayViewer_RemoveWorldAt_829E3128(pThis, i);
            return;
        }
    }
}
