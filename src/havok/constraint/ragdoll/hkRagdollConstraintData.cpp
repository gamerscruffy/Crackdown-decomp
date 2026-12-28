// hkdynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.cpp (owner evidenced by the class-registration callback
// 829A52E0, which constructs through 829A5250 and vtable 8204DC10).
#include <ppcintrinsics.h>
#include <vectorintrinsics.h>

extern const float g_f82000A90;
extern const float g_f82000A94;
extern const float g_f8204DC0C;
extern const float g_f8204A41C;
extern const float g_f8204DC08;
extern const float g_f8204DC04;

struct sFinishFlag_829A5250 { int m_finishing; };
extern void* g_vtbl_8204DC10[];
extern float sub_823177A8(float f);
extern float sub_829A4CD8(float f);

// retail 829A5250 (PROVISIONAL name): finish-loaded-object constructor; converts the limits of old-format data once
__declspec(noinline) void* hkRagdollConstraintData_FinishCtor_829A5250(void* pMem, sFinishFlag_829A5250 flag)
{
    char* pThis = (char*)pMem;
    *(void**)pThis = g_vtbl_8204DC10;
    *(short*)(pThis + 6) = 1;
    if (flag.m_finishing)
    {
        bool bConverted = *(signed char*)(pThis + 0xC) != 0;
        if (!bConverted)
        {
            *(signed char*)(pThis + 0xC) = 1;
            *(float*)(pThis + 0x70) = sub_823177A8(*(float*)(pThis + 0x70));
            *(float*)(pThis + 0x78) = sub_829A4CD8(*(float*)(pThis + 0x78));
            *(float*)(pThis + 0x74) = sub_829A4CD8(*(float*)(pThis + 0x74));
        }
    }
    return pThis;
}

// retail 829A4D30 (PROVISIONAL name): default constructor; default limits, zeroed pivots and axes
__declspec(noinline) void* hkRagdollConstraintData_Ctor_829A4D30(char* pThis)
{
    *(float*)(pThis + 0x70) = g_f82000A90;
    *(short*)(pThis + 6) = 1;
    *(void**)pThis = g_vtbl_8204DC10;
    *(float*)(pThis + 0x74) = g_f8204DC0C;
    *(float*)(pThis + 0x78) = g_f8204A41C;
    *(float*)(pThis + 0x7C) = g_f8204DC08;
    *(float*)(pThis + 0x80) = g_f8204DC04;
    *(float*)(pThis + 0x84) = g_f82000A94;
    float* p1 = (float*)(pThis + 0x10);
    float* p2 = (float*)(pThis + 0x20);
    float* p3 = (float*)(pThis + 0x30);
    float* p4 = (float*)(pThis + 0x40);
    float* p5 = (float*)(pThis + 0x50);
    float* p6 = (float*)(pThis + 0x60);
    __vector4 v1 = __lvx(p1, 0);
    v1 = __vxor(v1, v1);
    __stvx(v1, p1, 0);
    __vector4 v2 = __lvx(p2, 0);
    v2 = __vxor(v2, v2);
    __stvx(v2, p2, 0);
    __vector4 v3 = __lvx(p3, 0);
    v3 = __vxor(v3, v3);
    __stvx(v3, p3, 0);
    __vector4 v4 = __lvx(p4, 0);
    v4 = __vxor(v4, v4);
    __stvx(v4, p4, 0);
    __vector4 v5 = __lvx(p5, 0);
    v5 = __vxor(v5, v5);
    __stvx(v5, p5, 0);
    __vector4 v6 = __lvx(p6, 0);
    v6 = __vxor(v6, v6);
    __stvx(v6, p6, 0);
    *(pThis + 0xC) = 1;
    return pThis;
}

// retail 829A4C88: vtable 8204DC10 slot 8 (PROVISIONAL name): constraint info.
void hkRagdollConstraintData_Slot8_829A4C88(void*, unsigned int* pInfo)
{
    pInfo[0] = 0;
    pInfo[2] = 0x6C;
    pInfo[1] = 0x150;
    pInfo[3] = 9;
}
