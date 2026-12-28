// hkBvShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "BvShape" string (820478D0).
// Same visitor pattern as hkConvexTransformShape: class name, child pointer at +0x10, then slot 5.

extern const char Glob_820478D0[]; // "BvShape"
extern const char Glob_820476E4[]; // child member name

// retail 829593C0
void hkBvShape_Accept_829593C0(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_820478D0, 1, pThis);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_820476E4, 1, *(int*)(pThis + 0x10));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

// retail 829593B8 (PROVISIONAL name): returns the shape type id 0x16.
int hkBvShape_RetShapeType_829593B8(char* pThis)
{
    return 0x16;
}
#include "../hkMonitorStream.h"

struct hkBvShapeChildBody
{
    void* m_pShape;           // +0x0
    unsigned int m_nShapeKey; // +0x4
    void* m_pMotion;          // +0x8
    const void* m_pParent;    // +0xC
};

// retail 82959520 (PROVISIONAL name): castRay; forwarded to the child shape at +0x10
void* hkBvShape_CastRay_82959520(void* pRet, char* pThis, void* pInput, void* pOutput)
{
    hkMonitorStream_AddTimerCommand("TtrcBvShape");
    void* pChild = *(void**)(pThis + 0x10);
    ((void (*)(void*, void*, void*, void*))(*(void***)pChild)[0x14 / 4])(pRet, pChild, pInput, pOutput);
    hkMonitorStream_AddTimerCommand("Et");
    return pRet;
}

// retail 82959600 (PROVISIONAL name): castRay with collector; the child gets its own collision body
void hkBvShape_CastRayWithCollector_82959600(char* pThis, void* pInput, char** pCdBody, void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtrcBvShape");
    hkBvShapeChildBody body;
    body.m_pParent = pCdBody;
    body.m_pMotion = pCdBody[2];
    void* pChild = *(void**)(pThis + 0x10);
    body.m_pShape = pChild;
    body.m_nShapeKey = (unsigned int)pCdBody[1];
    ((void (*)(void*, void*, void*, void*))(*(void***)pChild)[0x18 / 4])(pChild, pInput, &body, pCollector);
    hkMonitorStream_AddTimerCommand("Et");
}
