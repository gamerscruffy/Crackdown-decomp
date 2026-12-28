// hkShapeCollection (Havok 4.x) base-class queries, raw-offset style. Owner evidence: timer names
// "hkShapeCollection::getAabb" (82049BE8) / "hkShapeCollection::getMaximumProjection" in the functions themselves.
// Collection vtable slots used: 8 (0x20) = getFirstKey, 9 (0x24) = getNextKey, 10 (0x28) = getChildShape(key, buffer).
// Child shape vtable slots: 3 (0xC) = getAabb(transform, tolerance, out), 4 (0x10) = getMaximumProjection(direction).
#include <xtl.h>
#include <ppcintrinsics.h>
#include <xboxmath.h>

#include "../hkMonitorStream.h"

typedef void* (*GetChildShapeFn)(void* pThis, unsigned nKey, void* pBuffer);
typedef unsigned (*GetKeyFn)(void* pThis);
typedef unsigned (*GetNextKeyFn)(void* pThis, unsigned nKey);

// retail 82978D38 - hkShapeCollection::getAabb(transform, tolerance, out): out = union of all child AABBs
// (out[0] = min, out[1] = max; the first child is queried straight into out and then again inside the loop)
void hkShapeCollection_GetAabb_82978D38(void* pThis, const void* pTransform, float fTolerance, __vector4* pOut)
{
    hkMonitorStream_AddTimerCommand("TthkShapeCollection::getAabb");
    pOut[0] = XMVectorZero();
    pOut[1] = XMVectorZero();
    void** vt = *(void***)pThis;
    unsigned nKey = ((GetKeyFn)vt[0x20 / 4])(pThis);
    if (nKey != 0xFFFFFFFF)
    {
        char aBuffer[0x200];
        __vector4 aChild[2];
        void* pChild = ((GetChildShapeFn)vt[0x28 / 4])(pThis, nKey, aBuffer);
        ((void (*)(void*, const void*, float, void*))(*(void***)pChild)[0xC / 4])(pChild, pTransform, fTolerance, pOut);
        do
        {
            pChild = ((GetChildShapeFn)(*(void***)pThis)[0x28 / 4])(pThis, nKey, aBuffer);
            ((void (*)(void*, const void*, float, void*))(*(void***)pChild)[0xC / 4])(pChild, pTransform, fTolerance, aChild);
            pOut[0] = XMVectorMin(pOut[0], aChild[0]);
            pOut[1] = XMVectorMax(pOut[1], aChild[1]);
            nKey = ((GetNextKeyFn)(*(void***)pThis)[0x24 / 4])(pThis, nKey);
        } while (nKey != 0xFFFFFFFF);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 82978F08 - hkShapeCollection::getMaximumProjection(direction): largest child projection (starts at -FLT_MAX)
float hkShapeCollection_GetMaximumProjection_82978F08(void* pThis, const void* pDirection)
{
    hkMonitorStream_AddTimerCommand("TthkShapeCollection::getMaximumProjection");
    char aBuffer[0x200];
    float fMax = -3.4028234663852886e+38f;
    for (unsigned nKey = ((GetKeyFn)(*(void***)pThis)[0x20 / 4])(pThis); nKey != 0xFFFFFFFF;
         nKey = ((GetNextKeyFn)(*(void***)pThis)[0x24 / 4])(pThis, nKey))
    {
        void* pChild = ((GetChildShapeFn)(*(void***)pThis)[0x28 / 4])(pThis, nKey, aBuffer);
        float fProj = ((float (*)(void*, const void*))(*(void***)pChild)[0x10 / 4])(pChild, pDirection);
        if (fMax - fProj < 0.0f)
            fMax = fProj;
    }
    hkMonitorStream_AddTimerCommand("Et");
    return fMax;
}
