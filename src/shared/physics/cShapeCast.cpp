// cShapeCast.cpp - z:\rtw\depts\prog\libraries\shared\physics\cShapeCast.cpp
// Wrappers that build a temporary shape object (float arg) and forward to the cast routines.

#include <math.h>
extern int* g_pAllocator_82D1AEE8;
extern int* sub_82956410(float fRadius);
extern int sub_82496830(int a, int b, int c, int d, int e, int f, int* pShape);
extern int sub_82496AA8(int a, int b, int c, int d, int e, int f, int* pShape, int g);

// PROVISIONAL name
int ShapeCast_824966B8(int a, int b, int unused, int c, int d, int e, int f, float fRadius)
{
    // allocator vtable slot 4 (alloc size 0x10, tag 0x24); block is only tagged, not used further
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x10, 0x24);
    *(short*)(pBlock + 4) = 0x10;
    int* pShape = sub_82956410(fRadius);
    int nResult = sub_82496830(a, b, c, d, e, f, pShape);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

// PROVISIONAL name
int ShapeCast_82496770(int a, int b, int unused, int c, int d, int e, int f, int g, float fRadius)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x10, 0x24);
    *(short*)(pBlock + 4) = 0x10;
    int* pShape = sub_82956410(fRadius);
    int nResult = sub_82496AA8(a, b, c, d, e, f, pShape, g);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

// ---- swept shape casts (retail 82496830 / 82496AA8 / 82496D68). Each builds a temporary 0x130-byte physics body from the
// shape, registers it with the universe (82DE3EEC), casts it from one point to another through virtual slot 0xC (+0x30) and
// tears it down again. The cast helper object at 82DE3EE8 carries the owner (+0xA4), mask (+0x9C) and body (+0xA0).
extern int g_n82DE3EE8;   // retail 82DE3EE8: cast helper object (see cRayCast.cpp)
extern int g_n82DE3EEC;   // retail 82DE3EEC: physics universe
extern void* sub_8294E030(void* pDst, int nValue, int nSize); // retail 8294E030 (memset)
extern int Linear_829875A8(int p0, int p1, int p2, int p3);   // retail 829875A8: builds the body from (block, shape, matrix, mask)
extern void sub_8248C0B0(void* pHelper, int nArg);            // retail 8248C0B0 (safe-pointer setter, +0xA8)
extern void sub_8248B790(void* pHelper, int nArg);            // retail 8248B790 (safe-pointer setter, +0xC0)
extern void sub_8248B660(void* pHelper);                      // retail 8248B660
extern void sub_8248B6F8();                                   // retail 8248B6F8
extern void sub_82981E40(void* pWorld, void* pBody);            // retail 82981E40: add body to the universe
extern void sub_82981F68(void* pWorld, void* pBody);            // retail 82981F68: remove body from the universe
extern void sub_82987B38(void* pBody);                        // retail 82987B38
extern void sub_822979C8(void* pResult);                      // retail 822979C8: cast-result constructor
extern void sub_82297B80(void* pResult);                      // retail 82297B80: cast-result destructor
extern void sub_82956338(void* pResult);                      // retail 82956338
int ShapeCast_ResolveHit_82497018(char* pHit, char* pOut, float* pVec);   // retail 82497018 (defined below)

// Cast result block (retail 822979C8 constructs it): +4 fraction (FLT_MAX before a cast), +0x10 hit object, +0x14 hit count.
struct sShapeCastResult
{
    int m_Unknown00;
    float m_fFraction;
    int m_Unknown08[2];
    int m_pHit;
    int m_nHits;
    int m_Unknown18;
};

// 4x4 matrix with identity rotation and the cast origin as translation, plus the cast target point (w = 1).
struct sCastPoints
{
    float m[4][4];
    float vTo[4];
};

static void BuildCastPoints(sCastPoints& c, const float* pFrom, const float* pTo)
{
    for (int i = 0; i < 3; i++)
    {
        c.m[i][0] = 0.0f; c.m[i][1] = 0.0f; c.m[i][2] = 0.0f; c.m[i][3] = 0.0f;
    }
    c.m[0][0] = 1.0f; c.m[1][1] = 1.0f; c.m[2][2] = 1.0f;   // diagonal constant at 820722CC (assumed 1.0)
    c.m[3][0] = pFrom[0]; c.m[3][1] = pFrom[1]; c.m[3][2] = pFrom[2]; c.m[3][3] = 1.0f;
    c.vTo[0] = pTo[0]; c.vTo[1] = pTo[1]; c.vTo[2] = pTo[2]; c.vTo[3] = 1.0f;
}

static int* AllocCastBody(void)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x130, 0x2E);
    *(short*)(pBlock + 4) = 0x130;
    return (int*)pBlock;
}

typedef void (*tCastSlot)(int* pBody, void* pFrom, void* pTo, void* pResult, int nFlags);

// retail 82496830: caller-supplied result block (d); a = from, b = to, c = mask, e = owner (also the shape source when
// pShape is null), f = safe-pointer argument. Returns whether anything was hit.
int sub_82496830(int a, int b, int c, int d, int e, int f, int* pShape)
{
    unsigned nShape = (unsigned)pShape;
    if (nShape == 0)
        nShape = *(unsigned*)e;
    sCastPoints pts;
    sub_8294E030(&pts, 0xFF, 0x30);
    sub_8294E030(&pts.m[3], 0xFF, 0x10);
    BuildCastPoints(pts, (const float*)a, (const float*)b);
    int* pBlock = AllocCastBody();
    int* pBody = (int*)Linear_829875A8((int)pBlock, nShape, (int)&pts, -1);
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = e;
    sub_8248C0B0(pHelper, f);
    *(int*)(pHelper + 0x9C) = c;
    *(int**)(pHelper + 0xA0) = pBody + 5;
    pHelper[0xB9] = 1;
    sub_82981E40((void*)g_n82DE3EEC, pBody);
    sub_82987B38(pBody);
    *(int*)(d + 4) = 0x7F7FFFFF;   // FLT_MAX
    *(int*)(d + 0x14) = 0;
    ((tCastSlot)((int*)*pBody)[0x30 / 4])(pBody, pts.m[3], pts.vTo, (void*)d, 0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    bool bHit = *(int*)(d + 0x14) > 0;
    sub_82981F68((void*)g_n82DE3EEC, pBody);
    return bHit;
}

// retail 82496AA8: like 82496830 but with a local result block; on a hit it post-processes the result (82956338) and,
// when an output pointer (d) is given, resolves the hit through 82497018 (nExtra = g).
int sub_82496AA8(int a, int b, int c, int d, int e, int f, int* pShape, int g)
{
    unsigned nShape = (unsigned)pShape;
    if (nShape == 0)
        nShape = *(unsigned*)e;
    sCastPoints pts;
    sub_8294E030(&pts, 0xFF, 0x30);
    sub_8294E030(&pts.m[3], 0xFF, 0x10);
    BuildCastPoints(pts, (const float*)a, (const float*)b);
    int* pBlock = AllocCastBody();
    int* pBody = (int*)Linear_829875A8((int)pBlock, nShape, (int)&pts, c);
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = e;
    sub_8248C0B0(pHelper, f);
    *(int*)(pHelper + 0x9C) = c;
    *(int**)(pHelper + 0xA0) = pBody + 5;
    pHelper[0xB9] = 1;
    sub_82981E40((void*)g_n82DE3EEC, pBody);
    sub_82987B38(pBody);
    sShapeCastResult result;
    sub_822979C8(&result);
    *(int*)&result.m_fFraction = 0x7F7FFFFF;   // FLT_MAX
    result.m_nHits = 0;
    ((tCastSlot)((int*)*pBody)[0x30 / 4])(pBody, pts.m[3], pts.vTo, &result, 0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    bool bHit = result.m_nHits > 0;
    int nRet = bHit;
    if (bHit)
    {
        sub_82956338(&result);
        if (d != 0)
            nRet = ShapeCast_ResolveHit_82497018((char*)result.m_pHit, (char*)d, (float*)g);
        else
            nRet = 1;
    }
    sub_82981F68((void*)g_n82DE3EEC, pBody);
    sub_82297B80(&result);
    return nRet;
}

// retail 82496D68: always-mask (-1) cast with its own result block; the helper's +0xBC is cleared and +0xBB raised for
// the duration (sub_8248B790 / 8248B6F8 bracket it). b = to, a = from, e = safe-pointer argument, f = shape source.
// ORIGINAL BUG: when pShape is null the shape is read through a null owner pointer (lwz r26,0(0)).
int sub_82496D68(int a, int b, int c, int d, int e, int f)
{
    unsigned nShape = (unsigned)f;
    if (nShape == 0)
        nShape = *(unsigned*)0;
    sCastPoints pts;
    sub_8294E030(&pts, 0xFF, 0x30);
    sub_8294E030(&pts.m[3], 0xFF, 0x10);
    BuildCastPoints(pts, (const float*)a, (const float*)b);
    int* pBlock = AllocCastBody();
    int* pBody = (int*)Linear_829875A8((int)pBlock, nShape, (int)&pts, -1);
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xBC) = 0;
    sub_8248B790(pHelper, e);
    *(int*)(pHelper + 0x9C) = -1;
    pHelper[0xBB] = 1;
    pHelper[0xB9] = 1;
    *(int**)(pHelper + 0xA0) = pBody + 5;
    sub_82981E40((void*)g_n82DE3EEC, pBody);
    sub_82987B38(pBody);
    sShapeCastResult result;
    sub_822979C8(&result);
    *(int*)&result.m_fFraction = 0x7F7FFFFF;   // FLT_MAX
    result.m_nHits = 0;
    ((tCastSlot)((int*)*pBody)[0x30 / 4])(pBody, pts.m[3], pts.vTo, &result, 0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    pHelper[0xBB] = 0;
    sub_8248B6F8();
    bool bHit = result.m_nHits > 0;
    if (bHit)
        sub_82956338(&result);
    sub_82981F68((void*)g_n82DE3EEC, pBody);
    sub_82297B80(&result);
    return bHit;
}

extern const float g_fOne_820722DC;
extern int* sub_829549B8(char* pBlock, int nArg, float fValue);
extern int sub_8248C580(int a, int* pShape, int c, int d, int e);

// retail 8248C3E0 - PROVISIONAL name: same temporary-shape pattern as above, with a 0x20-byte shape built from (block, arg, 1.0).
int ShapeCast_8248C3E0(int a, int nShapeArg, int c, int d, int e)
{
    char* pBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x20, 0x24);
    *(short*)(pBlock + 4) = 0x20;
    int* pShape = sub_829549B8(pBlock, nShapeArg, g_fOne_820722DC);
    int nResult = sub_8248C580(a, pShape, c, d, e);
    if (pShape)
        ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    return nResult;
}

extern const float g_af820722DC[];   // retail 820722DC (-0x388 / -0x858: cast result constants)
extern float g_f820ED650;

// retail 824961A0 - PROVISIONAL name: casts the already-built body at pCaster+4 (mask nMask) from pFrom towards pTo, using the helper at 82DE3EE8
// (owner nOwner, safe-pointer argument nSafe). On a hit post-processes the result (82956338) and resolves it through 82497018 into pOut (nExtra).
int ShapeCast_824961A0(char* pCaster, const float* pTo, const float* pFrom, int nMask, int pOut, int nOwner, int nSafe, int nExtra)
{
    __declspec(align(16)) float vFrom[4];
    __declspec(align(16)) float vTo[4];
    __declspec(align(16)) float vSlotTo[4];
    float fOne = g_af820722DC[0];
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = nOwner;
    vFrom[0] = pFrom[0]; vFrom[1] = pFrom[1]; vFrom[2] = pFrom[2]; vFrom[3] = fOne;
    sub_8248C0B0(pHelper, nSafe);
    char* pBody = *(char**)(pCaster + 4);
    *(int*)(pHelper + 0x9C) = nMask;
    pHelper[0xB9] = 1;
    *(char**)(pHelper + 0xA0) = pBody + 0x14;
    *(int*)(*(char**)(pCaster + 4) + 0x30) = nMask;
    sub_82981E40((void*)g_n82DE3EEC, *(void**)(pCaster + 4));
    sShapeCastResult result;
    sub_822979C8(&result);
    vTo[0] = pTo[0]; vTo[1] = pTo[1]; vTo[2] = pTo[2]; vTo[3] = fOne;
    result.m_fFraction = g_af820722DC[-0x858 / 4];
    result.m_nHits = 0;
    for (int i = 0; i < 4; ++i)
        vSlotTo[i] = vTo[i];
    ((tCastSlot)((int*)**(int***)(pCaster + 4))[0x30 / 4])(*(int**)(pCaster + 4), vSlotTo, vFrom, &result, 0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    int nRet = result.m_nHits > 0;
    if (nRet != 0)
    {
        sub_82956338(&result);
        nRet = ShapeCast_ResolveHit_82497018((char*)result.m_pHit, (char*)pOut, (float*)nExtra);
    }
    sub_82981F68((void*)g_n82DE3EEC, *(void**)(pCaster + 4));
    sub_82297B80(&result);
    return nRet;
}

extern int* sub_82956410(char* pBlock, float fRadius);   // retail 82956410: sphere-shape ctor (0x10-byte block)
extern const float g_af83096700[4];                       // retail 83096700: default translation row

// retail 82496500 - PROVISIONAL name: lazily builds the 0x130-byte shape body for a sphere of radius fRadius, stored at pThis+4
// (pThis+0 = radius). The temporary shape reference is released afterwards.
void ShapeCast_BuildSphereBody_82496500(char* pThis, float fRadius)
{
    *(float*)pThis = fRadius;
    if (*(int*)(pThis + 4) != 0)
        return;
    char* pShapeBlock = ((char*(*)(int*, int, int))((int*)*g_pAllocator_82D1AEE8)[4])(g_pAllocator_82D1AEE8, 0x10, 0x24);
    *(short*)(pShapeBlock + 4) = 0x10;
    int* pShape = sub_82956410(pShapeBlock, fRadius);
    __declspec(align(16)) float m[16];
    float fZero = g_f820ED650;
    sub_8294E030(m, 0xFF, 0x30);
    sub_8294E030(m + 12, 0xFF, 0x10);
    for (int i = 0; i < 12; i++)
        m[i] = fZero;
    m[0] = g_af820722DC[0]; m[5] = m[0]; m[10] = m[0];   // diagonal constant at 820722CC
    for (int i = 0; i < 4; i++)
        m[12 + i] = g_af83096700[i];
    int* pBlock = AllocCastBody();
    *(int**)(pThis + 4) = (int*)Linear_829875A8((int)pBlock, (int)pShape, (int)m, 0);
    if (*(unsigned short*)((char*)pShape + 4) != 0)
    {
        short nRef = (short)(*(short*)((char*)pShape + 6) - 1);
        *(short*)((char*)pShape + 6) = nRef;
        if (nRef == 0)
            ((void(*)(int*, int))((int*)*pShape)[0])(pShape, 1);
    }
}

extern void sub_82986B40(void* pBody, void* pMatrix);                       // retail 82986B40: set body transform
extern __declspec(thread) void* t_pShapeCastPool;                          // TLS slot 1 (offset 4)
extern void sub_8294E7F0(void* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern const int g_vtbl_82075170[];                                         // retail 82075170: overlap-collector vtable

// Overlap collector (retail vtable 82075170): +4 flag, +8 entry buffer (0x10-byte entries), +0xC count, +0x10 capacity (bit 31 = inline).
struct sOverlapCollector
{
    const int* m_pVtbl;
    char m_bFlag;
    int m_pEntries;
    int m_nCount;
    unsigned m_nCapFlags;
    int m_Inline[4];
};

// retail 82496358 - PROVISIONAL name: moves the cached body at pThis+4 to *pPos, collects everything overlapping it (mask nMask)
// and returns whether any collected entry other than nOwner exists.
int ShapeCast_OverlapTest_82496358(char* pThis, const float* pPos, int nMask, int /*unused*/, int nOwner)
{
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = nOwner;
    sub_8248C0B0(pHelper, 0);
    __declspec(align(16)) float vXform[4];
    pHelper[0xB9] = 1;
    *(int*)(pHelper + 0x9C) = nMask;
    *(char**)(pHelper + 0xA0) = *(char**)(pThis + 4) + 0x14;
    vXform[0] = pPos[0]; vXform[1] = pPos[1]; vXform[2] = pPos[2]; vXform[3] = g_af820722DC[0];
    sub_82986B40(*(void**)(pThis + 4), vXform);
    *(int*)(*(char**)(pThis + 4) + 0x30) = nMask;
    sub_82981E40((void*)g_n82DE3EEC, *(void**)(pThis + 4));
    sOverlapCollector col;
    col.m_pVtbl = g_vtbl_82075170;
    col.m_bFlag = 0;
    col.m_pEntries = (int)col.m_Inline;
    col.m_nCount = 0;
    col.m_nCapFlags = 0x80000010;
    char* pBody = *(char**)(pThis + 4);
    ((void(*)(char*, void*))((int*)*(int**)pBody)[0x38 / 4])(pBody, &col);
    int nRet = 0;
    int* pEntry = (int*)(col.m_pEntries + 8);
    for (int i = 0; i < col.m_nCount; i++, pEntry += 4)
    {
        if (*pEntry != 0 && *pEntry != nOwner)
        {
            nRet = 1;
            break;
        }
    }
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    sub_82981F68((void*)g_n82DE3EEC, *(void**)(pThis + 4));
    col.m_pVtbl = g_vtbl_82075170;
    if ((col.m_nCapFlags & 0x80000000) == 0)
        sub_8294E7F0(t_pShapeCastPool, (void*)col.m_pEntries, col.m_nCapFlags << 4, 0x14);
    return nRet;
}

extern void sub_829A23B8(float* pOut, void* pXform, const float* pIn);   // retail 829A23B8: transform vector by matrix

// retail 824978E8 - PROVISIONAL name: hit-record face normal. For non-triangle shapes (type != 0x18) copies the stored vector at +0x10;
// for triangle shapes fetches the triangle through slot 10 of the shape's mesh, transforms its three corners and writes the
// normalised cross product into pOut (16 bytes). Always returns 1.
int ShapeCast_HitNormal_824978E8(char* pHit, float* pOut)
{
    char* pShape = *(char**)(pHit + 0x28);
    int nType = ((int(*)(void*))((int*)**(int***)pShape)[2])(*(void**)pShape);
    if (nType != 0x18)
    {
        for (int i = 0; i < 4; i++)
            pOut[i] = ((float*)(pHit + 0x10))[i];
        return 1;
    }
    float tmp[0x20];
    char* pMesh = *(char**)(*(char**)(pHit + 0x28));
    char* pTri = ((char*(*)(void*, void*, void*))((int*)**(int***)(pMesh + 0xC))[0x28 / 4])(*(void**)(pMesh + 0xC), *(void**)(pHit + 0x2C), tmp);
    void* pXform = *(void**)(*(char**)(pHit + 0x28) + 8);
    __declspec(align(16)) float v0[4], v1[4], v2[4];
    for (int i = 0; i < 4; i++)
    {
        v0[i] = ((float*)(pTri + 0x10))[i];
        v1[i] = ((float*)(pTri + 0x20))[i];
        v2[i] = ((float*)(pTri + 0x30))[i];
    }
    sub_829A23B8(v0, pXform, v0);
    sub_829A23B8(v1, pXform, v1);
    sub_829A23B8(v2, pXform, v2);
    float a[3], b[3], n[3];
    for (int i = 0; i < 3; i++)
    {
        a[i] = v0[i] - v1[i];
        b[i] = v0[i] - v2[i];
    }
    n[0] = a[1] * b[2] - a[2] * b[1];
    n[1] = a[2] * b[0] - a[0] * b[2];
    n[2] = a[0] * b[1] - a[1] * b[0];
    float fInv = g_af820722DC[0] / sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);   // 820722CC constant (1.0)
    pOut[0] = n[0] * fInv; pOut[1] = n[1] * fInv; pOut[2] = n[2] * fInv; pOut[3] = g_f820ED650;
    return 1;
}

extern long long* sub_8213BD00(long long* pOut, void* pArg, int nArg);   // retail 8213BD00
extern int g_n8309820C;                                                   // retail 8309820C: class-id used by the IsA tests below

typedef unsigned char (*tIsASlot)(char* pSub, int nClassId);

// retail 82497AB8 - PROVISIONAL name: scans the cast-result entries (0x30 bytes each, array at +0x10, count at +0x14) and returns the
// first one whose hit object is absent, or (when pFilter is given) is pFilter itself or has pFilter in its +0xA4/+0xA8 or +0xA0 chains.
char* ShapeCast_FindHit_82497AB8(char* pResult, int /*unused*/, char* pFilter)
{
    sub_82956338(pResult);
    for (int i = 0; i < *(int*)(pResult + 0x14); i++)
    {
        char* pEntry = *(char**)(pResult + 0x10) + i * 0x30;
        int nObj = *(int*)(pEntry + 0x28);
        bool bAccept = (nObj == 0);
        if (pFilter != 0)
        {
            char* pObj = (char*)nObj;
            if (pObj + *(int*)(pObj + 0x10) != 0)
            {
                long long aTmp[2];
                char* pTarget = (char*)(int)*sub_8213BD00(aTmp, pObj + *(int*)(pObj + 0x10), 0);
                if (pFilter == pTarget)
                    bAccept = true;
                else
                {
                    for (char* p = *(char**)(pFilter + 0xA4); p != 0; p = *(char**)(p + 0xA8))
                    {
                        char* pSub = p + 0x34;
                        tIsASlot isA = (tIsASlot)((int*)*(int**)pSub)[1];
                        if (isA(pSub, g_n8309820C) && (isA(pSub, g_n8309820C) ? p : (char*)0) == pTarget)
                        {
                            bAccept = true;
                            break;
                        }
                    }
                    for (char* p = *(char**)(pFilter + 0xA0); !bAccept && p != 0; p = *(char**)(p + 0xA0))
                    {
                        char* pSub = p + 0x34;
                        tIsASlot isA = (tIsASlot)((int*)*(int**)pSub)[1];
                        if (isA(pSub, g_n8309820C) && (isA(pSub, g_n8309820C) ? p : (char*)0) == pTarget)
                            bAccept = true;
                    }
                }
            }
        }
        if (bAccept)
            return pEntry;
    }
    return 0;
}

extern int sub_824E57D8(void* pShape, int nKey);                          // retail 824E57D8 (returns an index into the mesh table)
extern const float g_af835D9430[3];                                       // retail 835D9430: default vec3
extern const float g_af82D00628[3];                                       // retail 82D00628: vec3 for shape type 2
extern int g_n8319BB3C;                                                   // retail 8319BB3C: class-id for the IsA test

// True when the sub-shape table (count at +0x48, 0x10-byte entries at +0x44 of the base) has an entry whose first word is 0.
static bool ShapeTableHasEmptyEntry(char* pShape)
{
    char* pBase = pShape + *(int*)(pShape + 0x10);
    int nCount = *(int*)(pBase + 0x48);
    int* pEntry = *(int**)(pBase + 0x44);
    for (int i = 0; i < nCount; i++, pEntry += 4)
    {
        if (*pEntry == 0)
            return true;
    }
    return false;
}

// retail 82497620 - PROVISIONAL name: hit-record surface vector. Writes a vec3 to pOut that depends on the hit shape's type
// (0x18 = mesh, 1 = IsA-checked object, 2 = constant vector); returns 0 for any other type.
int ShapeCast_HitVector_82497620(char* pHit, float* pOut)
{
    char* pShape = *(char**)(pHit + 0x28);
    pOut[0] = g_af835D9430[0]; pOut[1] = g_af835D9430[1]; pOut[2] = g_af835D9430[2];
    int nType = (signed char)pShape[0x18];
    const float* pSrc;
    if (nType == 0x18)
    {
        if (!ShapeTableHasEmptyEntry(pShape))
            return 1;
        long long aTmp[2];
        char* pTarget = (char*)(int)*sub_8213BD00(aTmp, pShape + *(int*)(pShape + 0x10), 0);
        if (pTarget == 0)
            return 1;
        char* pMesh = ((char*(*)(void*))((int*)*(int**)pTarget)[0x1EC / 4])(pTarget);
        int nIdx = sub_824E57D8(pShape, *(int*)(pHit + 0x2C));
        pSrc = (const float*)(*(char**)(*(char**)(pMesh + 8) + 0x18) + nIdx * 12);
    }
    else if (nType == 1)
    {
        if (!ShapeTableHasEmptyEntry(pShape))
            return 1;
        long long aTmp[2];
        char* pTarget = (char*)(int)*sub_8213BD00(aTmp, pShape + *(int*)(pShape + 0x10), 0);
        if (pTarget == 0)
            return 1;
        char* pSub = pTarget + 0x34;
        if (((tIsASlot)((int*)*(int**)pSub)[1])(pSub, g_n8319BB3C))
        {
            pSrc = ((const float*(*)(char*, int, int))((int*)*(int**)pTarget)[0x1F4 / 4])(pTarget, *(int*)(pHit + 0x28), *(int*)(pHit + 0x2C));
        }
        else
        {
            char* pMesh = ((char*(*)(void*))((int*)*(int**)pTarget)[0x1EC / 4])(pTarget);
            int nIdx = sub_824E57D8(*(void**)(pHit + 0x28), *(int*)(pHit + 0x2C));
            pSrc = (const float*)(*(char**)(*(char**)(pMesh + 8) + 0x18) + nIdx * 12);
        }
    }
    else if (nType == 2)
    {
        if (!ShapeTableHasEmptyEntry(pShape))
            return 1;
        pSrc = g_af82D00628;
    }
    else
        return 0;
    pOut[0] = pSrc[0]; pOut[1] = pSrc[1]; pOut[2] = pSrc[2];
    return 1;
}

// retail 82497018 - PROVISIONAL name: resolves a hit record into pOut (+0 hit target, +0x10/+0x20 position copies, +0x30 fraction) and
// optionally a surface vector pVec (same type switch as ShapeCast_HitVector_82497620: 0x18 mesh, 1 IsA-checked object, 2 constant).
int ShapeCast_ResolveHit_82497018(char* pHit, char* pOut, float* pVec)
{
    char* pShape = *(char**)(pHit + 0x28);
    *(int*)pOut = 0;
    *(float*)(pOut + 0x30) = *(float*)(pHit + 0x1C);
    int nType = (signed char)pShape[0x18];
    if (nType != 0x18 && nType != 1 && nType != 2)
        return 0;
    if (ShapeTableHasEmptyEntry(pShape))
    {
        long long aTmp[2];
        char* pTarget = (char*)(int)*sub_8213BD00(aTmp, pShape + *(int*)(pShape + 0x10), 0);
        *(char**)pOut = pTarget;
        if (pVec != 0)
        {
            const float* pSrc;
            if (nType == 2)
                pSrc = g_af82D00628;
            else if (nType == 1 && pTarget == 0)
                pSrc = g_af835D9430;
            else
            {
                char* pSub = pTarget + 0x34;
                if (nType == 1 && ((tIsASlot)((int*)*(int**)pSub)[1])(pSub, g_n8319BB3C))
                    pSrc = ((const float*(*)(char*, int, int))((int*)*(int**)pTarget)[0x1F4 / 4])(pTarget, *(int*)(pHit + 0x28), *(int*)(pHit + 0x2C));
                else
                {
                    // ORIGINAL BUG: for type 0x18 a null *pOut is dereferenced here (no null check, unlike type 1)
                    char* pMesh = ((char*(*)(void*))((int*)*(int**)*(char**)pOut)[0x1EC / 4])(*(void**)pOut);
                    int nIdx = sub_824E57D8(*(void**)(pHit + 0x28), *(int*)(pHit + 0x2C));
                    pSrc = (const float*)(*(char**)(*(char**)(pMesh + 8) + 0x18) + nIdx * 12);
                }
            }
            pVec[0] = pSrc[0]; pVec[1] = pSrc[1]; pVec[2] = pSrc[2];
        }
    }
    *(float*)(pOut + 0x20) = *(float*)(pHit + 0);
    *(float*)(pOut + 0x24) = *(float*)(pHit + 4);
    *(float*)(pOut + 0x28) = *(float*)(pHit + 8);
    *(float*)(pOut + 0x10) = *(float*)(pHit + 0x10);
    *(float*)(pOut + 0x14) = *(float*)(pHit + 0x14);
    *(float*)(pOut + 0x18) = *(float*)(pHit + 0x18);
    return 1;
}

// retail 82497338 - PROVISIONAL name: like ShapeCast_HitVector_82497620 but also reports the hit target through *ppTarget; returns
// whether a target was found. pVec always receives the default vector first.
int ShapeCast_HitTargetVector_82497338(char* pHit, char** ppTarget, float* pVec)
{
    char* pShape = *(char**)(pHit + 0x28);
    char* pTarget = 0;
    pVec[0] = g_af835D9430[0]; pVec[1] = g_af835D9430[1]; pVec[2] = g_af835D9430[2];
    int nType = (signed char)pShape[0x18];
    if ((nType == 0x18 || nType == 1 || nType == 2) && ShapeTableHasEmptyEntry(pShape))
    {
        long long aTmp[2];
        pTarget = (char*)(int)*sub_8213BD00(aTmp, pShape + *(int*)(pShape + 0x10), 0);
        if (pTarget != 0)
        {
            const float* pSrc;
            if (nType == 2)
                pSrc = g_af82D00628;
            else
            {
                char* pSub = pTarget + 0x34;
                if (nType == 1 && ((tIsASlot)((int*)*(int**)pSub)[1])(pSub, g_n8319BB3C))
                    pSrc = ((const float*(*)(char*, int, int))((int*)*(int**)pTarget)[0x1F4 / 4])(pTarget, *(int*)(pHit + 0x28), *(int*)(pHit + 0x2C));
                else
                {
                    char* pMesh = ((char*(*)(void*))((int*)*(int**)pTarget)[0x1EC / 4])(pTarget);
                    int nIdx = sub_824E57D8(*(void**)(pHit + 0x28), *(int*)(pHit + 0x2C));
                    pSrc = (const float*)(*(char**)(*(char**)(pMesh + 8) + 0x18) + nIdx * 12);
                }
            }
            pVec[0] = pSrc[0]; pVec[1] = pSrc[1]; pVec[2] = pSrc[2];
        }
    }
    *ppTarget = pTarget;
    return pTarget != 0;
}

extern void sub_8294EB50(void* pArray, int nElemSize); // retail 8294EB50 (grow an entry array)

// retail 829550C0: sOverlapCollector vtable 82075170 slot 1 (PROVISIONAL name): records the pair of root
// collidables (parent chain at +0xC) with their shape keys.
void sOverlapCollector_Slot1_829550C0(sOverlapCollector* pThis, char* pA, char* pB)
{
    if (pThis->m_nCount == (int)(pThis->m_nCapFlags & 0x3FFFFFFF))
        sub_8294EB50(&pThis->m_pEntries, 0x10);
    int* pEntry = (int*)(pThis->m_nCount * 0x10 + pThis->m_pEntries);
    pThis->m_nCount = pThis->m_nCount + 1;

    char* pRoot = pA;
    while (*(char**)(pRoot + 0xC))
        pRoot = *(char**)(pRoot + 0xC);
    pEntry[0] = (int)pRoot;
    pEntry[1] = *(int*)(pA + 4);

    pRoot = pB;
    while (*(char**)(pRoot + 0xC))
        pRoot = *(char**)(pRoot + 0xC);
    pEntry[2] = (int)pRoot;
    pEntry[3] = *(int*)(pB + 4);
}
