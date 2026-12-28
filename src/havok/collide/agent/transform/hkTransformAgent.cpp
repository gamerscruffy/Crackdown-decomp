// hkTransformAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TtTransform" timer strings (82049424).
// Body A is an hkTransformShape: child shape at +0x0C, child transform at +0x20.
#include "../../../hkMonitorStream.h"

struct hkTransformAgentChildBody
{
    void* m_pShape;           // +0x0
    unsigned int m_nShapeKey; // +0x4
    void* m_pMotion;          // +0x8
    const void* m_pParent;    // +0xC
};

struct __declspec(align(16)) hkTransformAgentTransform
{
    float m_afRotation[12];    // +0x0
    float m_afTranslation[4];  // +0x30
};

extern void sub_8294E030(void* pDst, int nValue, int nBytes);
extern void sub_829A2710(void* pOut, const void* pParentTransform, const void* pChildTransform); // transform product

#define HK_TRANSFORM_AGENT_BODY(pCdBodyA)                                  \
    char* pShape = (pCdBodyA)[0];                                          \
    hkTransformAgentTransform xform;                                       \
    sub_8294E030(xform.m_afRotation, 0xFF, 0x30);                          \
    sub_8294E030(xform.m_afTranslation, 0xFF, 0x10);                       \
    sub_829A2710(&xform, (pCdBodyA)[2], pShape + 0x20);                    \
    hkTransformAgentChildBody body;                                        \
    body.m_pParent = (pCdBodyA);                                           \
    body.m_pMotion = &xform;                                               \
    body.m_pShape = *(void**)(pShape + 0xC);                               \
    body.m_nShapeKey = (unsigned int)(pCdBodyA)[1]

// retail 8296A6C8 (PROVISIONAL name)
void hkTransformAgent_Slot4_8296A6C8(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    void* pAgent = *(void**)(pThis + 0xC);
    ((void (*)(void*, void*, void*, void*, void*, void*))(*(void***)pAgent)[4])(pAgent, &body, pArg1, pArg2, pArg3, pArg4);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296A818 (PROVISIONAL name): static query; dispatches on the child's and body B's shape types
void hkTransformAgent_StaticQuery99C_8296A818(char** pCdBodyA, char** pCdBodyB, char** pInput, void* pArg1, void* pArg2)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    int nTypeA = ((int (*)(void*))(*(void***)body.m_pShape)[2])(body.m_pShape);
    char* pShapeB = pCdBodyB[0];
    int nTypeB = ((int (*)(void*))(*(void***)pShapeB)[2])(pShapeB);
    char* pDispatch = pInput[0];
    int nAgent = (unsigned char)pDispatch[nTypeA * 32 + nTypeB + 0x190];
    ((void (*)(void*, void*, void*, void*, void*))*(void**)(pDispatch + nAgent * 0x14 + 0x99C))(&body, pCdBodyB, pInput, pArg1, pArg2);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296A9A8 (PROVISIONAL name)
void hkTransformAgent_Slot3_8296A9A8(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    void* pAgent = *(void**)(pThis + 0xC);
    ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[3])(pAgent, &body, pArg1, pArg2, pArg3);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296AAF0 (PROVISIONAL name): static query; dispatches on the child's and body B's shape types
void hkTransformAgent_StaticQuery998_8296AAF0(char** pCdBodyA, char** pCdBodyB, char** pInput, void* pArg1)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    int nTypeA = ((int (*)(void*))(*(void***)body.m_pShape)[2])(body.m_pShape);
    char* pShapeB = pCdBodyB[0];
    int nTypeB = ((int (*)(void*))(*(void***)pShapeB)[2])(pShapeB);
    char* pDispatch = pInput[0];
    int nAgent = (unsigned char)pDispatch[nTypeA * 32 + nTypeB + 0x190];
    ((void (*)(void*, void*, void*, void*))*(void**)(pDispatch + nAgent * 0x14 + 0x998))(&body, pCdBodyB, pInput, pArg1);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296AC78 (PROVISIONAL name): the timer is closed before the child call
void hkTransformAgent_Slot2_8296AC78(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    hkMonitorStream_AddTimerCommand("Et");
    void* pAgent = *(void**)(pThis + 0xC);
    ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[2])(pAgent, &body, pArg1, pArg2, pArg3);
}

// retail 8296ADC0 (PROVISIONAL name): static query; dispatches on the child's and body B's shape types
void hkTransformAgent_StaticQuery994_8296ADC0(char** pCdBodyA, char** pCdBodyB, char** pInput, void* pArg1)
{
    hkMonitorStream_AddTimerCommand("TtTransform");
    HK_TRANSFORM_AGENT_BODY(pCdBodyA);
    int nTypeA = ((int (*)(void*))(*(void***)body.m_pShape)[2])(body.m_pShape);
    char* pShapeB = pCdBodyB[0];
    int nTypeB = ((int (*)(void*))(*(void***)pShapeB)[2])(pShapeB);
    char* pDispatch = pInput[0];
    int nAgent = (unsigned char)pDispatch[nTypeA * 32 + nTypeB + 0x190];
    ((void (*)(void*, void*, void*, void*))*(void**)(pDispatch + nAgent * 0x14 + 0x994))(&body, pCdBodyB, pInput, pArg1);
    hkMonitorStream_AddTimerCommand("Et");
}
