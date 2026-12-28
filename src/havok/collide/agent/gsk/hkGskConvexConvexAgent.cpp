// hkGskConvexConvexAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TtGsk" timer string (82049F40).
#include <xtl.h>
#include <xboxmath.h>
#include "../../../hkMonitorStream.h"

struct __declspec(align(16)) hkGskTransform
{
    float m_afRotation[12];    // +0x0
    float m_afTranslation[4];  // +0x30
};

struct hkGskInput
{
    const hkGskTransform* m_pTransform; // +0x0 (body B relative to body A)
    const void* m_pTransformA;          // +0x4
    const void* m_pShapeA;              // +0x8
    const void* m_pShapeB;              // +0xC
    float m_fTolerance;                 // +0x10
};

struct hkGskCdPointEvent
{
    __vector4 m_vPosition; // +0x0
    __vector4 m_vNormal;   // +0x10
    char** m_pCdBodyA;     // +0x20
    char** m_pCdBodyB;     // +0x24
};

extern void sub_8294E030(void* pDst, int nValue, int nBytes);
extern void sub_829A27B0(void* pOut, const void* pTransformA, const void* pTransformB);
extern int sub_829B2438(const hkGskInput* pInput, void* pCache, __vector4* pNormal, __vector4* pPoint); // 0 on a hit

// retail 8297CCB8 (PROVISIONAL name): getClosestPoints; the simplex cache is at +0xC
void hkGskConvexConvexAgent_GetClosestPoints_8297CCB8(char* pThis, char** pCdBodyA, char** pCdBodyB, const float* pCollisionInput,
    void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtGsk");
    hkGskTransform xform;
    sub_8294E030(xform.m_afRotation, 0xFF, 0x30);
    sub_8294E030(xform.m_afTranslation, 0xFF, 0x10);
    sub_829A27B0(&xform, pCdBodyA[2], pCdBodyB[2]);
    hkGskInput input;
    input.m_fTolerance = pCollisionInput[2];
    input.m_pShapeA = pCdBodyA[0];
    input.m_pShapeB = pCdBodyB[0];
    input.m_pTransformA = pCdBodyA[2];
    input.m_pTransform = &xform;
    __vector4 vNormal;
    __vector4 vPoint;
    if (sub_829B2438(&input, pThis + 0xC, &vNormal, &vPoint) == 0)
    {
        hkGskCdPointEvent event;
        event.m_pCdBodyA = pCdBodyA;
        event.m_vPosition = vPoint;
        event.m_pCdBodyB = pCdBodyB;
        event.m_vNormal = vNormal;
        ((void (*)(void*, const hkGskCdPointEvent*))(*(void***)pCollector)[1])(pCollector, &event);
    }
    hkMonitorStream_AddTimerCommand("Et");
}
