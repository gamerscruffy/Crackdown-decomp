// hkSphereSphereAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TtSphereSphere" timer string (82049830).
// A collision body holds the shape at +0 (radius at shape+0x0C) and the motion transform at +8 (translation +0x30).
#include <xtl.h>
#include <xboxmath.h>
#include "../../../hkMonitorStream.h"

static __forceinline void hkSphereSphereAgent_AddIfOverlapping(char** pCdBodyA, char** pCdBodyB, void* pCollector)
{
    __vector4 vDiff = __vsubfp(*(const __vector4*)(pCdBodyB[2] + 0x30), *(const __vector4*)(pCdBodyA[2] + 0x30));
    float fDistSq = XMVector3LengthSq(vDiff).x;
    float fRadius = *(float*)(pCdBodyB[0] + 0xC) + *(float*)(pCdBodyA[0] + 0xC);
    if (fDistSq < fRadius * fRadius)
        ((void (*)(void*, void*, void*))(*(void***)pCollector)[1])(pCollector, pCdBodyA, pCdBodyB);
}

// retail 82971668 (PROVISIONAL name): getPenetrations
void hkSphereSphereAgent_GetPenetrations_82971668(char* pThis, char** pCdBodyA, char** pCdBodyB, void* pInput, void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtSphereSphere");
    hkSphereSphereAgent_AddIfOverlapping(pCdBodyA, pCdBodyB, pCollector);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 82971790 (PROVISIONAL name): static getPenetrations
void hkSphereSphereAgent_StaticGetPenetrations_82971790(char** pCdBodyA, char** pCdBodyB, void* pInput, void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtSphereSphere");
    hkSphereSphereAgent_AddIfOverlapping(pCdBodyA, pCdBodyB, pCollector);
    hkMonitorStream_AddTimerCommand("Et");
}
