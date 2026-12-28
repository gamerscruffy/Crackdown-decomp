// hkutilities/actions/angulardashpot/hkAngularDashpotAction.cpp (owner evidenced by the class registration for
// vtable 8204EBAC).
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>

extern void sub_82AB1490(void* pThis, void* pEntityA, void* pEntityB, unsigned int nPriority); // retail 82AB1490: binary-action constructor
extern void CtorFill4F800000AndMemset(void* p);
extern void* g_vtbl_8204EBAC[];
extern const float g_f82000BA4;
extern const float g_f82000B8C;
extern const float g_f82000A90;

// retail 829DA048 (PROVISIONAL name): default constructor; identity target rotation
void* hkAngularDashpotAction_Ctor_829DA048(char* pThis, void* pEntityA, void* pEntityB, unsigned int nPriority)
{
    sub_82AB1490(pThis, pEntityA, pEntityB, nPriority);
    float* pRotation = (float*)(pThis + 0x20);
    *(void**)pThis = g_vtbl_8204EBAC;
    CtorFill4F800000AndMemset(pRotation);
    *(float*)(pThis + 0x30) = g_f82000BA4;
    *(float*)(pThis + 0x34) = g_f82000B8C;
    __vector4 v = __lvx(pRotation, 0);
    v = __vxor(v, v);
    __stvx(v, pRotation, 0);
    pRotation[3] = g_f82000A90;
    return pThis;
}
