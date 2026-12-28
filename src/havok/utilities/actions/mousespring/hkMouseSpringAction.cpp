// hkutilities/actions/mousespring/hkMouseSpringAction.cpp (Havok SDK layout; owner evidenced by the class-registration
// destroy callback 829DB6C8 constructing through 829DB658, which installs vtable 8204ECF8).
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>

extern void sub_8298C6C8(void* pThis, void* pEntity, int nPriority); // retail 8298C6C8: hkUnaryAction constructor
extern void* g_vtbl_8204ECF8[];
extern const float g_f820ED650;
extern const float g_f82000BAC;
extern const float g_f8200197C;
extern const float g_f820EE188;
extern const float g_f82001C08;

__forceinline void hkMouseSpringAction_FillVector(float* pV, float f) // hkVector4 default fill
{
    pV[0] = f;
    pV[1] = f;
    pV[2] = f;
    pV[3] = f;
}

struct sFinishFlag_829DB658 { int m_finishing; };

// retail 829DB658 (PROVISIONAL name): finish-loaded-object constructor
__declspec(noinline) void* hkMouseSpringAction_FinishCtor_829DB658(void* pMem, sFinishFlag_829DB658 flag)
{
    char* pThis = (char*)pMem;
    sub_8298C6C8(pThis, 0, 0);
    float f = g_f820ED650;
    *(void**)pThis = g_vtbl_8204ECF8;
    hkMouseSpringAction_FillVector((float*)(pThis + 0x20), f);
    hkMouseSpringAction_FillVector((float*)(pThis + 0x30), f);
    return pThis;
}

// retail 829DB6E0 (PROVISIONAL name): constructor with default spring parameters
__declspec(noinline) void* hkMouseSpringAction_Ctor_829DB6E0(char* pThis, void* pEntity)
{
    sub_8298C6C8(pThis, pEntity, 0);
    float f = g_f820ED650;
    *(void**)pThis = g_vtbl_8204ECF8;
    float* pPos = (float*)(pThis + 0x20);
    float* pMouse = (float*)(pThis + 0x30);
    hkMouseSpringAction_FillVector(pPos, f);
    hkMouseSpringAction_FillVector(pMouse, f);
    *(float*)(pThis + 0x40) = g_f82000BAC;
    *(float*)(pThis + 0x44) = g_f8200197C;
    *(float*)(pThis + 0x48) = g_f820EE188;
    *(float*)(pThis + 0x4C) = g_f82001C08;
    __vector4 v = __lvx(pPos, 0);
    __stvx(__vxor(v, v), pPos, 0);
    __vector4 w = __lvx(pMouse, 0);
    __stvx(__vxor(w, w), pMouse, 0);
    return pThis;
}

// retail 829DB798 (PROVISIONAL name): constructor from the grab point, mouse position and spring parameters
__declspec(noinline) void* hkMouseSpringAction_Ctor_829DB798(char* pThis, const float* pPositionInRbLocal, const float* pMousePosition,
    float fSpringDamping, float fSpringElasticity, float fObjectMaxForce, void* pEntity)
{
    sub_8298C6C8(pThis, pEntity, 0);
    *(void**)pThis = g_vtbl_8204ECF8;
    __stvx(__lvx(pPositionInRbLocal, 0), pThis + 0x20, 0);
    __stvx(__lvx(pMousePosition, 0), pThis + 0x30, 0);
    *(float*)(pThis + 0x40) = fSpringDamping;
    *(float*)(pThis + 0x44) = fSpringElasticity;
    *(float*)(pThis + 0x4C) = fObjectMaxForce;
    *(float*)(pThis + 0x48) = g_f820EE188;
    return pThis;
}

#include <xtl.h>

extern void** g_pHkMemory82D1AEE8;   // retail 82D1AEE8

struct sHkArray829DB9A8 { void** m_pData; int m_nSize; };


// retail 829DB9A8: hkMouseSpringAction vtable 8204ECF8 slot 6 (PROVISIONAL name): clone onto a new entity.
char* hkMouseSpringAction_Clone_829DB9A8(const char* pThis, const sHkArray829DB9A8* pEntities, const sHkArray829DB9A8* pPhantoms)
{
    if (pEntities->m_nSize != 1 || pPhantoms->m_nSize != 0)
        return 0;
    char* pNew = (char*)(*(void* (**)(void*, int, int))(*(char**)g_pHkMemory82D1AEE8 + 0x10))(g_pHkMemory82D1AEE8, 0x50, 0x26);
    *(unsigned short*)(pNew + 4) = 0x50;
    pNew = (char*)hkMouseSpringAction_Ctor_829DB6E0(pNew, pEntities->m_pData[0]);
    __stvx(__lvx(pThis, 0x20), pNew, 0x20);
    __stvx(__lvx(pThis, 0x30), pNew, 0x30);
    *(float*)(pNew + 0x40) = *(const float*)(pThis + 0x40);
    *(float*)(pNew + 0x44) = *(const float*)(pThis + 0x44);
    *(float*)(pNew + 0x48) = *(const float*)(pThis + 0x48);
    *(float*)(pNew + 0x4C) = *(const float*)(pThis + 0x4C);
    *(int*)(pNew + 0x10) = *(const int*)(pThis + 0x10);
    return pNew;
}
