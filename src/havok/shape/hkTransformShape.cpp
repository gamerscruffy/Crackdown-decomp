// hkTransformShape serialization (Havok 4.x), raw-offset style. Name from the "TransformShp" string (82047DF0).
#include <xtl.h>
#include <xboxmath.h>

extern const char Glob_82047DF0[]; // "TransformShp"
extern const char Glob_82047DE4[]; // "ChildShape"

// retail 8295E070
void hkTransformShape_Accept_8295E070(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047DF0, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_82047DE4, 1, *(int*)(pThis + 0x0C));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

extern void* sub_8294E030(void* dst, int val, unsigned n); // memset
extern void sub_829A28F0(void* pDst, void* pSrc);
void sub_829A2710(void* pOut, void* pIn, void* pMatrix); // transform helper (arity 3; same signature as hkMeshShape.cpp)
extern char Vtbl_82047E00[];
extern void** g_pUnknown82D1AEE8; // retail 82D1AEE8: the Havok allocator

// retail 8295E068 (PROVISIONAL name): returns the shape type id 0x19.
int hkTransformShape_RetShapeType_8295E068(char* pThis)
{
    return 0x19;
}

// retail 8295E178 (PROVISIONAL name): pool free of a 0x24-byte object (allocator slot 5: ptr, refcount word, size).
void hkTransformShape_Free_8295E178(char* pThis)
{
    ((void (*)(void*, void*, unsigned short, int))(*(void***)g_pUnknown82D1AEE8)[5])(g_pUnknown82D1AEE8, pThis, *(unsigned short*)(pThis + 4), 0x24);
}

// retail 8295E2A0 (PROVISIONAL name): copies the 4x vec4 transform into +0x20 and hands (this + 0x10, this + 0x20)
// to sub_829A28F0.
void hkTransformShape_SetTransform_8295E2A0(char* pThis, const __vector4* pXform)
{
    __vector4* pDst = (__vector4*)(pThis + 0x20);
    pDst[0] = pXform[0];
    pDst[1] = pXform[1];
    pDst[2] = pXform[2];
    pDst[3] = pXform[3];
    sub_829A28F0(pThis + 0x10, pDst);
}
extern char Vtbl_820E5958[];

// retail 8295E100
void hkTransformShape_Dtor_8295E100(char* pThis)
{
    *(void**)pThis = Vtbl_82047E00;
    char* child = *(char**)(pThis + 0xC);
    if (*(unsigned short*)(child + 4)) {
        short rc = (short)(*(short*)(child + 6) - 1);
        *(short*)(child + 6) = rc;
        if (rc == 0)
            ((void (*)(void*, int))(*(void***)child)[0])(child, 1);
    }
    *(void**)pThis = Vtbl_820E5958;
}

// retail 8295E2E8
char* hkTransformShape_Ctor_8295E2E8(char* pThis, char* pChild, const __vector4* arg)
{
    *(char**)(pThis + 0xC) = pChild;
    *(void**)pThis = Vtbl_82047E00;
    *(short*)(pThis + 6) = 1;
    *(int*)(pThis + 8) = 0;
    sub_8294E030(pThis + 0x10, 0xFF, 0x10);
    sub_8294E030(pThis + 0x20, 0xFF, 0x30);
    sub_8294E030(pThis + 0x50, 0xFF, 0x10);
    hkTransformShape_SetTransform_8295E2A0(pThis, arg);
    char* c = *(char**)(pThis + 0xC);
    if (*(unsigned short*)(c + 4))
        *(short*)(c + 6) = (short)(*(short*)(c + 6) + 1);
    return pThis;
}

// retail 8295E388 (PROVISIONAL name): getAabb; builds the combined 3x4 transform of pXform and the one at +0x20
// (sub_829A2710) and forwards to the child's slot 3 (+0xC).
void hkTransformShape_GetAabb_8295E388(char* pThis, const __vector4* pXform, float fTol, __vector4* pOut)
{
    __vector4 vCombined[3];
    __vector4 vTemp;
    sub_8294E030(vCombined, 0xFF, 0x30);
    sub_8294E030(&vTemp, 0xFF, 0x10);
    sub_829A2710(vCombined, (void*)pXform, pThis + 0x20);
    char* pChild = *(char**)(pThis + 0xC);
    ((void (*)(void*, const __vector4*, float, __vector4*))(*(void***)pChild)[3])(pChild, vCombined, fTol, pOut);
}
