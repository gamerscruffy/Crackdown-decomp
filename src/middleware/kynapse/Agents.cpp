// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Agents.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)
extern "C" void sub_82A1E988(void* pThis); // todo callee: agent base destructor body (retail 82A1E988)
extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC
extern "C" void* g_CPathWayAgentVtbl[]; // retail vtable 82053420
extern "C" void* g_CGotoAgentVtbl[]; // retail vtable 8205357C
extern "C" void sub_82A1EA10(void* pThis); // todo callee: agent base update (retail 82A1EA10)
extern "C" void sub_82A44E30(int nObj, int nAgentData, float* pPos); // todo callee (retail 82A44E30)
extern "C" int* g_pKynapseTimer; // retail DAT_82D1FF2C (float at +0xC = time step)
extern "C" void sub_82A20C20(int nArg); // todo callee (retail 82A20C20)
extern "C" int sub_82A19468(int nObj, unsigned nKey); // todo callee: lookup of the max-speed property record (retail 82A19468)

// Shared body of the four speed-property setters (retail inlines it per agent): store fSpeed at pDest, clamped to
// the limit record's float at +4 when one exists. Ignored when fSpeed <= 0.
#define KYNAPSE_SET_CLAMPED(pThis, off, fSpeed) \
    if (0.0f < (fSpeed)) \
    { \
        int pRec = sub_82A19468(*(int*)(*(int*)((char*)(pThis) + 8) + 0x14), 0x82D1D5D8); \
        if (pRec == 0 || (fSpeed) <= *(float*)(pRec + 4)) \
            *(float*)((char*)(pThis) + (off)) = (fSpeed); \
        else \
            *(float*)((char*)(pThis) + (off)) = *(float*)(pRec + 4); \
    }

// Constructor 82A05390 (not decompiled yet).
class CWanderAgent
{
public:
    CWanderAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CWanderAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x98];
};

// retail 82A056D8
CWanderAgent* CWanderAgent::Create(void* pParam)
{
    return new CWanderAgent(pParam);
}

// Constructor 82A08808 (not decompiled yet).
class CPathWayAgent
{
public:
    CPathWayAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathWayAgent* Create(void* pParam);
    void SetClampedSpeed3C(float fSpeed);
    void SetClampedSpeed40(float fSpeed);

    unsigned char m_Unknown00[0x64];
};

// retail 82A09318 (PROVISIONAL name)
void CPathWayAgent::SetClampedSpeed40(float fSpeed)
{
    KYNAPSE_SET_CLAMPED(this, 0x40, fSpeed)
}

// retail 82A09390 (PROVISIONAL name)
void CPathWayAgent::SetClampedSpeed3C(float fSpeed)
{
    KYNAPSE_SET_CLAMPED(this, 0x3C, fSpeed)
}

// retail 82A09408
CPathWayAgent* CPathWayAgent::Create(void* pParam)
{
    return new CPathWayAgent(pParam);
}

// retail 82A09450 scalar deleting destructor (PROVISIONAL owner: vtable 82053420 follows CPathWayAgent::Create)
void* CPathWayAgent_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(void***)pThis = g_CPathWayAgentVtbl;
    sub_82A1E988(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// Constructor 82A0A908 (not decompiled yet).
class CGotoAgent
{
public:
    CGotoAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGotoAgent* Create(void* pParam);
    void SetSpeed(float fSpeed);

    unsigned char m_Unknown00[0x24];
};

// retail 82A0AC10 (PROVISIONAL name)
void CGotoAgent::SetSpeed(float fSpeed)
{
    KYNAPSE_SET_CLAMPED(this, 0x20, fSpeed)
}

#define VCALL(obj, off) (*(void***)(obj))[(off) / 4]

// retail 82A0AA78 (PROVISIONAL name; offsets from retail only)
bool CGotoAgent_Update(char* pThis)
{
    sub_82A1EA10(pThis);
    void* pTarget = *(void**)(pThis + 0xC);
    ((void (*)(void*, float))VCALL(pTarget, 0x2C))(pTarget, *(float*)(pThis + 0x20));
    float* pPos = (float*)(pThis + 0x14);
    if (((char (*)(void*, float*))VCALL(pTarget, 0x28))(pTarget, pPos) == 0)
    {
        return ((int (*)(void*))VCALL(pTarget, 0x48))(pTarget) != 2;
    }
    void* pOwner = *(void**)(pThis + 4);
    ((void (*)(void*, int))VCALL(pOwner, 4))(pOwner, *(int*)((char*)pTarget + 8));
    if (*(int*)(pThis + 0x10) != 0 && ((char (*)(void*))VCALL(pTarget, 0x40))(pTarget) == 0)
    {
        float fStep = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
        if (*(int*)(pThis + 0x10) != 0)
        {
            int nData = *(int*)(*(int*)(pThis + 8) + 0x14);
            float dx = pPos[0] - *(float*)(nData + 0x30);
            float dy = *(float*)(pThis + 0x18) - *(float*)(nData + 0x34);
            float dz = *(float*)(pThis + 0x1C) - *(float*)(nData + 0x38);
            if (dz * dz + dy * dy + dx * dx < fStep * fStep * 100.0f)
                sub_82A44E30(*(int*)(pThis + 0x10), nData, pPos);
        }
    }
    return true;
}

// retail 82A0AC88
CGotoAgent* CGotoAgent::Create(void* pParam)
{
    return new CGotoAgent(pParam);
}

// retail 82A0ACD0 scalar deleting destructor (PROVISIONAL owner: vtable 8205357C follows CGotoAgent::Create)
void* CGotoAgent_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(void***)pThis = g_CGotoAgentVtbl;
    sub_82A1E988(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// Constructor 82A0B078 (not decompiled yet).
class CFollowAgent
{
public:
    CFollowAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFollowAgent* Create(void* pParam);

    unsigned char m_Unknown00[0xB8];
};

// retail 82A0BB48
CFollowAgent* CFollowAgent::Create(void* pParam)
{
    return new CFollowAgent(pParam);
}

// Constructor 82A0BDE0 (not decompiled yet).
class CFleeAgent
{
public:
    CFleeAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFleeAgent* Create(void* pParam);
    void SetClampedSpeed90(float fSpeed);

    unsigned char m_Unknown00[0x9C];
};

// retail 82A0C1D0 (PROVISIONAL name)
void CFleeAgent::SetClampedSpeed90(float fSpeed)
{
    KYNAPSE_SET_CLAMPED(this, 0x90, fSpeed)
}

// retail 82A0C248
CFleeAgent* CFleeAgent::Create(void* pParam)
{
    return new CFleeAgent(pParam);
}

// Constructor 82A098B8 (not decompiled yet).
class CHideAgent
{
public:
    CHideAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CHideAgent* Create(void* pParam);
    void SetClampedSpeed70(float fSpeed);
    void SetTargetAndReset(int nTarget, int nParam);

    unsigned char m_Unknown00[0x78];
};

// retail 82A09CC0 (PROVISIONAL name)
void CHideAgent::SetTargetAndReset(int nTarget, int nParam)
{
    *(int*)((char*)this + 0x64) = nTarget;
    *(int*)((char*)this + 0x68) = nParam;
    *(int*)((char*)this + 0x54) = 0;
    if (*(int*)((char*)this + 0x30) != 0)
    {
        sub_82A20C20(*(int*)((char*)this + 0x24));
        *(int*)((char*)this + 0x30) = 0;
    }
}

// retail 82A09D18 (PROVISIONAL name)
void CHideAgent::SetClampedSpeed70(float fSpeed)
{
    KYNAPSE_SET_CLAMPED(this, 0x70, fSpeed)
}

// retail 82A09D90
CHideAgent* CHideAgent::Create(void* pParam)
{
    return new CHideAgent(pParam);
}
