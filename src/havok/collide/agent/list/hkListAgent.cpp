// hkListAgent (Havok 4.x), raw-offset style. Owner evidenced by the "TtListAgent" / "Ttlist" timer strings.
// The agent holds an array of child agents at +0x0C (count at +0x10); body A's list shape holds 8-byte child infos
// at +0x10 whose first word is the child shape.
#include "../../../hkMonitorStream.h"

struct hkListAgentChildBody
{
    void* m_pShape;           // +0x0
    unsigned int m_nShapeKey; // +0x4
    void* m_pMotion;          // +0x8
    const void* m_pParent;    // +0xC
};

// retail 8296BA80 (PROVISIONAL name)
void hkListAgent_Slot5_8296BA80(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3)
{
    hkMonitorStream_AddTimerCommand("Ttlist");
    hkListAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    int nCount = *(int*)(pThis + 0x10);
    char* pShape = pCdBodyA[0];
    void** pAgents = *(void***)(pThis + 0xC);
    for (int i = 0; i < nCount; i++)
    {
        body.m_nShapeKey = i;
        body.m_pShape = *(void**)(*(char**)(pShape + 0x10) + i * 8);
        void* pAgent = pAgents[i];
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[5])(pAgent, &body, pArg1, pArg2, pArg3);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296BBB8 (PROVISIONAL name)
void hkListAgent_Slot3_8296BBB8(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3)
{
    hkMonitorStream_AddTimerCommand("TtListAgent");
    hkListAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    int nCount = *(int*)(pThis + 0x10);
    char* pShape = pCdBodyA[0];
    void** pAgents = *(void***)(pThis + 0xC);
    for (int i = 0; i < nCount; i++)
    {
        body.m_nShapeKey = i;
        body.m_pShape = *(void**)(*(char**)(pShape + 0x10) + i * 8);
        void* pAgent = pAgents[i];
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[3])(pAgent, &body, pArg1, pArg2, pArg3);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296BCF0 (PROVISIONAL name)
void hkListAgent_Slot4_8296BCF0(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    hkMonitorStream_AddTimerCommand("TtListAgent");
    hkListAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    int nCount = *(int*)(pThis + 0x10);
    char* pShape = pCdBodyA[0];
    void** pAgents = *(void***)(pThis + 0xC);
    for (int i = 0; i < nCount; i++)
    {
        body.m_nShapeKey = i;
        body.m_pShape = *(void**)(*(char**)(pShape + 0x10) + i * 8);
        void* pAgent = pAgents[i];
        ((void (*)(void*, void*, void*, void*, void*, void*))(*(void***)pAgent)[4])(pAgent, &body, pArg1, pArg2, pArg3, pArg4);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 8296BE30 (PROVISIONAL name): stops once the collector's early-out flag (+4) is set
void hkListAgent_Slot2_8296BE30(char* pThis, char** pCdBodyA, void* pArg1, void* pArg2, char* pCollector)
{
    hkMonitorStream_AddTimerCommand("TtListAgent");
    hkListAgentChildBody body;
    body.m_pParent = pCdBodyA;
    body.m_pMotion = pCdBodyA[2];
    char* pShape = pCdBodyA[0];
    for (int i = 0; i < *(int*)(pThis + 0x10); i++)
    {
        body.m_nShapeKey = i;
        body.m_pShape = *(void**)(*(char**)(pShape + 0x10) + i * 8);
        void* pAgent = (*(void***)(pThis + 0xC))[i];
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[2])(pAgent, &body, pArg1, pArg2, pCollector);
        if (pCollector[4] != 0)
            break;
    }
    hkMonitorStream_AddTimerCommand("Et");
}
