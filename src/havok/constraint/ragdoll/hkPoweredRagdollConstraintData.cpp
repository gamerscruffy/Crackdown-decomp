// hkdynamics/constraint/bilateral/ragdoll/hkPoweredRagdollConstraintData.cpp (owner evidenced by the class-registration
// code for vtable 8204DC5C).
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>

extern void* hkRagdollConstraintData_Ctor_829A4D30(char* pThis); // retail 829A4D30: hkRagdollConstraintData constructor
extern void* g_vtbl_8204DC5C[];
extern const float g_f82000A90;

// retail 829A5808 (PROVISIONAL name): constructor; motors disabled, identity target frame
__declspec(noinline) void* hkPoweredRagdollConstraintData_Ctor_829A5808(char* pThis)
{
    hkRagdollConstraintData_Ctor_829A4D30(pThis);
    __vector4 v;
    float* pFrame = (float*)(pThis + 0xA0);
    *(void**)pThis = g_vtbl_8204DC5C;
    float fOne = g_f82000A90;
    *(pThis + 0x90) = 1;
    *(int*)(pThis + 0xD0) = 0;
    *(int*)(pThis + 0xD4) = 0;
    *(int*)(pThis + 0xD8) = 0;
    __vector4 z = __vxor(v, v);
    __stvx(z, pFrame, 0);
    __stvx(z, pFrame + 4, 0);
    __stvx(z, pFrame + 8, 0);
    pFrame[0] = fOne;
    pFrame[5] = fOne;
    pFrame[10] = fOne;
    return pThis;
}

extern void* g_vtbl_820E5958[]; // hkBaseObject vtable

struct hkRefCounted
{
    virtual void DeleteThis(int nFlags);
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            --m_referenceCount;
            if (m_referenceCount == 0)
                DeleteThis(1);
        }
    }
};


// retail 829A5898 (PROVISIONAL name): destructor
void hkPoweredRagdollConstraintData_Dtor_829A5898(char* pThis)
{
    *(void**)pThis = g_vtbl_8204DC5C;
    char* pD0 = *(char**)(pThis + 0xD0);
    if (pD0)
        ((hkRefCounted*)pD0)->removeReference();
    char* pD4 = *(char**)(pThis + 0xD4);
    if (pD4)
        ((hkRefCounted*)pD4)->removeReference();
    char* pD8 = *(char**)(pThis + 0xD8);
    if (pD8)
        ((hkRefCounted*)pD8)->removeReference();
    *(void**)pThis = g_vtbl_820E5958;
}

// retail 829A5998: vtable 8204DC5C slot 8 (PROVISIONAL name): constraint info.
void hkPoweredRagdollConstraintData_Slot8_829A5998(void*, unsigned int* pInfo)
{
    pInfo[0] = 0;
    pInfo[2] = 0xA8;
    pInfo[1] = 0x150;
    pInfo[3] = 9;
}
