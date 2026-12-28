// hkMoppBvTreeShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "MoppShape" string (82047B78).
// Layout: mesh shape pointer +0x0C, MOPP code object pointer +0x10 (byte size at +0x24 of that object).

extern const char Glob_82047B78[]; // "MoppShape"
extern const char Glob_82047B70[]; // "Mesh"
extern const char Glob_82047B68[]; // "Mopp"

// retail 8295BBB0
void hkMoppBvTreeShape_Accept_8295BBB0(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_82047B78, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_82047B70, 1, *(int*)(pThis + 0xC));
    char* pMopp = *(char**)(pThis + 0x10);
    ((void (*)(void*, const char*, int, void*, int, int))(*(void***)pVisitor)[1])(pVisitor, Glob_82047B68, 1, pMopp,
        *(int*)(pMopp + 0x24), 0);
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

#include <xtl.h>
#include <xboxmath.h>

extern const float Glob_82000A94;  // w component constant
extern const float Glob_82035CE8;  // numerator of the MOPP extent (divided by the MOPP scale)
void sub_829A9D98(void* pBounds, void* pMopp, void* pClamped, void* pOut); // MOPP AABB query (arity 4)

// retail 8295B8E0: builds the MOPP bounds (origin at mopp+0x10, extent = const / scale at mopp+0x1C), clamps the input
// AABB (pAabb[0] = min, pAabb[1] = max) to them and runs the MOPP query with the clamped box.
void hkMoppBvTreeShape_QueryAabb_8295B8E0(char* pThis, const __vector4* pAabb, void* pOut)
{
    char* pMopp = *(char**)(pThis + 0x10);
    __vector4 vOrigin = *(const __vector4*)(pMopp + 0x10);
    float fExtent = Glob_82035CE8 / *(float*)(pMopp + 0x1C);
    __vector4 vExt = XMVectorSet(fExtent, fExtent, fExtent, Glob_82000A94);
    __vector4 vBounds[2];
    vBounds[0] = vOrigin;
    vBounds[1] = XMVectorAdd(vOrigin, vExt);
    __vector4 vClamped[2];
    vClamped[0] = XMVectorMax(vBounds[0], pAabb[0]);
    vClamped[1] = XMVectorMin(vBounds[1], pAabb[1]);
    sub_829A9D98(vBounds, pMopp, vClamped, pOut);
}

extern char Vtbl_82047B34[];            // hkMoppBvTreeShape vtable (PROVISIONAL; slot 1 = PoolDeletingDtor_8295BCD8)
extern void sub_8295B768(void* pThis);  // retail 8295B768 (base destructor body)

// retail 8295B868 (PROVISIONAL name): destructor body; installs the vtable, releases the MOPP code object at +0x10
// (reference count short at +6), then runs the base destructor body.
void hkMoppBvTreeShape_DtorBody_8295B868(char* pThis)
{
    *(char**)pThis = Vtbl_82047B34;
    char* pMopp = *(char**)(pThis + 0x10);
    if (*(unsigned short*)(pMopp + 4) != 0)
    {
        short nRef = (short)(*(short*)(pMopp + 6) - 1);
        *(short*)(pMopp + 6) = nRef;
        if (nRef == 0)
            ((void (*)(void*, int))(*(void***)pMopp)[0])(pMopp, 1);
    }
    sub_8295B768(pThis);
}

#include "../hkMonitorStream.h"

struct hkMoppRayVm // local ray-cast virtual machine; only the two cleared words are modeled
{
    char m_Unknown00[0x40];
    int m_Unknown40;
    int m_Unknown44;
    char m_Unknown48[0x70 - 0x48];
};

extern void sub_829AADB8(void* pRet, hkMoppRayVm* pVm, void* pCollection, void* pCode, void* pInput, void* pOutput);
extern void sub_829AAED8(hkMoppRayVm* pVm, void* pCollection, void* pCode, void* pInput, void* pCdBody, void* pCollector);

// retail 8295B9D8 (PROVISIONAL name): castRay
void* hkMoppBvTreeShape_CastRay_8295B9D8(void* pRet, char* pThis, void* pInput, void* pOutput)
{
    hkMonitorStream_AddTimerCommand("TtrcMopp");
    hkMoppRayVm vm;
    vm.m_Unknown40 = 0;
    vm.m_Unknown44 = 0;
    sub_829AADB8(pRet, &vm, *(void**)(pThis + 0xC), *(void**)(pThis + 0x10), pInput, pOutput);
    hkMonitorStream_AddTimerCommand("Et");
    return pRet;
}

// retail 8295BAC8 (PROVISIONAL name): castRay with collector
void hkMoppBvTreeShape_CastRayWithCollector_8295BAC8(char* pThis, void* pInput, void* pCdBody, void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtrcMopp");
    hkMoppRayVm vm;
    vm.m_Unknown40 = 0;
    vm.m_Unknown44 = 0;
    sub_829AAED8(&vm, *(void**)(pThis + 0xC), *(void**)(pThis + 0x10), pInput, pCdBody, pCollector);
    hkMonitorStream_AddTimerCommand("Et");
}

extern char Vtbl_82047B0C[]; // base BvTree shape vtable

// retail 8295B800 (PROVISIONAL name): constructor body; stores the child shape (+0xC) and MOPP code (+0x10), adding a
// reference to each when it is reference counted (memory size short at +4 non-zero).
void hkMoppBvTreeShape_Ctor_8295B800(char* pThis, char* pShape, char* pMopp)
{
    *(char**)(pThis + 0xC) = pShape;
    *(short*)(pThis + 6) = 1;
    *(char**)pThis = Vtbl_82047B0C;
    *(int*)(pThis + 8) = 0;
    if (*(unsigned short*)(pShape + 4) != 0)
        *(short*)(pShape + 6) = (short)(*(unsigned short*)(pShape + 6) + 1);
    *(char**)(pThis + 0x10) = pMopp;
    *(char**)pThis = Vtbl_82047B34;
    if (*(unsigned short*)(pMopp + 4) != 0)
        *(short*)(pMopp + 6) = (short)(*(unsigned short*)(pMopp + 6) + 1);
}
