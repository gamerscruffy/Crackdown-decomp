// hkMeshShape / hkConvexTransformShape serialization (Havok 4.x), raw-offset style.
#include <xtl.h>
#include <xboxmath.h>
// PROVISIONAL names from the class-name strings "MeshShape" (82047804) and "CvxTransform" (82047820).

extern const char Glob_82047804[]; // "MeshShape"
extern const char Glob_820477F8[]; // member name (array/count field)
extern const char Glob_82047820[]; // "CvxTransform"
extern const char Glob_820476E4[]; // member name (child pointer field)

typedef void (*PFN_MeshVisit)(void* pThis, const char* pName, int nFlag, void* pOwner);
typedef void (*PFN_MeshVisitArr)(void* pThis, const char* pName, int nFlag, int pData, int nUsedBytes, int nCapBytes);
typedef void (*PFN_MeshVisitVal)(void* pThis, const char* pName, int nFlag, int nValue);
typedef void (*PFN_MeshVoid)(void* pThis);

// retail 82958958: reports the class name, then (if the array flag bit 31 of +0x2C is clear) reports the
// 0x30-byte-element array (+0x24 / +0x28 / +0x2C & 0x3FFFFFFF), then calls slot 5.
void hkMeshShape_Accept_82958958(char* pThis, char* pVisitor)
{
    ((PFN_MeshVisit)(*(void***)pVisitor)[0])(pVisitor, Glob_82047804, 1, pThis);
    unsigned int uFlags = *(unsigned int*)(pThis + 0x2C);
    if ((uFlags & 0x80000000) == 0)
    {
        ((PFN_MeshVisitArr)(*(void***)pVisitor)[1])(pVisitor, Glob_820477F8, 1,
            *(int*)(pThis + 0x24), *(int*)(pThis + 0x28) * 0x30, (uFlags & 0x3FFFFFFF) * 0x30);
    }
    ((PFN_MeshVoid)(*(void***)pVisitor)[5])(pVisitor);
}

// retail 82958A28: reports the class name, the +0x10 member, then calls slot 5.
void hkConvexTransformShape_Accept_82958A28(char* pThis, char* pVisitor)
{
    ((PFN_MeshVisit)(*(void***)pVisitor)[0])(pVisitor, Glob_82047820, 1, pThis);
    ((PFN_MeshVisitVal)(*(void***)pVisitor)[2])(pVisitor, Glob_820476E4, 1, *(int*)(pThis + 0x10));
    ((PFN_MeshVoid)(*(void***)pVisitor)[5])(pVisitor);
}

extern const char Glob_82047830[]; // hkConvexTransformShape vtable (PROVISIONAL)
extern const char Glob_820E5958[]; // base shape vtable (PROVISIONAL)

// retail 82958AB8: destructor body. Releases the child shape at +0x10 (refcount short at +6, memSize short at +4),
// calling its vtbl[0](1) deleting-destructor when the count reaches zero, then resets the vtable to the base.
void hkConvexTransformShape_Dtor_82958AB8(char* pThis)
{
    *(const void**)pThis = Glob_82047830;
    char* pChild = *(char**)(pThis + 0x10);
    if (*(unsigned short*)(pChild + 4) != 0)
    {
        short nRef = (short)(*(short*)(pChild + 6) - 1);
        *(short*)(pChild + 6) = nRef;
        if (nRef == 0)
        {
            typedef void (*PFN_Del)(void* p, int nFlag);
            ((PFN_Del)(*(void***)pChild)[0])(pChild, 1);
        }
    }
    *(const void**)pThis = Glob_820E5958;
}

extern const char Glob_820477C4[]; // hkMeshShape vtable (PROVISIONAL)
extern const float Glob_82000A90;  // float constant splatted into the +0x10 vec4
void sub_82978AB8(void* pThis);    // base shape ctor (sets vtable 820476B4, refcount 1)

// retail 82958850: hkMeshShape deserialization-style init (sets vtable, optionally flags each 0x30-byte element).
void sub_82958850(unsigned* pOut, int a)
{
    *(short*)((char*)pOut + 6) = 1;
    *(const void**)pOut = Glob_820477C4;
    if (a == 0)
        return;
    int n = (int)pOut[10];
    if (n < 1)
        return;
    int off = 0;
    for (int i = 0; i < n; i++, off += 0x30) {
        char* p = (char*)pOut[9] + off + 0x11;
        if (*p == 0)
            *p = 1;
    }
}

// retail 829587C0: hkMeshShape constructor.
void* hkMeshShape_Ctor_829587C0(char* pThis, float fRadius, int nUnknown20)
{
    sub_82978AB8(pThis);
    *(const void**)pThis = Glob_820477C4;
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(unsigned int*)(pThis + 0x2C) = 0x80000000;
    float* pVec = (float*)(pThis + 0x10);
    float fSplat = Glob_82000A90;
    pVec[0] = pVec[1] = pVec[2] = pVec[3] = fSplat;
    *(int*)(pThis + 0x20) = nUnknown20;
    *(float*)(pThis + 0x30) = fRadius;
    return pThis;
}

// retail 82958C20: hkConvexTransformShape constructor (child shape, 4x4 matrix copied to +0x20..+0x5F).
void* hkConvexTransformShape_Ctor_82958C20(char* pThis, char* pChild, const __vector4* pMatrix)
{
    *(float*)(pThis + 0xC) = *(float*)(pChild + 0xC);
    *(short*)(pThis + 6) = 1;
    *(int*)(pThis + 8) = 0;
    *(const void**)pThis = Glob_82047830;
    *(char**)(pThis + 0x10) = pChild;
    __vector4* pDst = (__vector4*)(pThis + 0x20);
    pDst[0] = pMatrix[0];
    pDst[1] = pMatrix[1];
    pDst[2] = pMatrix[2];
    pDst[3] = pMatrix[3];
    if (*(unsigned short*)(pChild + 4) != 0)
        *(short*)(pChild + 6) = (short)(*(short*)(pChild + 6) + 1);
    return pThis;
}

// retail 82958D68: hkConvexTransformShape support distance along pDir. Rotates the direction into child space
// (rows at +0x20/+0x30/+0x40), asks the child's slot 4 (+0x10) for its support distance, scales the local vector by it,
// transforms back (translation row at +0x50) and returns dot3(result, pDir).
float hkConvexTransformShape_GetSupportDistance_82958D68(char* pThis, const __vector4* pDir)
{
    const __vector4* pRows = (const __vector4*)(pThis + 0x20);
    __vector4 vLocal = XMVectorSet(XMVector3Dot(pRows[0], *pDir).x,
                                   XMVector3Dot(pRows[1], *pDir).x,
                                   XMVector3Dot(pRows[2], *pDir).x, 0.0f);
    char* pChild = *(char**)(pThis + 0x10);
    typedef float (*PFN_Dist)(void* pChild, const __vector4* pLocal);
    float fDist = ((PFN_Dist)(*(void***)pChild)[4])(pChild, &vLocal);
    __vector4 vScaled = XMVectorMultiply(vLocal, XMVectorReplicate(fDist));
    __vector4 vWorld = XMVectorAdd(XMVectorMultiply(pRows[0], XMVectorSplatX(vScaled)),
                       XMVectorAdd(XMVectorMultiply(pRows[1], XMVectorSplatY(vScaled)),
                       XMVectorAdd(XMVectorMultiply(pRows[2], XMVectorSplatZ(vScaled)), pRows[3])));
    return XMVector3Dot(vWorld, *pDir).x;
}

#include <string.h>
void sub_829A2710(void* pOut, void* pIn, void* pMatrix); // transform helper (arity 3)

// retail 82958CE8: hkConvexTransformShape forwards a call to the child (slot 3, +0xC) with the argument
// transformed by the shape's matrix (+0x20) into a 0x30-byte scratch block (the 0x10 scratch is unused).
void hkConvexTransformShape_ForwardToChild_82958CE8(char* pThis, float fArg, void* pIn, void* pExtra)
{
    char scratch[0x30];
    char scratch2[0x10];
    memset(scratch, 0xFF, sizeof(scratch));
    memset(scratch2, 0xFF, sizeof(scratch2));
    sub_829A2710(scratch, pIn, pThis + 0x20);
    char* pChild = *(char**)(pThis + 0x10);
    typedef void (*PFN_Child)(void* pChild, void* pXform, float fArg, void* pExtra);
    ((PFN_Child)(*(void***)pChild)[3])(pChild, scratch, fArg, pExtra);
}

void sub_829A23B8(void* pOut, void* pArg, void* pIn); // transform helper (arity 3)
extern const float Glob_82000A94;

// PROVISIONAL name (class unknown, AABB-style min/max pair). retail 82958578: grows the AABB at pThis (min +0x00, max +0x10) by the point
// transform(pArg, pScale * pVec) computed with component-wise products (w = constant).
void hkAabb_IncludeScaledPoint_82958578(__vector4* pThis, void* pArg, const float* pVec, const float* pScale)
{
    __vector4 vTmp;
    __vector4 vOut;
    ((float*)&vTmp)[3] = Glob_82000A94;
    ((float*)&vTmp)[0] = pVec[0] * pScale[0];
    ((float*)&vTmp)[1] = pVec[1] * pScale[1];
    ((float*)&vTmp)[2] = pVec[2] * pScale[2];
    sub_829A23B8(&vOut, pArg, &vTmp);
    pThis[0] = XMVectorMin(pThis[0], vOut);
    pThis[1] = XMVectorMax(pThis[1], vOut);
}

// PROVISIONAL names (hkMeshShape: +0x20 = sub-part shift bits, +0x24 = sub-part array of 0x30-byte records, +0x28 = count).
// 829792D0 is an unknown triangle test helper (float arg at 82BA1EE8); it returns a pointer to a bool byte.
extern const float Glob_82BA1EE8;
char* sub_829792D0(void* pOut, void* pA, void* pB, void* pC, float fTol);

// retail 82958220: slot 10 (+0x28) fetches key 0's triangle; if the helper reports 1 return 0, else return slot 9 (+0x24)(0).
int hkMeshShape_FirstKey_82958220(char* pThis)
{
    char buf[0x1F0];
    void** vt = *(void***)pThis;
    char* pTri = ((char* (*)(void*, int, void*))vt[10])(pThis, 0, buf);
    char out[16];
    char* pRes = sub_829792D0(out, pTri + 0x10, pTri + 0x20, pTri + 0x30, Glob_82BA1EE8);
    if (*pRes == 1)
        return 0;
    return ((int (*)(void*, int))vt[9])(pThis, 0);
}

// retail 829582B8: scans forward from nKey through the triangles of each sub-part until the helper reports 1;
// returns that key, or -1 when the sub-parts are exhausted.
int hkMeshShape_NextKey_829582B8(char* pThis, unsigned int nKey)
{
    unsigned int nShift = *(unsigned int*)(pThis + 0x20);
    unsigned int nPart = nKey >> (32 - nShift);
    int nTri = (int)((0xFFFFFFFFu >> nShift) & nKey) + 1;
    unsigned int nOffset = nPart * 0x30;
    if (nTri >= *(int*)(*(char**)(pThis + 0x24) + nOffset + 0x18))
    {
        nPart++;
        if (nPart >= *(unsigned int*)(pThis + 0x28))
            return -1;
        nTri = 0;
    }
    for (;;)
    {
        unsigned int nNewKey = (nPart << (32 - *(unsigned int*)(pThis + 0x20))) | nTri;
        char buf[0x1F0];
        char* pTri = ((char* (*)(void*, unsigned int, void*))(*(void***)pThis)[10])(pThis, nNewKey, buf);
        char out[16];
        char* pRes = sub_829792D0(out, pTri + 0x10, pTri + 0x20, pTri + 0x30, Glob_82BA1EE8);
        if (*pRes == 1)
            return (int)nNewKey;
        nTri++;
        if (nTri >= *(int*)(*(char**)(pThis + 0x24) + nPart * 0x30 + 0x18))
        {
            nPart++;
            if (nPart >= *(unsigned int*)(pThis + 0x28))
                return -1;
            nTri = 0;
        }
    }
}

// retail 82959258: hkConvexTransformShape-style vertex fetch (child at +0x10, matrix at +0x20): transforms every child
// vertex by the matrix into pDst (keeping each vertex's w), returns pDst. Child slot 8 (+0x20) = vertex array,
// slot 7 (+0x1C) = vertex count (written through pointer).
__vector4* hkConvexTransformShape_GetVertices_82959258(char* pThis, __vector4* pDst)
{
    char* pChild = *(char**)(pThis + 0x10);
    void** vt = *(void***)pChild;
    __vector4* pSrc = ((__vector4* (*)(void*))vt[8])(pChild);
    int nCount;
    ((void (*)(void*, int*))vt[7])(pChild, &nCount);
    const __vector4* pRows = (const __vector4*)(pThis + 0x20);
    for (int i = 0; i < nCount; i++)
    {
        __vector4 v = pSrc[i];
        float fW = ((float*)&pSrc[i])[3];
        __vector4 r = XMVectorAdd(XMVectorMultiply(pRows[0], XMVectorSplatX(v)),
                      XMVectorAdd(XMVectorMultiply(pRows[1], XMVectorSplatY(v)),
                      XMVectorAdd(XMVectorMultiply(pRows[2], XMVectorSplatZ(v)), pRows[3])));
        pDst[i] = r;
        ((float*)&pDst[i])[3] = fW;
    }
    return pDst;
}

// retail 829591C0: transforms the child's vector (child slot 11 (+0x2C) writes it to a temp) by the matrix at +0x20
// (rotation rows + translation row) and stores it to pOut.
void hkConvexTransformShape_GetCentre_829591C0(char* pThis, __vector4* pOut)
{
    __vector4 vTmp;
    char* pChild = *(char**)(pThis + 0x10);
    ((void (*)(void*, __vector4*))(*(void***)pChild)[11])(pChild, &vTmp);
    const __vector4* pRows = (const __vector4*)(pThis + 0x20);
    __vector4 r = XMVectorAdd(XMVectorMultiply(pRows[0], XMVectorSplatX(vTmp)),
                  XMVectorAdd(XMVectorMultiply(pRows[1], XMVectorSplatY(vTmp)),
                              XMVectorMultiply(pRows[2], XMVectorSplatZ(vTmp))));
    *pOut = XMVectorAdd(r, pRows[3]);
}

// retail 82959130: asks the child (slot 10, +0x28) to fill pOut[nCount] (passing the incoming args through), then
// transforms each entry in place by the matrix at +0x20, preserving w.
void hkConvexTransformShape_GetVertexRange_82959130(char* pThis, int nArg, int nCount, __vector4* pOut)
{
    char* pChild = *(char**)(pThis + 0x10);
    ((void (*)(void*, int, int, __vector4*))(*(void***)pChild)[10])(pChild, nArg, nCount, pOut);
    const __vector4* pRows = (const __vector4*)(pThis + 0x20);
    do
    {
        __vector4 v = *pOut;
        float fW = ((float*)pOut)[3];
        __vector4 r = XMVectorAdd(XMVectorMultiply(pRows[0], XMVectorSplatX(v)),
                      XMVectorAdd(XMVectorMultiply(pRows[1], XMVectorSplatY(v)),
                      XMVectorAdd(XMVectorMultiply(pRows[2], XMVectorSplatZ(v)), pRows[3])));
        *pOut = r;
        ((float*)pOut)[3] = fW;
        pOut++;
    } while (--nCount > 0);
}

// retail 82959048: support vertex of the transformed shape. Rotates pDir into child space (dot with the matrix rows),
// asks the child (slot 9, +0x24) for its support vertex, transforms it back (keeping its w) and stores it to pOut.
void hkConvexTransformShape_GetSupportVertex_82959048(char* pThis, const __vector4* pDir, __vector4* pOut)
{
    const __vector4* pRows = (const __vector4*)(pThis + 0x20);
    __vector4 vLocal = XMVectorSet(XMVector3Dot(pRows[0], *pDir).x,
                                   XMVector3Dot(pRows[1], *pDir).x,
                                   XMVector3Dot(pRows[2], *pDir).x, 0.0f);
    __vector4 vSupport;
    char* pChild = *(char**)(pThis + 0x10);
    ((void (*)(void*, const __vector4*, __vector4*))(*(void***)pChild)[9])(pChild, &vLocal, &vSupport);
    float fW = ((float*)&vSupport)[3];
    __vector4 r = XMVectorAdd(XMVectorMultiply(pRows[0], XMVectorSplatX(vSupport)),
                  XMVectorAdd(XMVectorMultiply(pRows[1], XMVectorSplatY(vSupport)),
                  XMVectorAdd(XMVectorMultiply(pRows[2], XMVectorSplatZ(vSupport)), pRows[3])));
    *pOut = r;
    ((float*)pOut)[3] = fW;
}

// retail 82958A20 (PROVISIONAL name; hkConvexTransformShape vtable 82047834 slot 1): returns the shape type id 0xF.
int hkConvexTransformShape_RetShapeType_82958A20(char* pThis)
{
    return 0xF;
}

// retail 82958510 (PROVISIONAL name): looks up a per-triangle value for a shape key. The key's high bits (shift at +0x20)
// select a 0x30-byte sub-part (table at +0x24); the low bits index its index buffer (+0x1C, element stride +0x20; 8-bit
// indices when the byte at +0x11 is 1, otherwise 16-bit); the result is the int at (+0x24 buffer + stride(+0x28) * index).
int hkMeshShape_GetKeyValue_82958510(char* pThis, unsigned int nKey)
{
    unsigned int nShift = *(unsigned int*)(pThis + 0x20);
    unsigned int nLowMask = 0xFFFFFFFFu >> nShift;
    char* pPart = *(char**)(pThis + 0x24) + (nKey >> (32 - nShift)) * 0x30;
    unsigned int nIndexOff = *(unsigned int*)(pPart + 0x20) * (nKey & nLowMask);
    char* pIndexBase = *(char**)(pPart + 0x1C);
    unsigned int nIndex;
    if ((char)pPart[0x11] == 1)
        nIndex = *(unsigned char*)(pIndexBase + nIndexOff);
    else
        nIndex = *(unsigned short*)(pIndexBase + nIndexOff);
    return *(int*)(*(char**)(pPart + 0x24) + *(unsigned int*)(pPart + 0x28) * nIndex);
}

extern void sub_8294EB50(void* pArray, int nElementSize); // retail 8294EB50 (hkArray grow by one element)
extern char Glob_82D1BF00[];                              // retail 82D1BF00: empty-array sentinel stored into new sub-part buffers

// retail 829588B8 (PROVISIONAL name): appends a copy of the 0x30-byte sub-part *pSrc to the hkArray at +0x24 (data +0,
// size +4, capacity|flags +8); if the copy has no buffer at +0x1C it gets the sentinel buffer and flag 1 at +0x2C.
void hkMeshShape_AddSubpart_829588B8(char* pThis, const void* pSrc)
{
    char* pArray = pThis + 0x24;
    if (*(int*)(pArray + 4) == (int)(*(unsigned int*)(pArray + 8) & 0x3FFFFFFF))
        sub_8294EB50(pArray, 0x30);
    int nSize = *(int*)(pArray + 4);
    char* pNew = *(char**)pArray + nSize * 0x30;
    *(int*)(pArray + 4) = nSize + 1;
    memcpy(pNew, pSrc, 0x30);
    if (*(int*)(pNew + 0x1C) == 0)
    {
        *(int*)(pNew + 0x2C) = 1;
        *(char**)(pNew + 0x24) = Glob_82D1BF00;
        *(char**)(pNew + 0x1C) = Glob_82D1BF00;
    }
}

extern const float Glob_820477C0;           // retail 820477C0: AABB min initial value
extern const float g_fBoxMaxInit_820ED660;  // retail 820ED660: AABB max initial value

// retail 82958620 (PROVISIONAL name): hkMeshShape getAabb. Starts from an empty box (min = 820477C0, max = 820ED660),
// grows it by every triangle corner of every sub-part (+0x24 array of 0x30-byte records, count +0x28) via
// hkAabb_IncludeScaledPoint_82958578 using the scale vec4 at +0x10, then expands both corners by (radius +0x30 + fTol).
void hkMeshShape_GetAabb_82958620(char* pThis, void* pArg, float fTol, __vector4* pOut)
{
    __vector4 vMin;
    float* pMin = (float*)&vMin;
    pMin[0] = pMin[1] = pMin[2] = Glob_820477C0;
    pMin[3] = Glob_82000A94;
    __vector4 vMax;
    float* pMax = (float*)&vMax;
    pMax[0] = pMax[1] = pMax[2] = g_fBoxMaxInit_820ED660;
    pMax[3] = Glob_82000A94;
    pOut[0] = vMin;
    pOut[1] = vMax;

    int nParts = *(int*)(pThis + 0x28);
    for (int iPart = 0; iPart < nParts; iPart++)
    {
        char* pPart = *(char**)(pThis + 0x24) + iPart * 0x30;
        int nTris = *(int*)(pPart + 0x18);
        for (int iTri = 0; iTri < nTris; iTri++)
        {
            char* pIdx = *(char**)(pPart + 0xC) + iTri * *(int*)(pPart + 0x14);
            int nVertStride = *(int*)(pPart + 4);
            char* pVerts = *(char**)pPart;
            unsigned int i0, i1, i2;
            if ((char)pPart[0x10] == 1)
            {
                i0 = ((unsigned short*)pIdx)[0];
                i1 = ((unsigned short*)pIdx)[1];
                i2 = ((unsigned short*)pIdx)[2];
            }
            else
            {
                i0 = ((unsigned int*)pIdx)[0];
                i1 = ((unsigned int*)pIdx)[1];
                i2 = ((unsigned int*)pIdx)[2];
            }
            hkAabb_IncludeScaledPoint_82958578(pOut, pArg, (const float*)(pVerts + i0 * nVertStride), (const float*)(pThis + 0x10));
            hkAabb_IncludeScaledPoint_82958578(pOut, pArg, (const float*)(pVerts + i1 * nVertStride), (const float*)(pThis + 0x10));
            hkAabb_IncludeScaledPoint_82958578(pOut, pArg, (const float*)(pVerts + i2 * nVertStride), (const float*)(pThis + 0x10));
        }
    }
    __vector4 vRad = XMVectorReplicate(*(float*)(pThis + 0x30) + fTol);
    pOut[0] = XMVectorSubtract(pOut[0], vRad);
    pOut[1] = XMVectorAdd(pOut[1], vRad);
}

// retail 829789E8: vtable 820476B4 slot 7 (PROVISIONAL name): counts the shape keys (first key vt+0x20,
// next key vt+0x24).
int hkMeshShape_Slot7_829789E8(void* pThis)
{
    typedef int (*tFirst)(void*);
    typedef int (*tNext)(void*, int);
    int nCount = 0;
    for (int nKey = ((tFirst)(*(void***)pThis)[0x20 / 4])(pThis); nKey != -1;
         nKey = ((tNext)(*(void***)pThis)[0x24 / 4])(pThis, nKey))
        ++nCount;
    return nCount;
}

// retail 82978A58: vtable 820476B4 slot 1 (PROVISIONAL name).
void hkMeshShape_Slot1_82978A58(void* pThis, void* pWriter)
{
    typedef void (*tBegin)(void*, const char*, int, void*);
    typedef void (*tEnd)(void*);
    ((tBegin)(*(void***)pWriter)[0])(pWriter, "Collection", 1, pThis);
    ((tEnd)(*(void***)pWriter)[0x14 / 4])(pWriter);
}
