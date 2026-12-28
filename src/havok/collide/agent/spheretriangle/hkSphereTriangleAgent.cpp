// hkSphereTriangleAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TtSphereTri" timer string (82049930).
#include <xtl.h>
#include <xboxmath.h>
#include "../../../hkMonitorStream.h"

struct hkClosestPointTriangleResult
{
    __vector4 m_vHit;      // +0x0
    float m_fDistance;     // +0x10
};

extern const __vector4 g_vUnknown8204D990; // retail 8204D990 (fills w of the local-space point)
extern void sub_829B7820(const __vector4* pPoint, const void* pVertices, void* pCache, hkClosestPointTriangleResult* pOut);

// retail 829732C0 (PROVISIONAL name): getPenetrations; body A is the sphere, body B the triangle
void hkSphereTriangleAgent_GetPenetrations_829732C0(char* pThis, char** pCdBodyA, char** pCdBodyB, void* pInput,
    void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtSphereTri");
    const __vector4* pMotionB = (const __vector4*)pCdBodyB[2];
    char* pShapeB = pCdBodyB[0];
    char* pShapeA = pCdBodyA[0];
    __vector4 vDiff = __vsubfp(*(const __vector4*)(pCdBodyA[2] + 0x30), pMotionB[3]);
    __vector4 vX = __vmsum3fp(pMotionB[0], vDiff);
    __vector4 vY = __vmsum3fp(pMotionB[1], vDiff);
    __vector4 vZ = __vmsum3fp(pMotionB[2], vDiff);
    __vector4 vLocal = __vmrghw(__vmrghw(vX, vZ), __vmrghw(vY, g_vUnknown8204D990));
    hkClosestPointTriangleResult result;
    sub_829B7820(&vLocal, pShapeB + 0x10, pThis + 0x10, &result);
    if (result.m_fDistance < *(float*)(pShapeB + 0xC) + *(float*)(pShapeA + 0xC))
        ((void (*)(void*, void*, void*))(*(void***)pCollector)[1])(pCollector, pCdBodyA, pCdBodyB);
    hkMonitorStream_AddTimerCommand("Et");
}
