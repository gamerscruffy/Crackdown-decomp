// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Agents.
#include <stddef.h>
#include <math.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)
// retail 82A1E968: agent base constructor body (r4 = owner/parent stored at +8)
extern "C" void sub_82A1E968(void* pThis, void* pParent)
{
    char* p = (char*)pThis;
    *(void**)(p + 8) = pParent;
    *(void**)(p + 4) = 0;
    *(unsigned*)p = 0x82054140;
}
extern "C" void* g_CFleeAgentVtbl[]; // retail vtable 8205366C
extern "C" void* g_CFleeAgentSubVtbl[]; // retail vtable 8205323C (embedded sub-object at +0x68)
extern "C" void sub_82A09850(void* pOut, void* pState); // todo callee: builds a result from a path-state object (retail 82A09850)
extern "C" int sub_82A20B98(int nA, int nB); // todo callee (retail 82A20B98)
extern "C" int sub_82A02E80(int nPos, int nA, int nB, int nC); // todo callee (retail 82A02E80)
extern "C" void sub_82A27CA0(int pObj, int nA); // todo callee (retail 82A27CA0)
extern "C" void sub_82A27290(int pObj, int nA); // todo callee (retail 82A27290)
extern "C" void sub_82A03D00(int pObj, void* pOwner); // todo callee (retail 82A03D00)
extern "C" void sub_82A27C50(int pObj, float fDist); // todo callee (retail 82A27C50)
extern "C" char sub_82A04370(int pObj); // todo callee (retail 82A04370)
extern "C" void sub_82A133A8(int nObj, int nA, int nB); // todo callee (retail 82A133A8)
extern "C" char sub_82A03D08(int pObj); // todo callee (retail 82A03D08)
extern "C" int sub_82A03F10(int pObj); // todo callee (retail 82A03F10)
extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC

// retail 82A1E988: agent base destructor body; sets the base vtable, destroys the owned object at +4 through its virtual deleting dtor unless it is the object at +8 -> +0x18, then the root vtable.
extern "C" void sub_82A1E988(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82054140;
    void* pOwned = *(void**)(p + 4);
    if (pOwned)
    {
        char* pParent = *(char**)(p + 8);
        if (!pParent || pOwned != *(void**)(pParent + 0x18))
        {
            if (pOwned)
            {
                typedef void (*DtorFn)(void*, int);
                (*(DtorFn**)pOwned)[0](pOwned, 1);
                *(void**)(p + 4) = 0;
            }
        }
    }
    *(unsigned*)p = 0x8207CAEC;
}
extern "C" void* g_CPathWayAgentVtbl[]; // retail vtable 82053420
extern "C" void* g_CGotoAgentVtbl[]; // retail vtable 8205357C
extern "C" void sub_82A1EA10(void* pThis); // todo callee: agent base update (retail 82A1EA10)
extern void sub_82A44E30(void* pWorld, void* pOwner, float* pPos, float fArg); // todo callee (retail 82A44E30)
extern "C" int* g_pKynapseTimer; // retail DAT_82D1FF2C (float at +0xC = time step)
extern void sub_82A20C20(int nOwner, void* pObj); // todo callee (retail 82A20C20)
extern "C" int sub_82A19468(int nObj, unsigned nKey); // todo callee: lookup of the max-speed property record (retail 82A19468)
extern int sub_82A1B228(int nObj, void* pKey); // todo callee (retail 82A1B228)
extern int sub_82A15580(void* pObj, void* pKey); // todo callee (retail 82A15580)
extern "C" int sub_82A16C48(int nObj, unsigned nKey); // todo callee (retail 82A16C48)
extern void* sub_82A13D68(); // todo callee (retail 82A13D68); C++ linkage + void* return to match def in cAiTimeEstimate.cpp
extern "C" int sub_82A12900(int nObj, unsigned nName); // todo callee: named lookup (retail 82A12900)
extern "C" int sub_82A12898(int nObj, unsigned nName); // todo callee (retail 82A12898)
extern "C" bool sub_82A1EAA8(void* pThis, int nArg); // todo callee: agent base init (retail 82A1EAA8)
extern "C" void sub_82A0A1B8(void* pThis, int nA, int nB); // todo callee (retail 82A0A1B8)
extern "C" float g_fKynapseNow; // retail DAT_82D1FF14 (current time, seconds)
extern const char* sub_82690BC0(void* pNode); // todo callee: node/attribute name (retail 82690BC0)
extern int sub_82ABD120(const char* a, const char* b); // retail 82ABD120 (string compare, 0 when equal)
extern const char* sub_8290FF18(void* pNode); // todo callee: attribute value text (retail 8290FF18)
extern "C" double sub_82AB8488(const char* s); // retail 82AB8488 (string to double)
int Linear_82A159C0(int p0, int p1); // retail 82A159C0
extern bool sub_82A1F2D0(void* pThis, void* pNode); // todo callee: bool(this, const char* name) - name non-empty and starts with 0x5F (retail 82A1F2D0)
extern "C" int sub_82A1E460(void* pState, unsigned nKey); // todo callee (retail 82A1E460)
extern "C" void sub_82A1E478(void* pState, void* pExtra); // todo callee (retail 82A1E478)
bool Process5F98(int a, int b, int c); // retail 82A05F98
extern "C" void sub_82A13250(int nObj, int nA, int nB); // todo callee (retail 82A13250)
extern "C" void sub_82A13468(int nObj, int nA, int nB); // todo callee (retail 82A13468)
extern "C" void sub_82A131C8(int nObj, int nA, int nB); // todo callee (retail 82A131C8)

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
    bool HasTarget() const; // retail 82A0ABF8 PROVISIONAL name

    unsigned char m_Unknown00[0x24];
};

// retail 82A0ABF8 (PROVISIONAL name): true when the target pointer (+0xC) is set.
bool CGotoAgent::HasTarget() const
{
    return *(const int*)((const char*)this + 0xC) != 0;
}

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
                sub_82A44E30((void*)*(int*)(pThis + 0x10), (void*)nData, pPos, fStep);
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

// retail 82A0ADF0 - copies a 0x5C-byte path-state object, skipping its vtable
extern "C" void sub_82A0ADF0(void* pDst, const void* pSrc)
{
    char* d = (char*)pDst;
    const char* sr = (const char*)pSrc;
    *(int*)(d + 4) = *(const int*)(sr + 4);
    *(int*)(d + 8) = *(const int*)(sr + 8);
    *(int*)(d + 0xC) = *(const int*)(sr + 0xC);
    int* pOut = (int*)(d + 0x10);
    for (int n = 0x10; n != 0; n--)
    {
        *pOut = *(const int*)((const char*)pOut + (sr - d));
        pOut++;
    }
    d[0x58] = sr[0x58];
    *(int*)(d + 0x50) = *(const int*)(sr + 0x50);
    *(int*)(d + 0x54) = *(const int*)(sr + 0x54);
}

// retail 82A0AEC0 - distance between the followed target (+0xC) and the owner's entity (+8 -> +0x14); constant fallback when there is no target
extern "C" float sub_82A0AEC0(char* pThis)
{
    char* pTarget = *(char**)(pThis + 0xC);
    if (pTarget == 0)
        return 0.0f;
    char* pSelf = *(char**)(*(char**)(pThis + 8) + 0x14);
    float fX = *(float*)(pTarget + 0x30) - *(float*)(pSelf + 0x30);
    float fY = *(float*)(pTarget + 0x34) - *(float*)(pSelf + 0x34);
    float fZ = *(float*)(pTarget + 0x38) - *(float*)(pSelf + 0x38);
    return sqrtf(fX * fX + fY * fY + fZ * fZ);
}

// retail 82A0B000 - set the follow speed (+0xAC), clamped to the max-speed property record
extern "C" void sub_82A0B000(char* pThis, float fSpeed)
{
    if (fSpeed > 0.0f)
    {
        int pRec = sub_82A19468(*(int*)(*(int*)(pThis + 8) + 0x14), 0x82D1D5D8);
        if (pRec != 0 && fSpeed > *(float*)(pRec + 4))
            *(float*)(pThis + 0xAC) = *(float*)(pRec + 4);
        else
            *(float*)(pThis + 0xAC) = fSpeed;
    }
}

// retail 82A0B1B8 (PROVISIONAL name): agent initialiser (the body is the same shape as CFleeAgent's, 82A0C888). Builds a
// zeroed 0x5C-byte path-state object on the stack (vtable 8207CAEC, entity position at +4) and copies it over +0x44.
bool CFollowAgent_Init_82A0B1B8(char* pThis, int nArg)
{
    int* p = (int*)pThis;
    int nObj = (int)sub_82A13D68();
    p[8] = sub_82A12898(nObj, 0x820535F8);
    *(float*)&p[9] = 0.0f;
    *(float*)&p[4] = g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;

    char state[0x5C];
    *(unsigned*)(state + 0) = 0x8207CAEC;
    int nData = *(int*)(p[2] + 0x14);
    *(int*)(state + 4) = *(int*)(nData + 0x30);
    *(int*)(state + 8) = *(int*)(nData + 0x34);
    *(int*)(state + 0xC) = *(int*)(nData + 0x38);
    for (int i = 0; i < 16; ++i)
        *(int*)(state + 0x10 + i * 4) = 0;
    state[0x58] = 0;
    sub_82A0ADF0(pThis + 0x44, state);

    pThis[0xB1] = 0;
    p[3] = 0;
    *(float*)&p[5] = 180.0f;
    *(float*)&p[0x2D] = 1.0f;
    p[6] = sub_82A1B228(p[2], (void*)0x82D22B08);
    int nRec = sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
    *(float*)&p[4] = 0.0f;
    *(float*)&p[5] = 0.0f;
    p[3] = 0;
    p[7] = nRec;
    int pLimit = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D5D8);
    float fSpeed = 0.0f;
    if (pLimit != 0)
        fSpeed = *(float*)(pLimit + 4);
    else if (g_pKynapseTimer != 0)
        fSpeed = *(float*)((char*)g_pKynapseTimer + 0xC);
    *(float*)&p[0x2B] = fSpeed;
    if (sub_82A1EAA8(pThis, nArg))
    {
        void** vtbl = *(void***)pThis;
        if (((char (__fastcall*)(void*))vtbl[0x28 / 4])(pThis) != 0 && ((char (__fastcall*)(void*))vtbl[0x2C / 4])(pThis) != 0
            && 0.0f <= *(float*)&p[0x2D])
        {
            pLimit = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D6EC);
            float fHalf;
            if (pLimit != 0)
                fHalf = *(float*)(pLimit + 4) * 0.5f;
            else
                fHalf = (g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f) * 0.5f;
            *(float*)&p[0x10] = fHalf;
            ((void (__fastcall*)(void*))vtbl[0xC / 4])(pThis);
            return true;
        }
    }
    return false;
}

// retail 82A0B3D8 (PROVISIONAL name): reads one property node ("DistFromEntity", "AngleFromEntity", "TargetEntity",
// "MinimalImportantMove", "Speed"); unknown names fall through to the agent base parser.
bool CFollowAgent_ParseProperty_82A0B3D8(char* pThis, int nNode)
{
    if (nNode == 0)
        return false;
    const char* pName = sub_82690BC0((void*)nNode);
    if (sub_82ABD120(pName, "DistFromEntity") == 0)
    {
        const char* pVal = sub_8290FF18((void*)nNode);
        if (pVal != 0)
        {
            float fStep = g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
            *(float*)(pThis + 0x10) = (float)sub_82AB8488(pVal) * fStep;
            return true;
        }
    }
    else if (sub_82ABD120(pName, "AngleFromEntity") == 0)
    {
        const char* pVal = sub_8290FF18((void*)nNode);
        if (pVal != 0)
        {
            *(float*)(pThis + 0x14) = (float)sub_82AB8488(pVal);
            return true;
        }
    }
    else if (sub_82ABD120(pName, "TargetEntity") == 0)
    {
        const char* pVal = sub_8290FF18((void*)nNode);
        if (pVal != 0)
        {
            *(int*)(pThis + 0xC) = Linear_82A159C0((int)g_pKynapseTimer, (int)pVal);
            return true;
        }
    }
    else if (sub_82ABD120(pName, "MinimalImportantMove") == 0)
    {
        const char* pVal = sub_8290FF18((void*)nNode);
        if (pVal != 0)
        {
            float fStep = g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
            *(float*)(pThis + 0xB4) = (float)sub_82AB8488(pVal) * fStep;
            return true;
        }
    }
    else if (sub_82ABD120(pName, "Speed") == 0)
    {
        const char* pVal = sub_8290FF18((void*)nNode);
        if (pVal != 0)
        {
            float fStep = g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
            sub_82A0B000(pThis, (float)sub_82AB8488(pVal) * fStep);
            return true;
        }
    }
    return sub_82A1F2D0(pThis, (void*)nNode);
}

// retail 82A0B868 (PROVISIONAL name): refreshes the followed entity's position/destination state.
void CFollowAgent_UpdateTarget_82A0B868(char* pThis, unsigned char bFlag)
{
    int* p = (int*)pThis;
    float* f = (float*)pThis;
    int pT = p[3];
    if (pT == 0)
        return;
    pThis[0xB0] = 0;
    char state[0x5C];
    *(unsigned*)(state + 0) = 0x8207CAEC;
    *(float*)(state + 4) = 0.0f;
    *(float*)(state + 8) = 0.0f;
    *(float*)(state + 0xC) = 0.0f;
    for (int i = 0; i < 16; ++i)
        *(int*)(state + 0x10 + i * 4) = 0;
    state[0x58] = 0;
    void* p18 = (void*)p[6];
    if (((char (*)(void*, int, void*))VCALL(p18, 0x20))(p18, pT + 0x30, state) == 0)
    {
        int nData = *(int*)(p[2] + 0x14);
        f[0x12] = *(float*)(nData + 0x30);
        f[0x13] = *(float*)(nData + 0x34);
        f[0x14] = *(float*)(nData + 0x38);
        pThis[0x9C] = 0;
        p[0xA4 / 4] = 0;
        p[0xA8 / 4] = -1;
        sub_82A1E478(pThis + 0x44, pThis + 0xA0);
        return;
    }
    int pRec = sub_82A1E460(state, 0x82D26F50);
    if (((char (*)(void*, float*, int))VCALL(p18, 0x50))(p18, (float*)(state + 4), pT + 0x30) == 0)
    {
        f[0x12] = *(float*)(state + 4);
        f[0x13] = *(float*)(state + 8);
        f[0x14] = *(float*)(state + 0xC);
        pThis[0x9C] = 0;
        if (pRec != 0)
            p[0xA4 / 4] = *(int*)(pRec + 4);
        else
            p[0xA4 / 4] = 0;
        p[0xA8 / 4] = -1;
        sub_82A1E478(pThis + 0x44, pThis + 0xA0);
        pThis[0xB3] = 1;
        return;
    }
    float fDist = sub_82A0AEC0(pThis);
    float fD;
    if (f[9] < g_fKynapseNow || pThis[0xB1] != 0)
    {
        int pTgt = p[3];
        float dx = *(float*)(pTgt + 0x30) - f[10];
        float dy = *(float*)(pTgt + 0x34) - f[11];
        float dz = *(float*)(pTgt + 0x38) - f[12];
        fD = sqrtf(dy * dy + dx * dx + dz * dz);
    }
    else
        fD = 3.4e+38f;
    if (pThis[0xB3] == 1)
    {
        pThis[0xB0] = 1;
        pThis[0xB3] = 0;
    }
    if (pThis[0xB1] == 1)
    {
        if (fDist > f[4] * 2.0f)
        {
            pThis[0xB1] = 0;
            pThis[0xB0] = 1;
        }
        else if (bFlag != 0 || fD > f[0x2D])
            pThis[0xB0] = 1;
    }
    else if (fDist < f[4] * 1.5f)
    {
        pThis[0xB1] = 1;
        pThis[0xB0] = 1;
    }
    else if (bFlag != 0 || fD > fDist * 0.2f)
        pThis[0xB0] = 1;
    if (pThis[0xB0] != 1)
        return;
    int pTgt = p[3];
    f[0xD] = *(float*)(pTgt + 0x48);
    f[0xE] = *(float*)(pTgt + 0x4C);
    f[0xF] = *(float*)(pTgt + 0x50);
    pTgt = p[3];
    f[10] = *(float*)(pTgt + 0x30);
    f[11] = *(float*)(pTgt + 0x34);
    f[12] = *(float*)(pTgt + 0x38);
    if (pRec != 0)
        p[0xA4 / 4] = *(int*)(pRec + 4);
    else
        p[0xA4 / 4] = 0;
    p[0xA8 / 4] = -1;
    sub_82A1E478(pThis + 0x44, pThis + 0xA0);
}

// retail 82A0BB48
CFollowAgent* CFollowAgent::Create(void* pParam)
{
    return new CFollowAgent(pParam);
}

// retail 82A0BB90 (PROVISIONAL name): per-frame update.
bool CFollowAgent_Update_82A0BB90(char* pThis)
{
    int* p = (int*)pThis;
    float* f = (float*)pThis;
    sub_82A1EA10(pThis);
    float fNow = g_fKynapseNow;
    if (f[9] < fNow)
    {
        bool bBig = 1.0f < fNow - f[9];
        int nObj = (int)sub_82A13D68();
        bool bSkip = false;
        if (bBig)
            sub_82A13250(nObj, p[8], *(int*)(p[2] + 0x14));
        else if (Process5F98(nObj, p[8], *(int*)(p[2] + 0x14)) != 1)
            bSkip = true;
        if (!bSkip)
        {
            CFollowAgent_UpdateTarget_82A0B868(pThis, bBig);
            if (pThis[0xB0] == 1)
            {
                if (pThis[0xB1] == 1)
                    ((void (*)(void*))VCALL(pThis, 0x30))(pThis);
                else
                {
                    f[0x12] = f[10];
                    f[0x13] = f[11];
                    f[0x14] = f[12];
                    pThis[0x9C] = 0;
                    sub_82A1E478(pThis + 0x44, pThis + 0xA0);
                    pThis[0xB2] = 1;
                }
            }
            sub_82A13468(nObj, p[8], *(int*)(p[2] + 0x14));
            sub_82A131C8(nObj, p[8], *(int*)(p[2] + 0x14));
            f[9] = fNow + 0.5f;
        }
    }
    float fA = 0.0f;
    float fB = 0.0f;
    char* pT = (char*)p[6];
    if (pThis[0xB2] != 0)
    {
        fA = *(float*)(pT + 0x14);
        fB = *(float*)(pT + 0x18);
        ((void (*)(void*, float, float))VCALL(pT, 0x30))(pT, f[4], f[4]);
    }
    else if (p[7] != 0)
        sub_82A44E30((void*)p[7], (void*)*(int*)(p[2] + 0x14), f + 0x12, 0.0f);
    ((void (*)(void*, float))VCALL(pT, 0x2C))(pT, f[0x2B]);
    if (((char (*)(void*, void*))VCALL(pT, 0x24))(pT, pThis + 0x44) != 0)
    {
        void* pOwner = (void*)p[1];
        ((void (*)(void*, int))VCALL(pOwner, 4))(pOwner, *(int*)(pT + 8));
    }
    if (pThis[0xB2] != 0)
        ((void (*)(void*, float, float))VCALL(pT, 0x30))(pT, fA, fB);
    return ((int (*)(void*))VCALL(pT, 0x48))(pT) != 2;
}

class CFleeAgent
{
public:
    CFleeAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFleeAgent* Create(void* pParam);
    void SetClampedSpeed90(float fSpeed);
    void ReserveDangerPoints(unsigned nCount, bool bForce);
    bool Unknown82A0BFF8() const; // retail 82A0BFF8 PROVISIONAL name
    bool Unknown82A0C030() const; // retail 82A0C030 PROVISIONAL name
    bool Unknown82A0C070() const; // retail 82A0C070 PROVISIONAL name
    bool GetDangerPoint(unsigned nIndex, float* pPos, float* pWeight) const; // retail 82A0C0A0 PROVISIONAL name
    void Unknown82A0C2E8();       // retail 82A0C2E8 PROVISIONAL name

    unsigned char m_Unknown00[0x9C];
};

// retail 82A0BDE0 (pParam is not used by the retail constructor)
CFleeAgent::CFleeAgent(void* pParam)
{
    int* p = (int*)this;
    sub_82A1E968(this, pParam);
    *(float*)&p[4] = 50.0f;
    *(void***)this = g_CFleeAgentVtbl;
    p[0xC] = -1;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[9] = 0;
    p[10] = 0;
    p[0xB] = 0;
    p[0xD] = 0;
    p[0xE] = 0;
    p[0xF] = 0;
    p[0x10] = 0;
    p[0x11] = 0;
    p[0x12] = 0;
    p[0x13] = 0;
    *(float*)&p[0x17] = 0.0f;
    *(float*)&p[0x18] = 0.0f;
    *(float*)&p[0x19] = 0.0f;
    *(void***)&p[0x1A] = g_CFleeAgentSubVtbl;
    p[0x1B] = 0;
    p[0x1C] = -1;
    p[0x25] = 0;
    p[0x26] = 0;
}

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

// retail 82A0C348 (PROVISIONAL name): grows the danger-point buffers (+0x34: 12-byte zeroed entries, +0x38: 4-byte
// entries) to nCount; does nothing unless bForce or nCount exceeds the current capacity (+0x40).
void CFleeAgent::ReserveDangerPoints(unsigned nCount, bool bForce)
{
    int* p = (int*)this;
    if (!bForce && nCount <= (unsigned)p[0x10])
        return;
    p[0x10] = nCount;
    if (p[0xD] != 0)
    {
        g_pKynapseFree((void*)p[0xD]);
        p[0xD] = 0;
    }
    if (p[0xE] != 0)
        g_pKynapseFree((void*)p[0xE]); // ORIGINAL BUG: the pointer at +0x38 is not cleared after the free
    unsigned nCap = (unsigned)p[0x10];
    if (nCap == 0)
    {
        p[0xD] = 0;
        p[0xE] = 0;
    }
    else
    {
        float* pArr = (float*)sub_82185520(nCap > 0x15555555u ? (size_t)-1 : nCap * 12);
        if (pArr != 0)
        {
            for (int i = (int)nCap - 1; i >= 0; --i)
            {
                pArr[i * 3 + 0] = 0.0f;
                pArr[i * 3 + 1] = 0.0f;
                pArr[i * 3 + 2] = 0.0f;
            }
        }
        p[0xD] = (int)pArr;
        p[0xE] = (int)sub_82185520((unsigned)p[0x10] > 0x3FFFFFFFu ? (size_t)-1 : (unsigned)p[0x10] << 2);
    }
    p[0xF] = 0;
}

// retail 82A0C160 - stop the flee path (+0x2C set) and, unless bKeep, notify the owner
extern "C" void sub_82A0C160(char* pThis, int nFlag)
{
    if (*(int*)(pThis + 0x2C) != 0)
        sub_82A20C20(*(int*)(pThis + 0x1C), 0); // PROVISIONAL: 2nd arg (r4) unknown at this call site
    if ((char)nFlag == 0)
    {
        int nObj = (int)sub_82A13D68();
        sub_82A131C8(nObj, *(int*)(pThis + 0x80), *(int*)(*(int*)(pThis + 8) + 0x14));
    }
    *(int*)(pThis + 0x2C) = 0;
}

// retail 82A0C460 (PROVISIONAL name): per-frame search step; returns false when the search could not be started
// (after resetting through 82A0C160), true otherwise.
bool CFleeAgent_Process_82A0C460(char* pThis)
{
    int* p = (int*)pThis;
    float* f = (float*)pThis;
    float fNow = g_fKynapseNow;
    if (f[0x1E] > fNow)
        return true;
    if (p[0x25] == 0)
        return false;
    if (p[0xB] == 0)
    {
        int pObj = sub_82A20B98(p[7], p[0xC]);
        if (pObj == 0)
        {
            int nObj = (int)sub_82A13D68();
            sub_82A133A8(nObj, p[0x20], *(int*)(p[2] + 0x14));
        }
        else
        {
            p[0xB] = pObj;
            int nData = *(int*)(p[2] + 0x14);
            f[0x17] = *(float*)(nData + 0x30);
            f[0x18] = *(float*)(nData + 0x34);
            f[0x19] = *(float*)(nData + 0x38);
            char state[0x5C];
            *(unsigned*)state = 0x8207CAEC;
            *(float*)(state + 4) = 0.0f;
            *(float*)(state + 8) = 0.0f;
            *(float*)(state + 0xC) = 0.0f;
            for (int i = 0; i < 16; ++i)
                *(int*)(state + 0x10 + i * 4) = 0;
            state[0x58] = 0;
            int node[3];
            node[0] = (int)g_CFleeAgentSubVtbl;
            node[1] = 0;
            node[2] = -1;
            sub_82A1E478(state, node);
            p[0x1D] = 0;
            void* p14 = (void*)p[5];
            if (((char (*)(void*, int, void*))VCALL(p14, 0x20))(p14, *(int*)(p[2] + 0x14) + 0x30, state) == 1)
            {
                int pNodeRef = node[1];
                if (pNodeRef != 0 && *(int*)(pNodeRef + 0x10) == p[0x25])
                    p[0x1D] = pNodeRef;
                else
                {
                    void* p18 = (void*)p[6];
                    if (p18 != 0)
                    {
                        int nIdx = -1;
                        int nCnt = -1;
                        if (((char (*)(void*, int, int*))VCALL(p18, 0x18))(p18, p[0x25], &nIdx) == 1
                            && ((char (*)(void*, void*, int, int*))VCALL(p[6], 0x20))((void*)p[6], state, nIdx, &nCnt) == 1)
                        {
                            int pTbl = p[0x25];
                            int pEnt = 0;
                            if ((unsigned)nCnt < *(unsigned*)(pTbl + 0xC))
                            {
                                pEnt = *(int*)(pTbl + 0x18) + nCnt * 0x14;
                                if (*(int*)pEnt == -1)
                                    pEnt = 0;
                            }
                            p[0x1D] = pEnt;
                        }
                    }
                    if (p[0x1D] == 0)
                        p[0x1D] = sub_82A02E80(*(int*)(p[2] + 0x14) + 0x30, p[0x25], p[0x26], p[5]);
                }
            }
            if (p[0x1D] == 0)
            {
                sub_82A0C160(pThis, 0);
                return false;
            }
            void* pO = (void*)p[0xB];
            ((void (*)(void*, int))VCALL(pO, 0x10))(pO, p[0x25]);
            sub_82A27CA0(p[0xB], p[0x1D]);
            sub_82A27290(p[0xB], p[0x20]);
            sub_82A03D00(p[0xB], pThis);
            float fA = f[4] * 2.0f;
            float fB = *(float*)(p[0x25] + 8) * 2.0f;
            if (fA < fB)
                fA = fB;
            sub_82A27C50(p[0xB], fA);
            if (sub_82A04370(p[0xB]) == 0)
            {
                sub_82A0C160(pThis, 0);
                return false;
            }
            pO = (void*)p[0xB];
            ((void (*)(void*))VCALL(pO, 0x14))(pO);
        }
    }
    if (p[0xB] != 0 && sub_82A03D08(p[0xB]) == 1)
    {
        f[0x1E] = f[0x1F] + fNow;
        int nNew = sub_82A03F10(p[0xB]);
        pThis[0x89] = 0;
        p[0x15] = nNew;
        pThis[0x58] = 1;
        sub_82A0C160(pThis, 1);
    }
    return true;
}

// retail 82A0C798 (PROVISIONAL name; the retail function returns its result through a hidden pointer, pOut): builds a
// path-state object from the destination record at +0x54 when present (also writing it to the sub-object at +0x68),
// otherwise from the entity position, and hands it to 82A09850.
void* CFleeAgent_BuildDestination_82A0C798(void* pOut, char* pThis)
{
    char state[0x5C];
    int pDest = *(int*)(pThis + 0x54);
    *(unsigned*)state = 0x8207CAEC;
    if (pDest != 0)
    {
        *(float*)(state + 4) = *(float*)(pDest + 4);
        *(float*)(state + 8) = *(float*)(pDest + 8);
        *(float*)(state + 0xC) = *(float*)(pDest + 0xC);
        for (int i = 0; i < 16; ++i)
            *(int*)(state + 0x10 + i * 4) = 0;
        state[0x58] = 0;
        *(int*)(pThis + 0x6C) = pDest;
        *(int*)(pThis + 0x70) = -1;
        sub_82A1E478(state, pThis + 0x68);
    }
    else
    {
        int nData = *(int*)(*(int*)(pThis + 8) + 0x14);
        *(float*)(state + 4) = *(float*)(nData + 0x30);
        *(float*)(state + 8) = *(float*)(nData + 0x34);
        *(float*)(state + 0xC) = *(float*)(nData + 0x38);
        for (int i = 0; i < 16; ++i)
            *(int*)(state + 0x10 + i * 4) = 0;
        state[0x58] = 0;
    }
    sub_82A09850(pOut, state);
    return pOut;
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
        sub_82A20C20(*(int*)((char*)this + 0x24), 0); // PROVISIONAL: 2nd arg (r4) unknown at this call site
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

// retail 82A0C888 (PROVISIONAL name): agent initialiser. Caches the entity's position, looks up the property records
// (820536C0 is the string "CFleeAgent::CheckDangerVisible"), takes the speed limit (+0x90) from the max-speed record
// or the timer step, then runs the base init and the two validation virtuals (+0x28, +0x2C) before calling +0x0C.
bool CFleeAgent_Init_82A0C888(char* pThis, int nArg)
{
    int* p = (int*)pThis;
    p[0x1D] = 0;
    pThis[0x88] = 0;
    pThis[0x89] = 0;
    int nData = *(int*)(p[2] + 0x14);
    p[0x17] = *(int*)(nData + 0x30);
    p[0x18] = *(int*)(nData + 0x34);
    p[0x19] = *(int*)(nData + 0x38);
    *(float*)&p[0x1F] = 1.0f;
    pThis[0x58] = 0;
    p[0xF] = 0;
    p[0x12] = 0;
    pThis[0xC] = 1;
    p[0x25] = 0;
    p[5] = sub_82A1B228(p[2], (void*)0x82D22B08);
    p[6] = sub_82A15580(g_pKynapseTimer, (void*)0x82D1F4D8);
    int nRec = *(int*)(*(int*)(p[2] + 0x14) + 0x60);
    if (nRec != 0)
    {
        p[9] = sub_82A16C48(nRec, 0x82D2A200);
    }
    p[7] = sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    int nObj = (int)sub_82A13D68();
    p[0x21] = sub_82A12900(nObj, 0x820536C0);
    p[0x20] = sub_82A12898(nObj, 0x820536A0);
    float fSpeed = 0.0f;
    p[0x1E] = 0;
    int pLimit = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D5D8);
    if (pLimit == 0)
    {
        if (g_pKynapseTimer != 0)
            fSpeed = *(float*)((char*)g_pKynapseTimer + 0xC);
    }
    else
    {
        fSpeed = *(float*)(pLimit + 4);
    }
    *(float*)&p[0x24] = fSpeed;
    p[0x12] = -1;
    if (sub_82A1EAA8(pThis, nArg))
    {
        if (p[0x12] == -1)
            sub_82A0A1B8(pThis, 8, 0);
        void** vtbl = *(void***)pThis;
        if (((char (__fastcall*)(void*))vtbl[0x28 / 4])(pThis) != 0 && ((char (__fastcall*)(void*))vtbl[0x2C / 4])(pThis) != 0)
        {
            ((void (__fastcall*)(void*))vtbl[0xC / 4])(pThis);
            return true;
        }
    }
    return false;
}

// retail 82A0BEA8: CFleeAgent destructor body (PROVISIONAL free-function form; symbol name kept so FreeDeletingDtor_82A0C290 links).
// Releases the owned objects at +0x2C (via 82A20C20), +0x34, +0x38 and +0x44, then resets the embedded sub-object vtable.
void Dtor_82A0BEA8(void* pThis)
{
    int* p = (int*)pThis;
    *(void***)pThis = g_CFleeAgentVtbl;
    if (p[0xB] != 0)
    {
        if (p[7] != 0)
        {
            sub_82A20C20(p[7], (void*)p[0xB]); // retail passes the object to release in r4 too
            p[0xB] = 0;
        }
    }
    if (p[0xD] != 0)
    {
        g_pKynapseFree((void*)p[0xD]);
        p[0xD] = 0;
    }
    if (p[0xE] != 0)
        g_pKynapseFree((void*)p[0xE]);
    if (p[0x11] != 0)
        g_pKynapseFree((void*)p[0x11]);
    p[0x1A] = 0x8207CAEC;
    sub_82A1E988(pThis);
}

// retail 82A0BFF8 (PROVISIONAL name): false without the object at +0x94; otherwise true when either +0x3C or +0x48 is set.
bool CFleeAgent::Unknown82A0BFF8() const
{
    const int* p = (const int*)this;
    if (p[0x25] == 0)
        return false;
    if (p[0xF] != 0)
        return true;
    return p[0x12] != 0;
}

// retail 82A0C030 (PROVISIONAL name): true when +0x14 and +0x1C are non-null and +0x30 is not -1.
bool CFleeAgent::Unknown82A0C030() const
{
    const int* p = (const int*)this;
    bool bResult = true;
    if (p[5] == 0)
        bResult = false;
    if (p[7] == 0)
        bResult = false;
    if (p[0xC] == -1)
        bResult = false;
    return bResult;
}

// retail 82A0C070 (PROVISIONAL name): true when both ints at +0x80 and +0x84 are not -1.
bool CFleeAgent::Unknown82A0C070() const
{
    const int* p = (const int*)this;
    bool bResult = true;
    if (p[0x21] == -1)
        bResult = false;
    if (p[0x20] == -1)
        bResult = false;
    return bResult;
}

// retail 82A0C0A0 (PROVISIONAL name): copies the nIndex-th danger point (+0x34, 12-byte entries) and its weight (+0x38) out; false when nIndex >= count (+0x3C).
bool CFleeAgent::GetDangerPoint(unsigned nIndex, float* pPos, float* pWeight) const
{
    const int* p = (const int*)this;
    if (nIndex >= (unsigned)p[0xF])
        return false;
    const float* pEntry = (const float*)p[0xD] + nIndex * 3;
    pPos[0] = pEntry[0];
    pPos[1] = pEntry[1];
    pPos[2] = pEntry[2];
    *pWeight = ((const float*)p[0xE])[nIndex];
    return true;
}

// retail 82A0C2E8 (PROVISIONAL name): when the byte at +0x20 is clear and +0x1C and +0x2C are set, calls 82A0C160(this, 0); then clears the byte.
void CFleeAgent::Unknown82A0C2E8()
{
    char* p = (char*)this;
    if (*(unsigned char*)(p + 0x20) == 0 && *(int*)(p + 0x1C) != 0 && *(int*)(p + 0x2C) != 0)
        sub_82A0C160(p, 0);
    *(unsigned char*)(p + 0x20) = 0;
}

// retail 82A04F20 (PROVISIONAL name): returns the class key (retail 82D1CE4C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CWanderAgent_GetClassKey_82A04F20()
{
    return (const void*)0x82D1CE4C;
}

// retail 82A05B20 (PROVISIONAL name): returns the class key (retail 82D1CF60) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CShootAgent_GetClassKey_82A05B20()
{
    return (const void*)0x82D1CF60;
}

// retail 82A088B8 (PROVISIONAL name): returns the class key (retail 82D1D074) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPathWayAgent_GetClassKey_82A088B8()
{
    return (const void*)0x82D1D074;
}

// retail 82A09970 (PROVISIONAL name): returns the class key (retail 82D1D188) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CHideAgent_GetClassKey_82A09970()
{
    return (const void*)0x82D1D188;
}

// retail 82A0A960 (PROVISIONAL name): returns the class key (retail 82D1D29C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGotoAgent_GetClassKey_82A0A960()
{
    return (const void*)0x82D1D29C;
}

// retail 82A0AE48 (PROVISIONAL name): returns the class key (retail 82D1D3B0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFollowAgent_GetClassKey_82A0AE48()
{
    return (const void*)0x82D1D3B0;
}

// retail 82A0BE98 (PROVISIONAL name): returns the class key (retail 82D1D4C4) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFleeAgent_GetClassKey_82A0BE98()
{
    return (const void*)0x82D1D4C4;
}
