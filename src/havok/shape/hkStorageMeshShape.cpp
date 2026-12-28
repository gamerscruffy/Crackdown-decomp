// hkcollide/shape/storagemesh/hkStorageMeshShape.cpp (owner evidenced by the class-registration callback 8295D3E8,
// which constructs through 8295D1E0 and vtable 82047D34).
struct sFinishFlag_8295D1E0 { int m_finishing; };
struct sFinishFlag_82958850 { int m_finishing; };
extern void sub_82958850(void* pThis, sFinishFlag_82958850 flag); // retail 82958850: hkMeshShape finish constructor
extern void* g_vtbl_82047D34[];

__forceinline bool IsStride16(const char* p) { return *(const signed char*)p == 1; }

// retail 8295D1E0 (PROVISIONAL name): finish-loaded-object constructor; repoints each subpart at its storage arrays
__declspec(noinline) void* hkStorageMeshShape_FinishCtor_8295D1E0(void* pMem, sFinishFlag_8295D1E0 flag)
{
    char* pThis = (char*)pMem;
    sFinishFlag_82958850 base;
    base.m_finishing = flag.m_finishing;
    sub_82958850(pThis, base);
    *(void**)pThis = g_vtbl_82047D34;
    if (flag.m_finishing)
    {
        for (int i = 0; i < *(int*)(pThis + 0x28); i++)
        {
            char* pSub = *(char**)(pThis + 0x24) + i * 0x30;
            char** pStorage = (*(char****)(pThis + 0x40))[i];
            *(char**)(pSub + 0x0) = pStorage[0];
            *(char**)(pSub + 0xC) = IsStride16(pSub + 0x10) ? pStorage[3] : pStorage[6];
            *(char**)(pSub + 0x1C) = IsStride16(pSub + 0x11) ? pStorage[9] : pStorage[15];
            *(char**)(pSub + 0x24) = pStorage[12];
        }
    }
    return pThis;
}

class cThreadPool;
extern __declspec(thread) cThreadPool* t_pThreadPool; // TLS slot 1 (offset 4)
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern void PooledObjectDeletingDtor_8295D400(void* pObj, int nFlags);
extern void sub_8247EFC8(void* pThis); // retail 8247EFC8: base destructor

// retail 8295DB90 (PROVISIONAL name): destructor; frees the per-subpart storage
void hkStorageMeshShape_Dtor_8295DB90(char* pThis)
{
    *(void**)pThis = g_vtbl_82047D34;
    for (int i = 0; i < *(int*)(pThis + 0x44); i++)
    {
        void* pStorage = (*(void***)(pThis + 0x40))[i];
        if (pStorage)
            PooledObjectDeletingDtor_8295D400(pStorage, 1);
    }
    int nCap = *(int*)(pThis + 0x48);
    if (!(nCap & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x40), nCap << 2, 0x14);
    sub_8247EFC8(pThis);
}

extern const char Glob_82047CE4[]; // "StorageMesh"
extern const char Glob_82047CD8[]; // "Vertices"
extern const char Glob_82047CCC[]; // "Triangles"
extern const char Glob_82047CC0[]; // "MaterialIds"

typedef void (*PFN_SmArray)(void* pThis, const char* pName, int nFlag, void* pData, int nUsedBytes, int nCapBytes);

// retail 8295CF88 (PROVISIONAL name): reports the class name and the three owned arrays, then calls slot 5.
void hkStorageMeshShape_Accept_8295CF88(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047CE4, 1, pThis);
    unsigned int uCap = *(unsigned int*)(pThis + 0x18);
    if (!(uCap & 0x80000000))
        ((PFN_SmArray)(*(void***)pVisitor)[1])(pVisitor, Glob_82047CD8, 1, *(void**)(pThis + 0x10),
            *(int*)(pThis + 0x14) << 4, uCap << 4);
    uCap = *(unsigned int*)(pThis + 0x24);
    if (!(uCap & 0x80000000))
        ((PFN_SmArray)(*(void***)pVisitor)[1])(pVisitor, Glob_82047CCC, 1, *(void**)(pThis + 0x1C),
            *(int*)(pThis + 0x20) * 12, (uCap & 0x3FFFFFFF) * 12);
    uCap = *(unsigned int*)(pThis + 0x30);
    if (!(uCap & 0x80000000))
        ((PFN_SmArray)(*(void***)pVisitor)[1])(pVisitor, Glob_82047CC0, 1, *(void**)(pThis + 0x28),
            *(int*)(pThis + 0x2C), uCap & 0x3FFFFFFF);
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

extern char g_apTriangleShapeVtbl82097890[]; // retail 82097890

struct sSubpart82958390
{
    char* m_pVertexBase;
    int m_nVertexStride;
    int m_nUnknown08;
    char* m_pIndexBase;
    char m_eIndexType;
    char m_abPad[3];
    int m_nIndexStride;
    char m_abRest[0x30 - 0x18];
};

// retail 82958390: vtable 82047D34 slot 10 (PROVISIONAL name): builds the triangle child shape for a key.
void* hkStorageMeshShape_Slot10_82958390(const char* pThis, unsigned int nKey, void* pBuffer)
{
    unsigned int nBits = *(const unsigned int*)(pThis + 0x20);
    const sSubpart82958390* pPart = (const sSubpart82958390*)*(char* const*)(pThis + 0x24) + (nKey >> (32 - nBits));
    int nStride = pPart->m_nVertexStride;
    char* pBase = pPart->m_pVertexBase;
    const char* pIndices = pPart->m_pIndexBase + pPart->m_nIndexStride * (nKey & (0xFFFFFFFFu >> nBits));
    unsigned int i0, i1, i2;
    if (pPart->m_eIndexType == 1)
    {
        i0 = ((const unsigned short*)pIndices)[0];
        i1 = ((const unsigned short*)pIndices)[1];
        i2 = ((const unsigned short*)pIndices)[2];
    }
    else
    {
        i0 = ((const unsigned int*)pIndices)[0];
        i1 = ((const unsigned int*)pIndices)[1];
        i2 = ((const unsigned int*)pIndices)[2];
    }
    float fScaleX = *(const float*)(pThis + 0x10);
    float fScaleY = *(const float*)(pThis + 0x14);
    float fScaleZ = *(const float*)(pThis + 0x18);
    const float* pV0 = (const float*)(pBase + i0 * nStride);
    const float* pV1 = (const float*)(pBase + i1 * nStride);
    const float* pV2 = (const float*)(pBase + i2 * nStride);
    char* pShape = (char*)pBuffer;
    if (pShape)
    {
        *(int*)(pShape + 0xC) = *(const int*)(pThis + 0x30);
        *(unsigned short*)(pShape + 6) = 1;
        *(void**)pShape = g_apTriangleShapeVtbl82097890;
        *(int*)(pShape + 8) = 0;
    }
    float* pOut = (float*)(pShape + 0x10);
    pOut[0] = pV0[0] * fScaleX; pOut[1] = pV0[1] * fScaleY; pOut[2] = pV0[2] * fScaleZ; pOut[3] = 0.0f;
    pOut[4] = pV1[0] * fScaleX; pOut[5] = pV1[1] * fScaleY; pOut[6] = pV1[2] * fScaleZ; pOut[7] = 0.0f;
    pOut[8] = pV2[0] * fScaleX; pOut[9] = pV2[1] * fScaleY; pOut[10] = pV2[2] * fScaleZ; pOut[11] = 0.0f;
    return pShape;
}
