// hkConvexTranslateShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "CvxTranslate"
// string (820479B4). Same visitor pattern as hkConvexTransformShape.

extern const char Glob_820479B4[]; // "CvxTranslate"
extern const char Glob_820476E4[]; // child member name

// retail 8295A248
void hkConvexTranslateShape_Accept_8295A248(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_820479B4, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_820476E4, 1, *(int*)(pThis + 0x10));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

#include <xtl.h>
#include <xboxmath.h>

extern char Vtbl_820479C4[]; // hkConvexTranslateShape vtable (PROVISIONAL)
extern char Vtbl_820E5958[]; // base shape vtable

// retail 8295A358: destructor body (releases the child at +0x10, resets vtable to the base).
void hkConvexTranslateShape_Dtor_8295A358(char* pThis)
{
    *(char**)pThis = Vtbl_820479C4;
    char* pChild = *(char**)(pThis + 0x10);
    if (*(unsigned short*)(pChild + 4) != 0)
    {
        short nRef = (short)(*(short*)(pChild + 6) - 1);
        *(short*)(pChild + 6) = nRef;
        if (nRef == 0)
            ((void (*)(void*, int))(*(void***)pChild)[0])(pChild, 1);
    }
    *(char**)pThis = Vtbl_820E5958;
}

// retail 8295A3D0: child slot 4 (+0x10) result plus dot3(pDir, translation at +0x20).
float hkConvexTranslateShape_GetSupportDistance_8295A3D0(char* pThis, const __vector4* pDir)
{
    char* pChild = *(char**)(pThis + 0x10);
    float fChild = ((float (*)(void*, const __vector4*))(*(void***)pChild)[4])(pChild, pDir);
    return XMVector3Dot(*pDir, *(const __vector4*)(pThis + 0x20)).x + fChild;
}

// retail 8295A568: child slot 9 (+0x24) fills pOut, then the translation at +0x20 is added to it.
void hkConvexTranslateShape_GetSupportVertex_8295A568(char* pThis, const __vector4* pDir, __vector4* pOut)
{
    char* pChild = *(char**)(pThis + 0x10);
    ((void (*)(void*, const __vector4*, __vector4*))(*(void***)pChild)[9])(pChild, pDir, pOut);
    *pOut = XMVectorAdd(*pOut, *(const __vector4*)(pThis + 0x20));
}

// retail 8295A688: copies the child's vertices (child slot 8 = array, slot 7 = count) to pOut, each plus the
// translation at +0x20; returns pOut.
__vector4* hkConvexTranslateShape_GetVertices_8295A688(char* pThis, __vector4* pOut)
{
    char* pChild = *(char**)(pThis + 0x10);
    void** vt = *(void***)pChild;
    const __vector4* pSrc = ((const __vector4* (*)(void*))vt[8])(pChild);
    int nCount;
    ((void (*)(void*, int*))vt[7])(pChild, &nCount);
    __vector4* pDst = pOut;
    for (int i = 0; i < nCount; i++)
        *pDst++ = XMVectorAdd(pSrc[i], *(const __vector4*)(pThis + 0x20));
    return pOut;
}

// retail 8295A778: child getAabb (slot 3, args passed through), then shifts both AABB corners (pOut[0], pOut[1]) by
// the translation at +0x20 rotated by the three rows at pXform[0..2].
void hkConvexTranslateShape_GetAabb_8295A778(char* pThis, const __vector4* pXform, float fTol, __vector4* pOut)
{
    char* pChild = *(char**)(pThis + 0x10);
    ((void (*)(void*, const __vector4*, float, __vector4*))(*(void***)pChild)[3])(pChild, pXform, fTol, pOut);
    __vector4 vT = *(const __vector4*)(pThis + 0x20);
    __vector4 vRot = XMVectorAdd(XMVectorMultiply(pXform[0], XMVectorSplatX(vT)),
                     XMVectorAdd(XMVectorMultiply(pXform[1], XMVectorSplatY(vT)),
                                 XMVectorMultiply(pXform[2], XMVectorSplatZ(vT))));
    pOut[0] = XMVectorAdd(pOut[0], vRot);
    pOut[1] = XMVectorAdd(pOut[1], vRot);
}
