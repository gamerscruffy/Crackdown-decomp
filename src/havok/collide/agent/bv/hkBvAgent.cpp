// hkBvAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TthkBvAgent" timer strings (82048FEC).
#include "../../../hkMonitorStream.h"

struct hkBvAgentChildBody
{
    void* m_pShape;           // +0x0
    unsigned int m_nShapeKey; // +0x4
    void* m_pMotion;          // +0x8
    const void* m_pParent;    // +0xC
};

// retail 82960588 (PROVISIONAL name): forwards to the child agent at +0xC with body A replaced by the bounded child
void hkBvAgent_ProcessChild_82960588(char* pThis, char** pCdBodyA, void* pArg2, void* pArg3, void* pArg4)
{
    hkMonitorStream_AddTimerCommand("TthkBvAgent");
    hkBvAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    body.m_nShapeKey = (unsigned int)pCdBodyA[1];
    body.m_pShape = *(void**)(pCdBodyA[0] + 0xC);
    void* pAgent = *(void**)(pThis + 0xC);
    ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[2])(pAgent, &body, pArg2, pArg3, pArg4);
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 82960680 (PROVISIONAL name): static query; dispatches on the bounded child's and body B's shape types
void hkBvAgent_StaticQueryChild_82960680(char** pCdBodyA, char** pCdBodyB, char** pInput, void* pCollector)
{
    hkMonitorStream_AddTimerCommand("TthkBvAgent");
    hkBvAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    body.m_nShapeKey = (unsigned int)pCdBodyA[1];
    char* pChild = *(char**)(pCdBodyA[0] + 0xC);
    body.m_pShape = pChild;
    int nTypeA = ((int (*)(void*))(*(void***)pChild)[2])(pChild);
    char* pShapeB = pCdBodyB[0];
    int nTypeB = ((int (*)(void*))(*(void***)pShapeB)[2])(pShapeB);
    char* pDispatch = pInput[0];
    int nAgent = (unsigned char)pDispatch[nTypeA * 32 + nTypeB + 0x190];
    ((void (*)(void*, void*, void*, void*))*(void**)(pDispatch + nAgent * 0x14 + 0x994))(&body, pCdBodyB, pInput, pCollector);
    hkMonitorStream_AddTimerCommand("Et");
}
