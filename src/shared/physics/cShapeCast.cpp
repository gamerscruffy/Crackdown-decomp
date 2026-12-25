// cShapeCast.cpp - z:\rtw\depts\prog\libraries\shared\physics\cShapeCast.cpp
// Wrappers that build a temporary shape object (float arg) and forward to the cast routines.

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
extern int sub_82497018(int nHit, int pOut, int nArg);        // retail 82497018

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
            nRet = sub_82497018(result.m_pHit, d, g);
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
