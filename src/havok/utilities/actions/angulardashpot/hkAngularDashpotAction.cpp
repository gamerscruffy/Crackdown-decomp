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

#include <xtl.h>

extern void** g_pHkMemory82D1AEE8;   // retail 82D1AEE8

struct sHkArray829DA368 { void** m_pData; int m_nSize; };

// retail 829DA368: hkAngularDashpotAction vtable 8204EBAC slot 6 (PROVISIONAL name): clone onto two new entities.
char* hkAngularDashpotAction_Clone_829DA368(const char* pThis, const sHkArray829DA368* pEntities, const sHkArray829DA368* pPhantoms)
{
    if (pEntities->m_nSize != 2 || pPhantoms->m_nSize != 0)
        return 0;
    char* pNew = (char*)(*(void* (**)(void*, int, int))(*(char**)g_pHkMemory82D1AEE8 + 0x10))(g_pHkMemory82D1AEE8, 0x40, 0x26);
    *(unsigned short*)(pNew + 4) = 0x40;
    pNew = (char*)hkAngularDashpotAction_Ctor_829DA048(pNew, pEntities->m_pData[0], pEntities->m_pData[1], *(const unsigned*)(pThis + 0x10));
    __stvx(__lvx(pThis, 0x20), pNew, 0x20);
    *(float*)(pNew + 0x30) = *(const float*)(pThis + 0x30);
    *(float*)(pNew + 0x34) = *(const float*)(pThis + 0x34);
    return pNew;
}

extern void sub_8294EB50(void* pArray, int nElemSize); // retail 8294EB50 (hkArray grow)

struct sHkPtrArray82AB1598 { void** m_pData; int m_nSize; unsigned int m_nCapacityAndFlags; };

// retail 82AB1598: hkAngularDashpotAction vtable 8204EBAC slot 3 (PROVISIONAL name): collects the two entities.
void hkAngularDashpotAction_Slot3_82AB1598(const char* pThis, sHkPtrArray82AB1598* pOut)
{
    if (pOut->m_nSize == (int)(pOut->m_nCapacityAndFlags & 0x3FFFFFFF))
        sub_8294EB50(pOut, 4);
    pOut->m_pData[pOut->m_nSize] = *(void* const*)(pThis + 0x18);
    if (++pOut->m_nSize == (int)(pOut->m_nCapacityAndFlags & 0x3FFFFFFF))
        sub_8294EB50(pOut, 4);
    pOut->m_pData[pOut->m_nSize] = *(void* const*)(pThis + 0x1C);
    ++pOut->m_nSize;
}
