// cRayCast.cpp - z:\rtw\depts\prog\libraries\shared\physics\craycast.cpp
// Ray-cast entry points. The "TtcRayCast::..." strings are profiler-zone names: each function pushes a
// (name, timebase, counter-hi) record onto the per-thread profiler ring (inlined in retail).

#include <ppcintrinsics.h>
#include <math.h>
#include <string.h>
extern int g_n82DE3EE8;   // retail 82DE3EE8: ray-cast helper object (+0x9C/+0xA0/+0xA4/+0xB9 used here)
extern int g_n82DE3EEC;   // retail 82DE3EEC: physics universe / collision world
extern const char g_sZoneEnd_82089B7C[]; // retail 82089B7C, profiler-zone end record text

extern void sub_8248C0B0(void* pHelper);        // retail 8248C0B0, declared only
extern void sub_8248B660(void* pHelper);        // retail 8248B660, declared only
extern void sub_82980D40(int nWorld, void* pRay, void* pResult); // retail 82980D40, declared only

// Inlined profiler record push (retail inlines this at every zone begin/end); declared only.
extern void Profiler_PushZone(const char* pName);

// retail 82493FF8 - PROVISIONAL name (profiler zone "TtcRayCast::CastThatRay")
void TtcRayCast_CastThatRay(int nOwner, int unused, void* pRay, void* pResult)
{
    Profiler_PushZone("TtcRayCast::CastThatRay");
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = nOwner;
    sub_8248C0B0(pHelper);
    pHelper[0xB9] = 1;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_82980D40(g_n82DE3EEC, pRay, pResult);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    Profiler_PushZone(g_sZoneEnd_82089B7C);
}

extern float g_af820722CC[];   // retail 820722CC (+0x10: ray w component)
extern float g_f820ED650;
extern float g_af82C626B0[];   // retail 82C626B0
extern void sub_8248B790(void* pHelper, int nArg);   // retail 8248B790, declared only
extern void sub_8248B6F8(void* pHelper);              // retail 8248B6F8, declared only
int TtcRayCast_FillInResults(char* pRes, char* pHit, char* pOut, float* pVec); // retail 82494FA8 (defined below)

// retail 82494348 - PROVISIONAL name (profiler zone "TtcRayCast::CastRayObject"): casts a segment pFrom->pTo through the collision world.
// Returns false (clearing *pOut / setting its +0x20 float to the miss value) when nothing was hit, otherwise fills pOut via FillInResults.
int TtcRayCast_CastRayObject(const float* pFrom, const float* pTo, int* pOut, int nUnused, int nArg7, int nArg8)
{
    Profiler_PushZone("TtcRayCast::CastRayObject");
    __declspec(align(16)) float ray[8];
    char flags[8];
    __declspec(align(16)) float res[12];
    int nHits = 0;
    char* pHelper = (char*)g_n82DE3EE8;
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    flags[0] = 1;
    *(int*)(flags + 4) = -1;
    *(int*)(pHelper + 0xBC) = 0;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    res[5] = g_af820722CC[0];
    *(int*)&res[8] = 0;
    sub_8248B790(pHelper, nArg7);
    pHelper[0xBB] = 1;
    sub_82980D40(g_n82DE3EEC, ray, res);
    pHelper[0xBB] = 0;
    sub_8248B6F8(pHelper);
    nHits = *(int*)&res[8];
    if (nHits == 0)
    {
        if (pOut)
        {
            *pOut = 0;
            *(float*)((char*)pOut + 0x20) = g_af82C626B0[0x14 / 4];
        }
        Profiler_PushZone(g_sZoneEnd_82089B7C);
        return 0;
    }
    if (pOut)
    {
        Profiler_PushZone(g_sZoneEnd_82089B7C);
        return TtcRayCast_FillInResults((char*)res, (char*)nHits, (char*)pOut, (float*)nArg8);
    }
    Profiler_PushZone(g_sZoneEnd_82089B7C);
    return 1;
}

extern int g_n82D1CB5C;   // retail 82D1CB5C
extern void sub_829F1768(int nObj, void* pFrom, void* pTo, unsigned int nMask, int nFlags); // retail 829F1768, declared only
extern void sub_82980770(int nWorld, void* pRay, void* pResult); // retail 82980770, declared only

// retail 82C627F0: result block of the boolean cast (+4 float, +8 hit flag)
struct sRayHitResult
{
    int m_Unknown00;
    float fFraction;
    bool bHit;
};
extern sRayHitResult g_RayHitResult_82C627F0;

// retail 82494178 - PROVISIONAL name (profiler zone "TtcRayCast::CastThatRayBoolian")
bool TtcRayCast_CastThatRayBoolian(int nOwner, int unused, char* pRay)
{
    Profiler_PushZone("TtcRayCast::CastThatRayBoolian");
    char* pHelper = (char*)g_n82DE3EE8;
    g_RayHitResult_82C627F0.fFraction = 1.0f;
    g_RayHitResult_82C627F0.bHit = false;
    *(int*)(pHelper + 0xA4) = nOwner;
    sub_8248C0B0(pHelper);
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    pHelper[0xB9] = 1;
    sub_829F1768(g_n82D1CB5C, pRay, pRay + 0x10, 0xFF00FFFF, 0);
    sub_82980770(g_n82DE3EEC, pRay, &g_RayHitResult_82C627F0);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    Profiler_PushZone(g_sZoneEnd_82089B7C);
    return g_RayHitResult_82C627F0.bHit;
}

// retail 82494600 - PROVISIONAL name: builds a ray (pFrom -> pTo, optional ignore-body nIgnore) and casts it for nOwner. With pOut it runs the full
// cast and FillInResults (returns false and sets the miss values on no hit); without pOut it runs the boolean cast.
int TtcRayCast_CastSegment_82494600(const float* pFrom, const float* pTo, int nIgnore, int* pOut, int nOwner, int nUnused, int nArg9)
{
    __declspec(align(16)) float ray[8];
    char flags[8];
    __declspec(align(16)) float res[12];
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    *(int*)(flags + 4) = 0;
    if (nIgnore != 0)
    {
        *(int*)(flags + 4) = nIgnore;
        flags[0] = 1;
    }
    else
        flags[0] = 0;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    *(int*)&res[8] = 0;
    res[5] = g_af820722CC[0];
    if (pOut == 0)
        return TtcRayCast_CastThatRayBoolian(nOwner, nUnused, (char*)ray);
    TtcRayCast_CastThatRay(nOwner, nUnused, ray, res);
    int nHits = *(int*)&res[8];
    if (nHits == 0)
    {
        *pOut = 0;
        *(float*)((char*)pOut + 0x20) = g_af82C626B0[0x14 / 4];
        return 0;
    }
    return TtcRayCast_FillInResults((char*)res, (char*)nHits, (char*)pOut, (float*)nArg9);
}

// retail 824942D8 - PROVISIONAL name: CastSegment with a local copy of both points, no ignore mask (-1) and no owner
int TtcRayCast_CastSegmentCopy_824942D8(const float* pFrom, const float* pTo, int* pOut, int nUnusedR6, int nArg8)
{
    float vTo[4];
    float vFrom[4];
    vTo[0] = pTo[0];
    vTo[1] = pTo[1];
    vTo[2] = pTo[2];
    vFrom[0] = pFrom[0];
    vFrom[1] = pFrom[1];
    vFrom[2] = pFrom[2];
    return TtcRayCast_CastSegment_82494600(vFrom, vTo, -1, pOut, 0, nArg8, 0);
}

// retail 82494760 - PROVISIONAL name: like 82494600 but casts directly against the collision world with the helper at 82DE3EE8 primed with nArg8
// (no profiler zone). Returns whether anything was hit; with pOut it also fills the results (miss values on no hit).
int TtcRayCast_CastSegmentDirect_82494760(const float* pFrom, const float* pTo, int nIgnore, int* pOut, int nUnused, int nArg8)
{
    __declspec(align(16)) float ray[8];
    char flags[8];
    __declspec(align(16)) float res[12];
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    *(int*)(flags + 4) = 0;
    *(int*)&res[8] = 0;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    res[5] = g_af820722CC[0];
    if (nIgnore != 0)
    {
        *(int*)(flags + 4) = nIgnore;
        flags[0] = 1;
    }
    else
        flags[0] = 0;
    char* pHelper = (char*)g_n82DE3EE8;
    *(int*)(pHelper + 0xA4) = 0;
    ((void (*)(void*, int))sub_8248C0B0)(pHelper, nArg8);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    sub_82980D40(g_n82DE3EEC, ray, res);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    int nHits = *(int*)&res[8];
    if (nHits == 0)
    {
        if (pOut)
        {
            *pOut = 0;
            *(float*)((char*)pOut + 0x20) = g_af82C626B0[0x14 / 4];
        }
        return 0;
    }
    if (pOut)
        return TtcRayCast_FillInResults((char*)res, (char*)nHits, (char*)pOut, 0);
    return 1;
}

extern void sub_82988320(void* pBody, void* pRay, void* pResult); // retail 82988320, declared only

// retail 82494900 - PROVISIONAL name: casts the segment pFrom->pTo against a single physics body (no helper object). Returns whether anything was hit;
// with pOut it also fills the results (miss values on no hit).
int TtcRayCast_CastAtBody_82494900(void* pBody, const float* pFrom, const float* pTo, int nIgnore, int* pOut)
{
    __declspec(align(16)) float ray[8];
    char flags[8];
    __declspec(align(16)) float res[12];
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    *(int*)(flags + 4) = 0;
    if (nIgnore != 0)
    {
        *(int*)(flags + 4) = nIgnore;
        flags[0] = 1;
    }
    else
        flags[0] = 0;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    *(int*)&res[8] = 0;
    res[5] = g_af820722CC[0];
    sub_82988320(pBody, ray, res);
    int nHits = *(int*)&res[8];
    if (nHits == 0)
    {
        if (pOut)
        {
            *pOut = 0;
            *(float*)((char*)pOut + 0x20) = g_af82C626B0[0x14 / 4];
        }
        return 0;
    }
    if (pOut)
        return TtcRayCast_FillInResults((char*)res, (char*)nHits, (char*)pOut, 0);
    return 1;
}

// retail 824954E8 - PROVISIONAL name: registers the three edges of the triangle whose corners are the vec4s at pTri+0x10, +0x20 and +0x30
// (20->10, 20->30, 30->10) through 829F1768 with the given mask.
void TtcRayCast_RegisterTriangleEdges_824954E8(char* pTri, unsigned int nMask)
{
    __declspec(align(16)) float a[4], b[4], c[4], d[4], e[4], f[4];
    const float* pA = (const float*)(pTri + 0x10);
    const float* pB = (const float*)(pTri + 0x20);
    const float* pC = (const float*)(pTri + 0x30);
    for (int i = 0; i < 4; ++i) { b[i] = pB[i]; a[i] = pA[i]; }
    sub_829F1768(g_n82D1CB5C, a, b, nMask, 0);
    for (int i = 0; i < 4; ++i) { c[i] = pB[i]; d[i] = pC[i]; }
    sub_829F1768(g_n82D1CB5C, c, d, nMask, 0);
    for (int i = 0; i < 4; ++i) { e[i] = pA[i]; f[i] = pC[i]; }
    sub_829F1768(g_n82D1CB5C, f, e, nMask, 0);
}

extern void TtcRayCast_ResolveHit_82493F00(void* pRec, void* pDst); // retail 82493F00, declared only

// One 0x30-byte ray-cast record of the scratch table (retail 835D1C20, initialised on first use).
struct sRayScratchRec
{
    float m_Pos[4];     // +0x00
    float m_Unknown10;  // +0x10
    float m_Fraction;   // +0x14
    float m_Unknown18[2];
    int m_nHits;        // +0x20
    char m_Unknown24[0x0C];
    sRayScratchRec()
    {
        m_Pos[0] = m_Pos[1] = m_Pos[2] = m_Pos[3] = g_f820ED650;
        m_nHits = 0;
        m_Fraction = g_af820722CC[0];
    }
};

// retail 82495360 - PROVISIONAL name: casts nCount rays (0x30-byte records: from at +0, to at +0x10, flag word at +0x20) for nOwner, collecting
// each result into a static scratch table, then copies every scratch record into pOut (0x30 bytes each).
void TtcRayCast_CastRayBatch_82495360(const char* pIn, unsigned int nCount, char* pOut, int nUnused, int nOwner)
{
    __declspec(align(16)) float ray[8];
    char flags[8];
    static sRayScratchRec s_aScratch[0x96];
    ray[0] = ray[1] = ray[2] = ray[3] = g_f820ED650;
    ray[4] = ray[5] = ray[6] = ray[7] = g_f820ED650;
    flags[0] = 0;
    *(int*)(flags + 4) = 0;
    int n = (int)(nCount & 0xFFFF);
    float fOne = g_af820722CC[0];
    for (int k = 0; k < n; ++k)
    {
        const float* pRec = (const float*)(pIn + 0x30 * k);
        ray[0] = pRec[0]; ray[1] = pRec[1]; ray[2] = pRec[2];
        ray[4] = pRec[4]; ray[5] = pRec[5]; ray[6] = pRec[6];
        s_aScratch[k].m_nHits = 0;
        s_aScratch[k].m_Fraction = fOne;
        int nFlag = *(const int*)(pRec + 8);
        *(int*)(flags + 4) = nFlag;
        flags[0] = (nFlag != 0);
        TtcRayCast_CastThatRay(nOwner, 0, ray, &s_aScratch[k]);
    }
    for (int k = 0; k < n; ++k)
        TtcRayCast_ResolveHit_82493F00(&s_aScratch[k], pOut + 0x30 * k);
}

extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg); // retail 8213BD00, declared only

// retail 82493F00 - PROVISIONAL name: converts a scratch hit record (pRec) into the caller-visible hit (pOut): +0 hit flag, +4 hit id, +0x10 position,
// +0x20 fraction (miss value when nothing was hit).
void TtcRayCast_ResolveHit_82493F00(void* pRecV, void* pOutV)
{
    char* pRec = (char*)pRecV;
    char* pOut = (char*)pOutV;
    *(int*)(pOut + 4) = 0;
    pOut[0] = 0;
    *(float*)(pOut + 0x20) = g_af82C626B0[0x14 / 4];
    char* pHit = *(char**)(pRec + 0x20);
    if (pHit == 0)
        return;
    pOut[0] = 1;
    float fX = *(float*)(pRec + 0);
    float fY = *(float*)(pRec + 4);
    float fZ = *(float*)(pRec + 8);
    *(float*)(pOut + 0x10) = fX;
    *(float*)(pOut + 0x14) = fY;
    *(float*)(pOut + 0x18) = fZ;
    *(float*)(pOut + 0x20) = *(float*)(pRec + 0x14);
    char* pBody = pHit + *(int*)(pHit + 0x10);
    int nCount = *(int*)(pBody + 0x48);
    int* pArr = *(int**)(pBody + 0x44);
    bool bFound = false;
    for (int i = 0; i < nCount; ++i)
    {
        if (pArr[i * 4] == 0)
        {
            bFound = true;
            break;
        }
    }
    if (bFound)
    {
        long long nId;
        *(int*)(pOut + 4) = (int)*sub_8213BD00(&nId, pBody, 0);
    }
}

extern void sub_829A23B8(float* pOut, void* pXform, const float* pIn);   // retail 829A23B8: transform vector by matrix

// retail 82494A68 - PROVISIONAL name: casts the segment pFrom->pTo (mask nMask) through the collision world. On a miss clears pFill (+0x20 = miss
// fraction) and returns 0. On a hit fills pFill via FillInResults (nFill) and, when pTri is given, reports whether the hit shape is a mesh
// (type 0x18): pTri[0] = 1 and the three triangle corners (world space) at pTri+0x10/+0x20/+0x30; otherwise pTri[0] = 0.
int TtcRayCast_CastAndGetTriangle_82494A68(const float* pFrom, const float* pTo, int nMask, int* pFill, char* pTri, int /*unused*/, int nFill)
{
    __declspec(align(16)) float ray[8];
    __declspec(align(16)) float res[12];
    char flags[8];
    char* pHelper = (char*)g_n82DE3EE8;
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    flags[0] = 1;
    *(int*)(flags + 4) = nMask;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    res[5] = g_af820722CC[0];
    *(int*)&res[8] = 0;
    pHelper[0xB9] = 1;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_82980D40(g_n82DE3EEC, ray, res);
    pHelper[0xB9] = 0;
    *(int*)(pHelper + 0xA0) = 0;
    *(int*)(pHelper + 0x9C) = 0;
    sub_8248B660(pHelper);
    char* pHit = *(char**)&res[8];
    if (pHit == 0)
    {
        if (pFill)
        {
            *pFill = 0;
            *(float*)((char*)pFill + 0x20) = g_af82C626B0[0x14 / 4];
        }
        return 0;
    }
    int nRet = 1;
    if (pFill)
        nRet = TtcRayCast_FillInResults((char*)res, pHit, (char*)pFill, (float*)nFill);
    if (pTri)
    {
        void* pShape = *(void**)pHit;
        int nType = ((int(*)(void*))((int*)*(int**)pShape)[2])(pShape);
        if (nType == 0x18)
        {
            float tmp[0x20];
            pTri[0] = 1;
            char* pMesh = *(char**)pHit;
            char* pT = ((char*(*)(void*, int, void*))((int*)**(int***)(pMesh + 0xC))[0x28 / 4])(*(void**)(pMesh + 0xC), *(int*)&res[4], tmp);
            void* pXform = *(void**)(pHit + 8);
            for (int i = 1; i <= 3; i++)
            {
                __declspec(align(16)) float v[4];
                for (int k = 0; k < 4; k++)
                    v[k] = ((float*)(pT + 0x10 * i))[k];
                sub_829A23B8(v, pXform, v);
                ((float*)(pTri + 0x10 * i))[0] = v[0];
                ((float*)(pTri + 0x10 * i))[1] = v[1];
                ((float*)(pTri + 0x10 * i))[2] = v[2];
            }
        }
        else
            pTri[0] = 0;
    }
    return nRet;
}

// retail 82494D18 - PROVISIONAL name: same as TtcRayCast_CastAndGetTriangle_82494A68 but with a fixed cast mask (0x68701) and the caller's owner
// (nOwner) passed through CastThatRay; with no pFill it only tests for a hit (CastThatRayBoolian).
int TtcRayCast_CastOwnerTriangle_82494D18(const float* pFrom, const float* pTo, int /*unused*/, int* pFill, char* pTri, int nOwner)
{
    __declspec(align(16)) float ray[8];
    __declspec(align(16)) float res[12];
    char flags[8];
    float fW = g_af820722CC[0x10 / 4];
    ray[0] = pFrom[0]; ray[1] = pFrom[1]; ray[2] = pFrom[2]; ray[3] = fW;
    ray[4] = pTo[0];   ray[5] = pTo[1];   ray[6] = pTo[2];   ray[7] = fW;
    flags[0] = 1;
    *(int*)(flags + 4) = 0x68701;
    res[0] = res[1] = res[2] = res[3] = g_f820ED650;
    res[5] = g_af820722CC[0];
    *(int*)&res[8] = 0;
    if (pFill == 0)
        return TtcRayCast_CastThatRayBoolian(nOwner, 0, (char*)ray);
    TtcRayCast_CastThatRay(nOwner, 0, ray, res);
    char* pHit = *(char**)&res[8];
    if (pHit == 0)
    {
        *pFill = 0;
        *(float*)((char*)pFill + 0x20) = g_af82C626B0[0x14 / 4];
        return 0;
    }
    int nRet = TtcRayCast_FillInResults((char*)res, pHit, (char*)pFill, 0);
    if (pTri)
    {
        void* pShape = *(void**)pHit;
        int nType = ((int(*)(void*))((int*)*(int**)pShape)[2])(pShape);
        if (nType == 0x18)
        {
            float tmp[0x20];
            pTri[0] = 1;
            char* pMesh = *(char**)pHit;
            char* pT = ((char*(*)(void*, int, void*))((int*)**(int***)(pMesh + 0xC))[0x28 / 4])(*(void**)(pMesh + 0xC), *(int*)&res[4], tmp);
            void* pXform = *(void**)(pHit + 8);
            for (int i = 1; i <= 3; i++)
            {
                __declspec(align(16)) float v[4];
                for (int k = 0; k < 4; k++)
                    v[k] = ((float*)(pT + 0x10 * i))[k];
                sub_829A23B8(v, pXform, v);
                ((float*)(pTri + 0x10 * i))[0] = v[0];
                ((float*)(pTri + 0x10 * i))[1] = v[1];
                ((float*)(pTri + 0x10 * i))[2] = v[2];
            }
        }
        else
            pTri[0] = 0;
    }
    return nRet;
}

extern int sub_824E57D8(void* pShape, int nKey);   // retail 824E57D8 (index into the mesh table)
extern const float g_af835D9430[3];                // retail 835D9430: default vec3
extern const float g_af82D00628[3];                // retail 82D00628: vec3 for shape type 2
extern long long* sub_8213BD00(long long* pOut, void* pArg, int nArg);   // retail 8213BD00

// True when the sub-shape table (count +0x48, 0x10-byte entries at +0x44 of the base) holds an entry whose first word equals nValue.
static bool RayShapeTableHas(char* pShape, unsigned nValue)
{
    char* pBase = pShape + *(int*)(pShape + 0x10);
    int nCount = *(int*)(pBase + 0x48);
    unsigned* pEntry = *(unsigned**)(pBase + 0x44);
    for (int i = 0; i < nCount; i++, pEntry += 4)
    {
        if (*pEntry == nValue)
            return true;
    }
    return false;
}

// retail 82494FA8 (profiler zone "TtcRayCast::FillInResults"): converts a raw cast result (pRes: +0 position, +0x10 body id, +0x14 fraction)
// plus its hit record pHit into the caller's block pOut (+0 hit target, +0x10 position, +0x20 fraction) and, when pVec is given, the surface
// vector for the hit. Returns whether a hit target was found.
int TtcRayCast_FillInResults(char* pRes, char* pHit, char* pOut, float* pVec)
{
    Profiler_PushZone("TtcRayCast::FillInResults");
    *(float*)(pOut + 0x10) = *(float*)(pRes + 0);
    *(float*)(pOut + 0x14) = *(float*)(pRes + 4);
    *(float*)(pOut + 0x18) = *(float*)(pRes + 8);
    *(int*)pOut = 0;
    *(float*)(pOut + 0x20) = *(float*)(pRes + 0x14);
    int nShapeType = (signed char)pHit[0x18];
    void* pObj = *(void**)pHit;
    int nType = ((int(*)(void*))((int*)*(int**)pObj)[2])(pObj);
    long long aTmp[2];
    const float* pSrc = 0;
    if (nType == 0x18)
    {
        if (RayShapeTableHas(pHit, 0))
            *(char**)pOut = (char*)(int)*sub_8213BD00(aTmp, pHit + *(int*)(pHit + 0x10), 0);
        char* pTarget = *(char**)pOut;
        if (pVec != 0 && pTarget != 0)
        {
            char* pMesh = ((char*(*)(void*))((int*)*(int**)pTarget)[0x1EC / 4])(pTarget);
            int nIdx = sub_824E57D8(pHit, *(int*)(pRes + 0x10));
            pSrc = (const float*)(*(char**)(*(char**)(pMesh + 8) + 0x18) + nIdx * 12);
        }
    }
    else if (nShapeType == 1)
    {
        if (RayShapeTableHas(pHit, 3))
            *(int*)pOut = 0;   // ORIGINAL QUIRK: a tag-3 entry clears the target, the lookup below may set it again
        if (RayShapeTableHas(pHit, 0))
            *(char**)pOut = (char*)(int)*sub_8213BD00(aTmp, pHit + *(int*)(pHit + 0x10), 0);
        if (pVec != 0)
        {
            char* pTarget = *(char**)pOut;
            if (pTarget == 0)
                pSrc = g_af835D9430;
            else
                pSrc = ((const float*(*)(char*, char*, int))((int*)*(int**)pTarget)[0x1F4 / 4])(pTarget, pHit, *(int*)(pRes + 0x10));
        }
    }
    else if (nShapeType == 2)
    {
        if (RayShapeTableHas(pHit, 0))
        {
            *(char**)pOut = (char*)(int)*sub_8213BD00(aTmp, pHit + *(int*)(pHit + 0x10), 0);
            if (pVec != 0)
                pSrc = g_af82D00628;
        }
    }
    if (pSrc != 0)
    {
        pVec[0] = pSrc[0]; pVec[1] = pSrc[1]; pVec[2] = pSrc[2];
    }
    Profiler_PushZone(g_sZoneEnd_82089B7C);
    return *(int*)pOut != 0;
}

static void RayCross(float* pOut, const float* a, const float* b)
{
    pOut[0] = a[1] * b[2] - a[2] * b[1];
    pOut[1] = a[2] * b[0] - a[0] * b[2];
    pOut[2] = a[0] * b[1] - a[1] * b[0];
    pOut[3] = 0.0f;
}

static void RayNormalize(float* p)
{
    float fLen2 = p[0] * p[0] + p[1] * p[1] + p[2] * p[2];
    if (fLen2 == 0.0f)
    {
        p[0] = p[1] = p[2] = p[3] = 0.0f;   // VMX select: zero-length stays zero
        return;
    }
    float fInv = 1.0f / sqrtf(fLen2);
    p[0] *= fInv; p[1] *= fInv; p[2] *= fInv;
}

static float RayDot3(const float* a, const float* b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// retail 82495E38 - PROVISIONAL name: precomputes the edge planes of a triangle (corners at pTri+0x10/+0x20/+0x30) into the scratch record
// pRec: +0x50 face normal, +0x70/+0x80/+0x90 normalised edge-plane normals, +0x60/+0xA0/+0xA4/+0xA8 plane offsets.
void TtcRayCast_BuildTriangleRecord_82495E38(char* pRec, char* pTri)
{
    const float* A = (const float*)(pTri + 0x10);
    const float* B = (const float*)(pTri + 0x20);
    const float* C = (const float*)(pTri + 0x30);
    float e1[4], c[4], d[4];
    for (int i = 0; i < 3; i++)
    {
        e1[i] = A[i] - B[i];
        c[i] = C[i] - B[i];
        d[i] = C[i] - A[i];
    }
    e1[3] = c[3] = d[3] = 0.0f;
    float* pN = (float*)(pRec + 0x50);
    float* pE1 = (float*)(pRec + 0x70);
    float* pE2 = (float*)(pRec + 0x80);
    float* pE3 = (float*)(pRec + 0x90);
    RayCross(pN, e1, c);   RayNormalize(pN);
    RayCross(pE1, e1, pN); RayNormalize(pE1);
    RayCross(pE2, pN, c);  RayNormalize(pE2);
    RayCross(pE3, d, pN);  RayNormalize(pE3);
    *(float*)(pRec + 0x60) = RayDot3(A, pN);
    *(float*)(pRec + 0xA0) = RayDot3(A, pE1);
    *(float*)(pRec + 0xA4) = RayDot3(B, pE2);
    *(float*)(pRec + 0xA8) = RayDot3(C, pE3);
}

extern float g_f82071EEC;   // retail 82071EEC (820722CC - 0x3E0): parallel-ray epsilon

// retail 82495FE0 - PROVISIONAL name: intersects the ray pOrigin + t * pDir (t <= fMaxDist) with the triangle record built by
// TtcRayCast_BuildTriangleRecord_82495E38. Returns the hit fraction t / fMaxDist, or 1.0 on a miss (parallel, behind, beyond fMaxDist or outside an edge plane).
float TtcRayCast_IntersectTriangleRecord_82495FE0(char* pRec, const float* pOrigin, const float* pDir, float fMaxDist)
{
    const float* pN = (const float*)(pRec + 0x50);
    float fDenom = RayDot3(pDir, pN);
    float t = (*(float*)(pRec + 0x60) - RayDot3(pN, pOrigin)) * (1.0f / fDenom);
    float p[4];
    for (int i = 0; i < 3; i++)
        p[i] = pDir[i] * t + pOrigin[i];
    p[3] = 0.0f;
    int nMiss = 0;
    nMiss += (RayDot3((const float*)(pRec + 0x70), p) > *(float*)(pRec + 0xA0));
    nMiss += (RayDot3((const float*)(pRec + 0x80), p) > *(float*)(pRec + 0xA4));
    nMiss += (RayDot3((const float*)(pRec + 0x90), p) > *(float*)(pRec + 0xA8));
    nMiss += (g_f82071EEC > (fDenom < 0 ? -fDenom : fDenom));
    nMiss += (t > fMaxDist);
    if (nMiss > 0)
        return g_af820722CC[0];
    return t * (1.0f / fMaxDist);
}

// One 0x30-byte query-input record of the static table at retail 835CE240 (initialised on first use).
struct sRayQueryIn
{
    float m_Vec[8];     // +0x00..+0x1C
    char m_bFlag;       // +0x20
    char m_Pad21[3];
    int m_nValue;       // +0x24
    char m_Unknown28[8];
    sRayQueryIn()
    {
        for (int k = 0; k < 8; ++k)
            m_Vec[k] = g_f820ED650;
        m_bFlag = 0;
        m_nValue = 0;
    }
};

// One 0x40-byte query-output record of the static table at retail 835CBCC0 (vtable 820B4B98; destroyed via atexit 82B5DF48).
struct sRayQueryOut
{
    virtual ~sRayQueryOut() {}
    float m_Unknown04;      // +0x04
    float m_Unknown08[2];
    float m_Pos[4];         // +0x10
    float m_Unknown20;
    float m_Frac;           // +0x24
    char m_Unknown28[8];
    int m_nHits;            // +0x30
    char m_Unknown34[0x0C];
    sRayQueryOut()
    {
        m_Pos[0] = m_Pos[1] = m_Pos[2] = g_f820ED650;
        m_Pos[3] = g_f820ED650;
        m_Frac = g_af820722CC[0];
        m_Unknown04 = g_af820722CC[0];
        m_nHits = 0;
    }
};

extern char** g_ppTlsBlock_r13;                 // retail r13-relative thread block: +4 holds the scratch-stack object (cur +0x20, end +0x28/+0x2C)
extern void sub_82978748(void* pDesc, void* pWorld, void* pIn, int nIn, void* pShapeBuf, void* pWorld2, void* pOut, int nOutStride);
extern void* g_vtbl_820B807C[];

// retail 82495B10 - PROVISIONAL name: casts up to 8 query records (0x30 bytes each from pIn+0x10, origin pFrom) against the shape pShape through
// the world's query object, into static scratch tables, then resolves every output record into the static table at 82E4A340.
void TtcRayCast_CastShapeBatch_82495B10(char* pShape, const float* pFrom, char* pIn)
{
    char* pWorld = (char*)g_n82DE3EEC;
    int nSize = (*(int(**)(char*))(*(char**)*(char**)(pWorld + 0x64) + 0x3C))(*(char**)(pWorld + 0x64));
    char* pTls = *(char**)((char*)g_ppTlsBlock_r13 + 4);
    unsigned nAlloc = ((unsigned)nSize + 0x10) & ~0xFu;
    char* pBuf;
    if (*(unsigned*)(pTls + 0x20) + nAlloc <= *(unsigned*)(pTls + 0x2C))
    {
        pBuf = *(char**)(pTls + 0x20);
        *(unsigned*)(pTls + 0x20) += nAlloc;
    }
    else
        pBuf = (*(char*(**)(char*))(*(char**)pTls + 0xC))(pTls);
    {
        char* pQ = *(char**)(pWorld + 0x64);
        (*(void(**)(char*, char*, char*))(*(char**)pQ + 0x40))(pQ, pShape, pBuf);
    }
    static sRayQueryIn s_aIn[0x96];
    static sRayQueryOut s_aOut[0x96];
    char desc[0x98];
    memset(desc, 0, sizeof(desc));
    *(void***)(desc) = g_vtbl_820B807C;
    for (int k = 0; k < 8; ++k)
    {
        const float* pS = (const float*)(pIn + 0x10 + 0x30 * k);
        sRayQueryIn& rIn = s_aIn[k];
        rIn.m_Vec[0] = pFrom[0];
        rIn.m_Vec[1] = pFrom[1];
        rIn.m_Vec[2] = pFrom[2];
        rIn.m_Vec[4] = pS[0];
        rIn.m_Vec[5] = pS[1];
        rIn.m_Vec[6] = pS[2];
        s_aOut[k].m_nHits = 0;
        s_aOut[k].m_Frac = g_af820722CC[0];
        s_aOut[k].m_Unknown04 = g_af820722CC[0];
        int nFlag = *(const int*)(pS + 3);
        if (nFlag != 0)
        {
            rIn.m_nValue = nFlag;
            rIn.m_bFlag = 1;
        }
        else
            rIn.m_bFlag = 0;
    }
    {
        char* pHelper = (char*)g_n82DE3EE8;
        *(int*)(pHelper + 0xA4) = 0;
        sub_8248C0B0(pHelper);
        pHelper[0xB9] = 1;
        *(int*)(pHelper + 0xA0) = 0;
        *(int*)(pHelper + 0x9C) = 0;
        sub_82978748(desc, *(char**)(pWorld + 0x64), s_aIn, 8, pBuf, *(char**)(pWorld + 0x78), s_aOut, 0x40);
        pHelper[0xB9] = 0;
        *(int*)(pHelper + 0xA0) = 0;
        *(int*)(pHelper + 0x9C) = 0;
        sub_8248B660(pHelper);
    }
    *(char**)(pTls + 0x20) = pBuf;
    if (pBuf == *(char**)(pTls + 0x28))
        (*(void(**)(char*, char*))(*(char**)pTls + 0x10))(pTls, pBuf);
    extern char g_aResolved_82E4A340[];
    for (int k = 0; k < 8; ++k)
        TtcRayCast_ResolveHit_82493F00(s_aOut[k].m_Pos, g_aResolved_82E4A340 + 0x30 * k);
}

// Helper of TtcRayCast_CastTriangleBatch_824955A8: true if any 0x10-byte entry of the hit list (count at +0x48, entries at +0x44) has a non-null first word.
static bool RayHitListHasEntry(char* pList)
{
    int nCount = *(int*)(pList + 0x48);
    if (nCount > 0)
    {
        char* pE = *(char**)(pList + 0x44);
        for (int j = 0; j < nCount; ++j, pE += 0x10)
            if (*(int*)pE != 0)
                return true;
    }
    return false;
}

// retail 824955A8 - PROVISIONAL name: for nCount query rays (0x30-byte records in pIn) refreshes the 0xB0-byte triangle records of pTri:
// intersects the cached triangle first, else casts against the world and rebuilds the record from the hit shape. Returns 0 when a ray finds nothing.
int TtcRayCast_CastTriangleBatch_824955A8(char* pIn, unsigned int nCount, char* pTri, int nOwner, int nArg)
{
    __declspec(align(16)) float ray[8];
    char flags[8];
    static sRayScratchRec s_aScratch[0x96];
    ray[0] = ray[1] = ray[2] = ray[3] = g_f820ED650;
    ray[4] = ray[5] = ray[6] = ray[7] = g_f820ED650;
    flags[0] = 0;
    *(int*)(flags + 4) = 0;
    float fOne = g_af820722CC[0];
    int n = (int)(nCount & 0xFFFF);
    for (int k = 0; k < n; ++k)
    {
        char* pRec = pIn + 0x30 * k;
        char* pT = pTri + 0xB0 * k;           // r27
        char* pFlag28 = pT + 0x40;            // r31 + 0x28
        float* pR = (float*)pRec;
        ray[0] = pR[0]; ray[1] = pR[1]; ray[2] = pR[2];
        ray[4] = pR[4]; ray[5] = pR[5]; ray[6] = pR[6];
        s_aScratch[k].m_nHits = 0;
        s_aScratch[k].m_Fraction = fOne;
        int nFlag = *(int*)(pR + 8);
        *(int*)(flags + 4) = nFlag;
        flags[0] = (nFlag != 0);
        float fHit = fOne;
        bool bFresh = true;
        if (*pT != 0)
        {
            if (*pFlag28 == 0)
            {
                TtcRayCast_BuildTriangleRecord_82495E38(pT, pT);
                *pFlag28 = 1;
            }
            float d[4], dir[4];
            for (int l = 0; l < 4; ++l)
                d[l] = pR[4 + l] - pR[l];
            float fLenSq = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            float fLen = sqrtf(fLenSq);
            float fInv = fOne / fLen;
            for (int l = 0; l < 4; ++l)
                dir[l] = d[l] * fInv;
            fHit = TtcRayCast_IntersectTriangleRecord_82495FE0(pT, pR, dir, fLen);
            TtcRayCast_RegisterTriangleEdges_824954E8(pT, 0xFFFFFFFF);
            if (fHit < fOne)
            {
                float vA[4], vB[4];
                for (int l = 0; l < 4; ++l) { vA[l] = pR[l]; vB[l] = pR[4 + l]; }
                sub_829F1768(g_n82D1CB5C, vB, vA, 0xFFFFFFFF, 0);
                bFresh = false;
            }
        }
        if (bFresh)
        {
            *pT = 0;
            *pFlag28 = 0;
            float vA[4], vB[4];
            for (int l = 0; l < 4; ++l) { vA[l] = pR[l]; vB[l] = pR[4 + l]; }
            sub_829F1768(g_n82D1CB5C, vB, vA, 0xFF000000, 0);
            // retail stores the query mask word 0x21004850 into the ray descriptor at +0x24 (frame 0x84 of the descriptor at 0x60)
            *(unsigned*)(flags + 4) = 0x21004850;
            TtcRayCast_CastThatRay(nOwner, nArg, ray, &s_aScratch[k]);
            if (s_aScratch[k].m_nHits == 0)
            {
                *(unsigned*)(flags + 4) = 0x48100;
                TtcRayCast_CastThatRay(nOwner, nArg, ray, &s_aScratch[k]);
            }
            else
            {
                char* pHit = (char*)s_aScratch[k].m_nHits;
                char* pList = pHit + *(int*)(pHit + 0x10);
                if (RayHitListHasEntry(pList))
                {
                    long long nTmp;
                    sub_8213BD00(&nTmp, pList, 0);
                }
            }
        }
        if (s_aScratch[k].m_nHits == 0)
        {
            if (fHit >= fOne)
            {
                pTri[0xB0 * k] = 0;
                pTri[0xB0 * k + 0x40] = 0;
                return 0;
            }
            continue;
        }
        char* pHit = (char*)s_aScratch[k].m_nHits;
        char* pShape = *(char**)pHit;
        int nType = (*(int(**)(char*))(*(char**)pShape + 8))(pShape);
        if (nType == 0x18)
        {
            float* pOut = (float*)(pT + 0x10);
            float vTmp[4];
            *pT = 1;
            *pFlag28 = 0;
            char* pObj = *(char**)(*(char**)pHit + 0xC);
            char* pXf = (*(char*(**)(char*, int, char*))(*(char**)pObj + 0x28))(pObj, *(int*)((char*)&s_aScratch[k] + 0x10), (char*)vTmp);
            char* pBody = *(char**)(pHit + 8);
            for (int c = 0; c < 3; ++c)
            {
                float v[4];
                memcpy(v, pXf + 0x10 * (c + 1), 16);
                sub_829A23B8(v, pBody, v);
                pOut[c * 3 + 0] = v[0];
                pOut[c * 3 + 1] = v[1];
                pOut[c * 3 + 2] = v[2];
            }
            TtcRayCast_RegisterTriangleEdges_824954E8(pT, 0xFF000000);
        }
        else
        {
            char* pList = pHit + *(int*)(pHit + 0x10);
            if (RayHitListHasEntry(pList))
            {
                long long nTmp;
                sub_8213BD00(&nTmp, pList, 0);
            }
            *pT = 0;
            *pFlag28 = 0;
        }
    }
    return 1;
}

// retail 8247FB80 / 8247FB98: slots 2 and 4 of the sRayQueryOut vtable 820B4B98 (PROVISIONAL names).
void sRayQueryOut_Slot2_8247FB80(char* pThis)
{
    *(float*)(pThis + 4) = 0.0f;
    *(unsigned char*)(pThis + 8) = 1;
}

void sRayQueryOut_Slot4_8247FB98(char* pThis)
{
    *(float*)(pThis + 4) = 1.0f;
    *(unsigned char*)(pThis + 8) = 0;
}

// retail 82979278: ray-hit collector vtable 820B4B98 slot 0 (PROVISIONAL name): keeps the closest hit and the
// root of the hit body's parent chain.
void sRayHitCollector_Slot0_82979278(char* pThis, char* pBody, const char* pHit)
{
    if (*(const float*)(pHit + 0x14) < *(float*)(pThis + 0x24))
    {
        *(__vector4*)(pThis + 0x10) = *(const __vector4*)pHit;
        *(int*)(pThis + 0x20) = *(const int*)(pHit + 0x10);
        *(float*)(pThis + 0x24) = *(const float*)(pHit + 0x14);
        char* pRoot = pBody;
        while (*(char**)(pRoot + 0xC))
            pRoot = *(char**)(pRoot + 0xC);
        *(char**)(pThis + 0x30) = pRoot;
        *(float*)(pThis + 4) = *(const float*)(pHit + 0x14);
    }
}

extern void* g_vtUnknown820B807C[];
extern void sub_829785E0(void* pCollector, void* pWorld, void* pInput, int nFilter, int nFlags, void* pExtra);

struct sRayCollector82980770
{
    void** pVTable;
    char m_Unknown4[0x40 - 4];
    int n40;
    int n44;
};

// retail 82980770 (PROVISIONAL name; TtcRayCast): casts with a local collector.
void cRayCast_Cast_82980770(char* pThis, void* pInput, void* pExtra)
{
    sRayCollector82980770 collector;
    collector.n40 = 0;
    collector.pVTable = g_vtUnknown820B807C;
    collector.n44 = 0;
    sub_829785E0(&collector, *(void**)(pThis + 0x64), pInput, *(int*)(pThis + 0x78), 0, pExtra);
}
