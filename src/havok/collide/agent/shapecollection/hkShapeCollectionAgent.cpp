// hkShapeCollectionAgent queries (body A is a shape collection), raw-offset style. Owner evidence: the timer string
// "TtShapeCollection" (8204936C) and one child agent per child shape in the array at +0xC/+0x10.
#include <ppcintrinsics.h>

struct hkMonitorStreamTls
{
    char* m_pStart;
    unsigned int* m_pCursor;
    unsigned int* m_pEnd;
};

extern __declspec(thread) hkMonitorStreamTls t_monitorStream; // hkMonitorStream thread-local
extern unsigned long long* g_pUnknown82BA1BE8;          // retail 82BA1BE8 (pointer to the 64-bit value stamped into timer commands)

static __forceinline bool hkMonitorStream_HasRoom()
{
    return t_monitorStream.m_pCursor < t_monitorStream.m_pEnd;
}

static __forceinline void hkMonitorStream_AddTimerCommand(const char* pName)
{
    if (hkMonitorStream_HasRoom())
    {
        unsigned int* pCmd = t_monitorStream.m_pCursor;
        pCmd[0] = (unsigned int)pName;
        pCmd[1] = (unsigned int)__mftb();
        pCmd[2] = (unsigned int)(*g_pUnknown82BA1BE8 >> 32);
        t_monitorStream.m_pCursor = pCmd + 3;
    }
}

// Temporary collision body built for one child shape (hkCdBody layout).
struct hkAgentChildBody
{
    void* m_pShape;          // +0x0
    unsigned int m_nShapeKey; // +0x4
    void* m_pMotion;         // +0x8
    const void* m_pParent;   // +0xC
};

struct hkAgentEntry
{
    unsigned int m_nKey;  // +0
    void* m_pAgent;       // +4
};

typedef void* (*GetChildShapeFn)(void* pThis, unsigned int nKey, void* pBuffer);

// retail 82968C20 (PROVISIONAL name): forwards the query to every child agent (agent vtable slot 5).
void hkShapeCollectionAgent_Query_82968C20(char* pThis, char** pBodyA, void* a0, void* a1, void* a2)
{
    hkMonitorStream_AddTimerCommand("TtShapeCollection");
    int i = *(int*)(pThis + 0x10) - 1;
    void* pCollection = pBodyA[0];
    hkAgentEntry* pEntry = *(hkAgentEntry**)(pThis + 0xC);
    hkAgentChildBody body;
    body.m_pParent = pBodyA;
    body.m_pMotion = pBodyA[2];
    for (; i >= 0; i--, pEntry++)
    {
        char aBuffer[0x200];
        unsigned int nKey = pEntry->m_nKey;
        body.m_pShape = ((GetChildShapeFn)(*(void***)pCollection)[0x28 / 4])(pCollection, nKey, aBuffer);
        body.m_nShapeKey = nKey;
        void* pAgent = pEntry->m_pAgent;
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[0x14 / 4])(pAgent, &body, a0, a1, a2);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 82968D60 (PROVISIONAL name): forwards the query to every child agent (agent vtable slot 3).
void hkShapeCollectionAgent_Query_82968D60(char* pThis, char** pBodyA, void* a0, void* a1, void* a2)
{
    hkMonitorStream_AddTimerCommand("TtShapeCollection");
    int i = *(int*)(pThis + 0x10) - 1;
    void* pCollection = pBodyA[0];
    hkAgentEntry* pEntry = *(hkAgentEntry**)(pThis + 0xC);
    hkAgentChildBody body;
    body.m_pParent = pBodyA;
    body.m_pMotion = pBodyA[2];
    for (; i >= 0; i--, pEntry++)
    {
        char aBuffer[0x200];
        unsigned int nKey = pEntry->m_nKey;
        body.m_pShape = ((GetChildShapeFn)(*(void***)pCollection)[0x28 / 4])(pCollection, nKey, aBuffer);
        body.m_nShapeKey = nKey;
        void* pAgent = pEntry->m_pAgent;
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[0xC / 4])(pAgent, &body, a0, a1, a2);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 82969088 (PROVISIONAL name): forwards the query to every child agent (agent vtable slot 4).
void hkShapeCollectionAgent_Query_82969088(char* pThis, char** pBodyA, void* a0, void* a1, void* a2, void* a3)
{
    hkMonitorStream_AddTimerCommand("TtShapeCollection");
    int i = *(int*)(pThis + 0x10) - 1;
    void* pCollection = pBodyA[0];
    hkAgentEntry* pEntry = *(hkAgentEntry**)(pThis + 0xC);
    hkAgentChildBody body;
    body.m_pParent = pBodyA;
    body.m_pMotion = pBodyA[2];
    for (; i >= 0; i--, pEntry++)
    {
        char aBuffer[0x200];
        unsigned int nKey = pEntry->m_nKey;
        body.m_pShape = ((GetChildShapeFn)(*(void***)pCollection)[0x28 / 4])(pCollection, nKey, aBuffer);
        body.m_nShapeKey = nKey;
        void* pAgent = pEntry->m_pAgent;
        ((void (*)(void*, void*, void*, void*, void*, void*))(*(void***)pAgent)[0x10 / 4])(pAgent, &body, a0, a1, a2, a3);
    }
    hkMonitorStream_AddTimerCommand("Et");
}

// retail 829693C0 (PROVISIONAL name): forwards the query to every child agent (agent vtable slot 2).
void hkShapeCollectionAgent_Query_829693C0(char* pThis, char** pBodyA, void* a0, void* a1, void* a2)
{
    hkMonitorStream_AddTimerCommand("TtShapeCollection");
    int i = *(int*)(pThis + 0x10) - 1;
    void* pCollection = pBodyA[0];
    hkAgentEntry* pEntry = *(hkAgentEntry**)(pThis + 0xC);
    hkAgentChildBody body;
    body.m_pParent = pBodyA;
    body.m_pMotion = pBodyA[2];
    for (; i >= 0; i--, pEntry++)
    {
        char aBuffer[0x200];
        unsigned int nKey = pEntry->m_nKey;
        body.m_pShape = ((GetChildShapeFn)(*(void***)pCollection)[0x28 / 4])(pCollection, nKey, aBuffer);
        body.m_nShapeKey = nKey;
        void* pAgent = pEntry->m_pAgent;
        ((void (*)(void*, void*, void*, void*, void*))(*(void***)pAgent)[0x8 / 4])(pAgent, &body, a0, a1, a2);
        if (*((signed char*)a2 + 4) != 0)
            break;
    }
    hkMonitorStream_AddTimerCommand("Et");
}
