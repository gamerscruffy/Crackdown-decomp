// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Agents.
#include <stddef.h>
#include "ai/cPointLockQuery.h"
#include <stdlib.h>
#include <string.h>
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
extern "C" int sub_82A1EA10(void* pThis); // callee: agent base update (retail 82A1EA10)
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

// Constructor 82A08808.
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

// Constructor 82A0A908.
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

// retail 82A0A908 (PROVISIONAL layout: offsets from the constructor only)
CGotoAgent::CGotoAgent(void* pParam)
{
    char* p = (char*)this;
    sub_82A1E968(this, pParam);
    *(void***)this = g_CGotoAgentVtbl;
    *(int*)(p + 0xC) = 0;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x18) = 0.0f;
    *(float*)(p + 0x1C) = 0.0f;
}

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

// retail 82A088C8: vtable 82053420 slot 5 (PROVISIONAL name).
bool kyAgent_Slot5_82A088C8(const char* pThis)
{
    const int* p = *(int* const*)(pThis + 0x44);
    if (p == 0)
        return false;
    return p[1] != 0;
}

// retail 82A08C70: vtable 82053420 slot 10 (PROVISIONAL name).
int kyAgent_Slot10_82A08C70(const char* pThis)
{
    return *(void* const*)(pThis + 0xC) != 0 && *(void* const*)(pThis + 0x10) != 0;
}

// retail 82A08CA0: vtable 82053420 slot 11 (PROVISIONAL name): each pointer pair must be both set or both null.
int kyAgent_Slot11_82A08CA0(const char* pThis)
{
    int bValid = 1;
    void* pA = *(void* const*)(pThis + 0x1C);
    if (!pA && *(void* const*)(pThis + 0x20))
        bValid = 0;
    if (pA && !*(void* const*)(pThis + 0x20))
        bValid = 0;
    void* pB = *(void* const*)(pThis + 0x2C);
    if (!pB && *(void* const*)(pThis + 0x30))
        bValid = 0;
    if (pB && !*(void* const*)(pThis + 0x30))
        bValid = 0;
    return bValid;
}

extern float g_afKy82D224A8[3];

// retail 82A0AA50: vtable 8205357C slot 3 (PROVISIONAL name): resets the vector at +0x14.
void kyAgent_Slot3_82A0AA50(char* pThis)
{
    *(float*)(pThis + 0x14) = g_afKy82D224A8[0];
    *(float*)(pThis + 0x18) = g_afKy82D224A8[1];
    *(float*)(pThis + 0x1C) = g_afKy82D224A8[2];
}

extern void sub_82A20C20(void* pManager, void* pHandle);

// retail 82A0C0F8: vtable 8205366C slot 12 (PROVISIONAL name): retargets and releases the handle at +0x2C.
void kyAgent_Slot12_82A0C0F8(char* pThis, void* pA, void* pB)
{
    *(void**)(pThis + 0x94) = pA;
    *(void**)(pThis + 0x98) = pB;
    *(int*)(pThis + 0x54) = 0;
    if (pA)
        *(unsigned char*)(pThis + 0x88) = 0;
    if (*(void**)(pThis + 0x2C))
    {
        sub_82A20C20(*(void**)(pThis + 0x1C), *(void**)(pThis + 0x2C));
        *(void**)(pThis + 0x2C) = 0;
    }
}

// retail 82A0BF60: vtable 8205366C slot 3 (PROVISIONAL name): reset.
void kyAgent_Slot3_82A0BF60(char* pThis)
{
    *(int*)(pThis + 0x74) = 0;
    *(unsigned char*)(pThis + 0x88) = 0;
    *(unsigned char*)(pThis + 0x89) = 0;
    const char* pPos = *(const char* const*)(*(const char* const*)(pThis + 8) + 0x14);
    *(float*)(pThis + 0x5C) = *(const float*)(pPos + 0x30);
    *(float*)(pThis + 0x60) = *(const float*)(pPos + 0x34);
    *(float*)(pThis + 0x64) = *(const float*)(pPos + 0x38);
    *(float*)(pThis + 0x78) = -1.0f;
    *(int*)(pThis + 0x54) = 0;
    *(unsigned char*)(pThis + 0x58) = 0;
    if (*(void**)(pThis + 0x2C) && *(void**)(pThis + 0x1C))
    {
        sub_82A20C20(*(void**)(pThis + 0x1C), *(void**)(pThis + 0x2C));
        *(void**)(pThis + 0x2C) = 0;
    }
}


// retail 82A2E778: vtable 8205323C slot 2 (PROVISIONAL name): lazily resolves the id at +8.
bool kyAgent_Slot2_82A2E778(char* pThis, int* pOutA, int* pOutB)
{
    if (*(char**)(pThis + 4))
    {
        int* pId = (int*)(pThis + 8);
        if (*pId == -1)
        {
            void* pService = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D1F4D8);
            if (pService)
            {
                typedef void (*tResolve)(void*, void*, int*);
                ((tResolve)(*(void***)pService)[0x18 / 4])(pService, *(void**)(*(char**)(pThis + 4) + 0x10), pId);
            }
        }
        if (*pId != -1)
        {
            *pOutA = **(int**)(pThis + 4);
            *pOutB = *pId;
            return true;
        }
    }
    return false;
}

extern void* sub_82A19468(void* pTable, const void* pKey);
extern bool sub_82A1EAA8(void* pThis, void* pArg);
extern void* sub_82A1B228(void* pObj, const void* pKey);

// retail 82A0A970: vtable 8205357C slot 1 (PROVISIONAL name): initialisation; reads the optional time value.
bool kyAgent_Slot1_82A0A970(char* pThis, void* pArg)
{
    const float* pValue = (const float*)sub_82A19468(*(void**)(*(char**)(pThis + 8) + 0x14), (void*)0x82D1D5D8);
    float fValue;
    if (pValue)
        fValue = pValue[1];
    else if (g_pKynapseTimer)
        fValue = *(const float*)((const char*)g_pKynapseTimer + 0xC);
    else
        fValue = *(const float*)0x82000A94;
    *(float*)(pThis + 0x20) = fValue;
    if (sub_82A1EAA8(pThis, pArg))
    {
        *(void**)(pThis + 0xC) = sub_82A1B228(*(void**)(pThis + 8), (void*)0x82D22B08);
        *(void**)(pThis + 0x10) = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
        typedef bool (*tCheck)(void*);
        if (((tCheck)(*(void***)pThis)[0x28 / 4])(pThis))
        {
            typedef void (*tStart)(void*);
            ((tStart)(*(void***)pThis)[0xC / 4])(pThis);
            return true;
        }
    }
    return false;
}

extern const char* sub_82690BC0(const void* pNode); // XML node name (folded getter)
extern const char* sub_8290FF18(const void* pNode); // XML node value (folded getter)
class CGotoAgent;
extern void sub_82A0ABE8(void* pThis, float fSpeed);

// retail 82A1F2D0: filter vtable 82054220 slot 2 (PROVISIONAL name): true for node names starting with '_'.
bool kyAgent_IsPrivateNode_82A1F2D0(void* pThis, const void* pNode)
{
    return pNode && sub_82690BC0(pNode) && sub_82690BC0(pNode)[0] == '_';
}

// retail 82A0AD38: vtable 8205357C slot 2 (PROVISIONAL name): reads the "Speed" node.
bool kyAgent_Slot2_82A0AD38(CGotoAgent* pThis, const void* pNode)
{
    if (!pNode)
        return false;
    if (_stricmp(sub_82690BC0(pNode), "Speed") == 0 && sub_8290FF18(pNode))
    {
        float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                       : *(const float*)0x82000A94;
        pThis->SetSpeed((float)atof(sub_8290FF18(pNode)) * fScale);
        return true;
    }
    return kyAgent_IsPrivateNode_82A1F2D0(pThis, pNode);
}

extern const void* sub_82A18900(const void* pNode, unsigned int nIndex);

// retail 82A271F0: filter vtable 82054220 slot 1 (PROVISIONAL name): feeds every child except "Class" to vt+8.
bool kyAgent_ReadChildren_82A271F0(void* pThis, const char* pNode)
{
    for (unsigned int i = 0; i < *(const unsigned int*)(pNode + 0x20); i++)
    {
        if (_stricmp(sub_82690BC0(sub_82A18900(pNode, i)), "Class") != 0)
        {
            const void* pChild = sub_82A18900(pNode, i);
            typedef bool (*tRead)(void*, const void*);
            if (!((tRead)(*(void***)pThis)[8 / 4])(pThis, pChild))
                return false;
        }
    }
    return true;
}

extern int sub_82A0E630(void* pManager, const char* pName);

// retail 82A096B8: vtable 82053420 slot 2 (PROVISIONAL name): reads one path-following setting node.
bool kyAgent_Slot2_82A096B8(CPathWayAgent* pThis, const void* pNode)
{
    if (!pNode)
        return false;
    char* p = (char*)pThis;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "PathWayName") == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        if (!pValue || !*(void**)(p + 0x10))
            return false;
        int nPath = sub_82A0E630(*(void**)(p + 0x10), pValue);
        *(int*)(p + 0x44) = nPath;
        return nPath != 0;
    }
    if (_stricmp(pName, "StartingPointIndex") == 0)
    {
        int nIndex = atoi(sub_8290FF18(pNode));
        if (nIndex >= 0)
        {
            *(int*)(p + 0x48) = nIndex;
            return true;
        }
    }
    else if (_stricmp(pName, "WalkSpeed") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                           : *(const float*)0x82000A94;
            pThis->SetClampedSpeed3C((float)atof(sub_8290FF18(pNode)) * fScale);
        }
        return true;
    }
    else if (_stricmp(pName, "RunSpeed") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                           : *(const float*)0x82000A94;
            pThis->SetClampedSpeed40((float)atof(sub_8290FF18(pNode)) * fScale);
        }
        return true;
    }
    return kyAgent_IsPrivateNode_82A1F2D0(pThis, pNode);
}

// retail 82A1F068: filter vtable 82054188 slot 5 (PROVISIONAL name): as 82A271F0, feeding every child except "Class" to vt+0x18.
bool kyAgent_ReadChildren_82A1F068(void* pThis, const char* pNode)
{
    if (pNode)
    {
        for (unsigned int i = 0; i < *(const unsigned int*)(pNode + 0x20); i++)
        {
            if (_stricmp(sub_82690BC0(sub_82A18900(pNode, i)), "Class") != 0)
            {
                const void* pChild = sub_82A18900(pNode, i);
                typedef bool (*tRead)(void*, const void*);
                if (!((tRead)(*(void***)pThis)[0x18 / 4])(pThis, pChild))
                    return false;
            }
        }
    }
    return true;
}

extern void* sub_82A207C0(void* pManager, int nGraph, void* pKey);  // retail 82A207C0
extern int sub_82A208E8(void* pManager, const char* pName);         // retail 82A208E8 (traversal config lookup)
extern "C" void sub_82A0A0E0(void* pThis, int nA, int nB);          // retail 82A0A0E0
extern void sub_82A052B0(void* pThis, int nGraph, void* pData);     // retail 82A052B0
void sub_82A05318(void* pThis, float fSpeed);                       // retail 82A05318

// retail 82A0A710 (vtable 820534D4 slot 2) - PROVISIONAL name: CHideAgent reads one setting node.
bool kyAgent_Slot2_82A0A710(CHideAgent* pThis, void* pNode)
{
    if (!pNode)
        return false;
    char* p = (char*)pThis;
    if (_stricmp(sub_82690BC0(pNode), "TraversalConfig") == 0)
    {
        void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
        if (!pManager)
            return false;
        *(int*)(p + 0x34) = sub_82A208E8(pManager, sub_8290FF18(pNode));
        return true;
    }
    if (_stricmp(sub_82690BC0(pNode), "Graph") == 0)
    {
        const char* pName = sub_8290FF18(pNode);
        if (pName)
        {
            void* pManager = *(void**)(p + 0x24);
            if (!pManager)
                return false;
            int nGraph = sub_82A0E630(pManager, pName);
            if (!nGraph)
                return false;
            void* pData = sub_82A207C0(*(void**)(p + 0x24), nGraph, (void*)0x82D23EF4);
            typedef void (*tSetGraph)(void*, int, void*);
            ((tSetGraph)(*(void***)pThis)[0x30 / 4])(pThis, nGraph, pData);
            return true;
        }
    }
    else if (_stricmp(sub_82690BC0(pNode), "MaxDangerousPoints") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            sub_82A0A0E0(pThis, atoi(sub_8290FF18(pNode)), 1);
            return true;
        }
    }
    else if (_stricmp(sub_82690BC0(pNode), "MaxDangerousEntities") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            sub_82A0A1B8(pThis, atoi(sub_8290FF18(pNode)), 1);
            return true;
        }
    }
    else if (_stricmp(sub_82690BC0(pNode), "Speed") == 0 && sub_8290FF18(pNode))
    {
        float fSpeed = (float)atof(sub_8290FF18(pNode));
        float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                       : *(const float*)0x82000A94;
        pThis->SetClampedSpeed70(fSpeed * fScale);
        return true;
    }
    return kyAgent_IsPrivateNode_82A1F2D0(pThis, pNode);
}

extern "C" float g_f82000A94;
extern "C" float* sub_82A117B0(float* pOut, float* pDirection); // todo callee (retail 82A117B0)
extern "C" float* sub_82A11638(float* pOut, float* pAngles);    // todo callee (retail 82A11638)

// retail 82A05318 - PROVISIONAL name: stores the speed, clamped to the max-speed property
void sub_82A05318(void* pThis, float fSpeed)
{
    char* p = (char*)pThis;
    if (fSpeed > g_f82000A94)
    {
        int pRec = sub_82A19468(*(int*)(*(int*)(p + 8) + 0x14), 0x82D1D5D8);
        if (pRec != 0 && !(fSpeed <= *(float*)(pRec + 4)))
            *(float*)(p + 0x88) = *(float*)(pRec + 4);
        else
            *(float*)(p + 0x88) = fSpeed;
    }
}

// retail 82A05F20 - PROVISIONAL name: as 82A05318 for the field at +0x14
extern "C" void sub_82A05F20(void* pThis, float fSpeed)
{
    char* p = (char*)pThis;
    if (fSpeed > g_f82000A94)
    {
        int pRec = sub_82A19468(*(int*)(*(int*)(p + 8) + 0x14), 0x82D1D5D8);
        if (pRec == 0)
            *(float*)(p + 0x14) = fSpeed;
        else if (fSpeed > *(float*)(pRec + 4))
            *(float*)(p + 0x14) = *(float*)(pRec + 4);
    }
}

// retail 82A05C68 - PROVISIONAL name: recomputes the heading toward the target
extern "C" void sub_82A05C68(char* pThis)
{
    float afDelta[4];
    float afAngles[4];
    float afDir[4];
    const float* pTarget = (const float*)(*(char**)(pThis + 0x20) + 0x30);
    for (int i = 0; i < 3; ++i)
        afDelta[i] = pTarget[i] - ((float*)(pThis + 0x34))[i];
    sub_82A117B0(afAngles, afDelta);
    float fAngle = afAngles[1];
    if (fAngle > *(const float*)0x82001C04)
        fAngle -= *(const float*)0x820ED5EC;
    else if (fAngle < *(const float*)0x820ED5E4)
        fAngle += *(const float*)0x820ED5EC;
    *(float*)(pThis + 0x4C) = fAngle;
    float* pResult = sub_82A11638(afDir, afAngles);
    for (int j = 0; j < 3; ++j)
        ((float*)(pThis + 0x40))[j] = pResult[j];
}

// retail 82A05DD0 - PROVISIONAL name: picks a jittered direction and publishes it
extern "C" void sub_82A05DD0(char* pThis)
{
    float afAngles[4];
    float afDir[4];
    *(char*)(*(char**)(pThis + 0x7C) + 4) = 0;
    sub_82A117B0(afAngles, (float*)(pThis + 0x40));
    for (int i = 1; i >= 0; --i)
    {
        float fSpread = *(float*)(pThis + 0x2C);
        afAngles[i] += (float)rand() * fSpread * *(const float*)0x82000A8C * *(const float*)0x820ED814 - fSpread;
    }
    float* pResult = sub_82A11638(afDir, afAngles);
    float* pDir = (float*)(pThis + 0x40);
    for (int j = 0; j < 3; ++j)
        pDir[j] = pResult[j];
    char* pOut = *(char**)(pThis + 0x7C);
    for (int k = 0; k < 3; ++k)
        ((float*)(pOut + 8))[k] = pDir[k];
    pOut[4] = 1;
    const float* pPos = (const float*)(*(char**)(pThis + 0x20) + 0x30);
    for (int m = 0; m < 3; ++m)
        ((float*)(pOut + 0x14))[m] = pPos[m];
    pOut[0x20] = 1;
    pOut[4] = 1;
}

// retail 82A054A8 (vtable 8205323C slot 5) - PROVISIONAL name: CWanderAgent reads one setting node.
bool kyAgent_Slot2_82A054A8(CWanderAgent* pThis, void* pNode)
{
    if (!pNode)
        return false;
    char* p = (char*)pThis;
    const char* pNodeName = sub_82690BC0(pNode);
    if (_stricmp(pNodeName, "Graph") == 0)
    {
        const char* pName = sub_8290FF18(pNode);
        if (pName)
        {
            void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
            if (!pManager)
                return false;
            int nGraph = sub_82A0E630(pManager, pName);
            if (!nGraph)
                return false;
            sub_82A052B0(pThis, nGraph, sub_82A207C0(pManager, nGraph, (void*)0x82D23EF4));
            return true;
        }
    }
    else if (_stricmp(pNodeName, "Speed") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            float fSpeed = (float)atof(sub_8290FF18(pNode));
            float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                           : *(const float*)0x82000A94;
            sub_82A05318(pThis, fSpeed * fScale);
        }
        return true;
    }
    else if (_stricmp(pNodeName, "NextDestRadius") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            float fRadius = (float)atof(sub_8290FF18(pNode));
            float fZero = *(const float*)0x82000A94;
            fRadius *= g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC) : fZero;
            *(float*)(p + 0x8C) = fRadius < fZero ? fZero : fRadius;
        }
        return true;
    }
    else if (_stricmp(pNodeName, "NextDestNbPoints") == 0)
    {
        if (sub_8290FF18(pNode))
            p[0x90] = (char)atoi(sub_8290FF18(pNode));
        return true;
    }
    else if (_stricmp(pNodeName, "NextDestAngle") == 0)
    {
        if (sub_8290FF18(pNode))
        {
            float fAngle = (float)atof(sub_8290FF18(pNode));
            if (fAngle >= *(const float*)0x82000A94 && fAngle <= 180.0f)
                *(float*)(p + 0x94) = fAngle * 0.01745329238474369f;
        }
        return true;
    }
    return kyAgent_IsPrivateNode_82A1F2D0(pThis, pNode);
}

extern "C" int _stricmp(const char* a, const char* b); // retail 82ABD120

// retail 82A1EAA8 (vtable 82054140 slot 1) - PROVISIONAL name: kyAgent base initialisation from its XML node: a "ShareBrainAction"
// child set to yes/true/1 takes the owner's brain (+8 -> +0x18); otherwise a new one is made through that brain's metaclass.
// The other children (apart from "Class") go to the virtual loader (slot 2).
extern "C" bool sub_82A1EAA8(void* pThis, int nArg)
{
    char* p = (char*)pThis;
    void* pNode = (void*)nArg;
    unsigned int i;
    for (i = 0; i < *(unsigned int*)((char*)pNode + 0x20); i++)
    {
        const char* pName = sub_82690BC0(sub_82A18900(pNode, i));
        if (_stricmp(pName, "ShareBrainAction") == 0)
        {
            if (_stricmp(sub_8290FF18(sub_82A18900(pNode, i)), "yes") == 0 ||
                _stricmp(sub_8290FF18(sub_82A18900(pNode, i)), "true") == 0 ||
                _stricmp(sub_8290FF18(sub_82A18900(pNode, i)), "1") == 0)
            {
                if (*(char**)(p + 8) == 0)
                    return false;
                *(void**)(p + 4) = *(void**)(*(char**)(p + 8) + 0x18);
            }
        }
    }
    if (*(void**)(p + 4) == 0 && *(char**)(p + 8) != 0)
    {
        void* pBrain = *(void**)(*(char**)(p + 8) + 0x18);
        char* pMeta = (char*)((void* (*)(void*))(*(void***)pBrain)[2])(pBrain);
        *(void**)(p + 4) = (*(void* (**)(void*))(pMeta + 8))(pMeta);
    }
    for (i = 0; i < *(unsigned int*)((char*)pNode + 0x20); i++)
    {
        if (_stricmp(sub_82690BC0(sub_82A18900(pNode, i)), "Class") == 0)
            continue;
        if (_stricmp(sub_82690BC0(sub_82A18900(pNode, i)), "ShareBrainAction") == 0)
            continue;
        if ((unsigned char)((int (*)(void*, void*))(*(void***)pThis)[2])(pThis, (void*)sub_82A18900(pNode, i)) == 0)
            return false;
    }
    return true;
}

extern float sub_82A07BC8(void* pThis);                       // retail 82A07BC8 (PROVISIONAL: CShootAgent helper)
extern unsigned char sub_82A07CD0(void* pThis, void* pTarget); // retail 82A07CD0 (PROVISIONAL: CShootAgent helper)

extern "C" char g_vtbl_82053248[], g_vtbl_8205323C[], g_vtbl_8207CAEC[]; // retail 82053248 / 8205323C / 8207CAEC
extern "C" float g_f82000A94;                                            // retail 82000A94

// retail 82A052B0 - PROVISIONAL name: stores the graph and its data; with a graph it forwards to vslot 0x2C, otherwise it seeds
// the path state (+0x1C) from the body's position and restarts the request at +0x78.
void sub_82A052B0(void* pThis, int nGraph, void* pData)
{
    char* p = static_cast<char*>(pThis);
    *reinterpret_cast<int*>(p + 0x14) = nGraph;
    *reinterpret_cast<void**>(p + 0x18) = pData;
    if (nGraph)
    {
        typedef void (*GraphFn)(void*, int, void*);
        reinterpret_cast<GraphFn>((*reinterpret_cast<void***>(p))[0x2C / 4])(p, nGraph, pData);
        return;
    }
    char* pState = p + 0x1C;
    char* pExtra = p + 0x78;
    const float* pPos = reinterpret_cast<const float*>(*reinterpret_cast<char**>(*reinterpret_cast<char**>(p + 8) + 0x14) + 0x30);
    *reinterpret_cast<float*>(pState + 4) = pPos[0];
    *reinterpret_cast<float*>(pState + 8) = pPos[1];
    *reinterpret_cast<float*>(pState + 0xC) = pPos[2];
    pState[0x58] = 0;
    *reinterpret_cast<int*>(pExtra + 4) = 0;
    *reinterpret_cast<int*>(pExtra + 8) = -1;
    sub_82A1E478(pState, pExtra);
}

// retail 82A05390 - PROVISIONAL name: CShootAgent constructor body (vtable 82053248).
char* CShootAgent_Construct_82A05390(char* pThis, void* pParent)
{
    sub_82A1E968(pThis, pParent);
    char* pState = pThis + 0x1C;
    *reinterpret_cast<char**>(pThis) = g_vtbl_82053248;
    *reinterpret_cast<int*>(pThis + 0xC) = 0;
    *reinterpret_cast<int*>(pThis + 0x14) = 0;
    *reinterpret_cast<char**>(pState) = g_vtbl_8207CAEC;
    *reinterpret_cast<float*>(pState + 4) = g_f82000A94;
    *reinterpret_cast<float*>(pState + 8) = g_f82000A94;
    *reinterpret_cast<float*>(pState + 0xC) = g_f82000A94;
    int* pSlot = reinterpret_cast<int*>(pState + 0x10);
    for (int i = 0; i < 0x10; ++i)
        pSlot[i] = 0;
    pState[0x58] = 0;
    *reinterpret_cast<int*>(pThis + 0x7C) = 0;
    *reinterpret_cast<int*>(pThis + 0x80) = -1;
    *reinterpret_cast<char**>(pThis + 0x78) = g_vtbl_8205323C;
    return pThis;
}

// retail 82A05C00 (vtable 820532D0 slot 11) - PROVISIONAL name: CShootAgent: has a shooter (+0x74 or +0x78) and a weapon (+0x7C).
int CShootAgent_Slot11_82A05C00(const char* pThis)
{
    int bResult = 1;
    if (*(void* const*)(pThis + 0x74) == 0 && *(void* const*)(pThis + 0x78) == 0)
        bResult = 0;
    if (*(void* const*)(pThis + 0x7C) == 0)
        bResult = 0;
    return bResult;
}

// retail 82A06438 (vtable 820532D0 slot 3) - PROVISIONAL name: CShootAgent reset.
void CShootAgent_Slot3_82A06438(char* pThis)
{
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(float*)(pThis + 0x30) = 0.0f;
    *(float*)(pThis + 0xA4) = *(float*)(pThis + 0x98) + g_fKynapseNow;
    ((void (*)(char*))(*(void***)pThis)[13])(pThis);
    *(unsigned char*)(pThis + 0xC4) = 0;
    *(float*)(pThis + 0xA4) = -1.0f;
    *(float*)(pThis + 0xA0) = -1.0f;
    *(float*)(pThis + 0xA8) = -1.0f;
}

// Recycling lists at +0xB4 / +0xC0: a head chain (+8) is pushed onto the free chain (+0x10).
struct sShootList_82A064C0
{
    int m_nUnknown00;
    int m_nUnknown04;
    char* m_pHead;       // +0x08
    int m_nCount;        // +0x0C
    char* m_pFree;       // +0x10
    int m_nUnknown14;    // +0x14
};

// retail 82A064C0 (vtable 820532D0 slot 13) - PROVISIONAL name: CShootAgent: empties both lists.
void CShootAgent_Slot13_82A064C0(char* pThis)
{
    sShootList_82A064C0* pList = *(sShootList_82A064C0**)(pThis + 0xB4);
    while (pList->m_pHead != 0)
    {
        pList->m_pHead[0x10] = 0;
        char* pNext = *(char**)(pList->m_pHead + 0xC);
        *(char**)(pList->m_pHead + 0xC) = pList->m_pFree;
        char* pNode = pList->m_pHead;
        pList->m_pHead = pNext;
        pList->m_pFree = pNode;
    }
    pList->m_nCount = 0;
    pList->m_nUnknown14 = 0;
    pList = *(sShootList_82A064C0**)(pThis + 0xC0);
    while (pList->m_pHead != 0)
    {
        pList->m_pHead[0x18] = 0;
        char* pNext = *(char**)(pList->m_pHead + 0x14);
        *(char**)(pList->m_pHead + 0x14) = pList->m_pFree;
        char* pNode = pList->m_pHead;
        pList->m_pHead = pNext;
        pList->m_pFree = pNode;
    }
    pList->m_nCount = 0;
    pList->m_nUnknown14 = 0;
    *(unsigned char*)(pThis + 0xC4) = 0;
}

// retail 82A07E38 (vtable 820532D0 slot 5) - PROVISIONAL name: CShootAgent update of the aim point from the target (+0x20).
int CShootAgent_Slot5_82A07E38(char* pThis)
{
    if (*(void**)(pThis + 0x20) == 0)
        return 0;
    *(float*)(pThis + 0x30) = sub_82A07BC8(pThis);
    *(unsigned char*)(pThis + 0x11) = sub_82A07CD0(pThis, *(void**)(pThis + 0x20));
    if (!(*(float*)(pThis + 0x24) > 0.0f))
        return 0;
    const float* pPos = (const float*)(*(char**)(*(char**)(pThis + 8) + 0x14) + 0x30);
    *(float*)(pThis + 0x34) = pPos[0];
    *(float*)(pThis + 0x38) = pPos[1];
    *(float*)(pThis + 0x3C) = pPos[2];
    const float* pAim = *(const float**)(pThis + 0x88);
    if (pAim != 0)
    {
        *(float*)(pThis + 0x34) = pAim[1];
        *(float*)(pThis + 0x38) = pAim[2];
        *(float*)(pThis + 0x3C) = pAim[3];
    }
    return 1;
}

extern void sub_82A20C20(void* pThis, void* pItem);         // retail 82A20C20
extern void sub_82A0ADF0(void* pState, const void* pQuery); // retail 82A0ADF0

// retail 82A09AF0 (vtable 820534D4 slot 5) - PROVISIONAL name: CHideAgent: a spot is chosen (+0x34) and set (+0x64).
int CHideAgent_Slot5_82A09AF0(const char* pThis)
{
    if (*(const int*)(pThis + 0x34) == -1)
        return 0;
    return *(void* const*)(pThis + 0x64) != 0;
}

// retail 82A09A98 (vtable 820534D4 slot 7) - PROVISIONAL name: CHideAgent: releases the reserved point once.
void CHideAgent_Slot7_82A09A98(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x2C) == 0)
    {
        void* pManager = *(void**)(pThis + 0x24);
        if (pManager != 0 && *(void**)(pThis + 0x30) != 0)
            sub_82A20C20(pManager, *(void**)(pThis + 0x30));
    }
    *(unsigned char*)(pThis + 0x2C) = 0;
}

// retail 82A09B18 (vtable 820534D4 slot 10) - PROVISIONAL name: CHideAgent: fully set up.
int CHideAgent_Slot10_82A09B18(const char* pThis)
{
    int bResult = 1;
    if (*(void* const*)(pThis + 0x1C) == 0)
        bResult = 0;
    if (*(void* const*)(pThis + 0x24) == 0)
        bResult = 0;
    if (*(const int*)(pThis + 0x34) == -1)
        bResult = 0;
    return bResult;
}

// retail 82A0AE58 (vtable 820535C4 slot 5) - PROVISIONAL name: CFollowAgent: has a target (+0xC) with a non-negative value (+0x10).
int CFollowAgent_Slot5_82A0AE58(const char* pThis)
{
    if (*(void* const*)(pThis + 0xC) == 0)
        return 0;
    if (*(const float*)(pThis + 0x10) < 0.0f)
        return 0;
    return 1;
}

struct sFollowQuery_82A0B5C0
{
    unsigned int m_pVTable;  // 8207CAEC
    float m_vPos[3];
    int m_aUnknown10[16];
    int m_aUnknown50[2];
    unsigned char m_bUnknown58;
};

// retail 82A0B5C0 (vtable 820535C4 slot 3) - PROVISIONAL name: CFollowAgent restart from the owner's position.
void CFollowAgent_Slot3_82A0B5C0(char* pThis)
{
    sFollowQuery_82A0B5C0 query;
    const float* pPos = (const float*)(*(char**)(*(char**)(pThis + 8) + 0x14) + 0x30);
    *(unsigned char*)(pThis + 0xB0) = 1;
    query.m_pVTable = 0x8207CAEC;
    query.m_vPos[0] = pPos[0];
    query.m_vPos[1] = pPos[1];
    query.m_vPos[2] = pPos[2];
    for (int i = 0; i < 16; i++)
        query.m_aUnknown10[i] = 0;
    query.m_bUnknown58 = 0;
    char* pState = pThis + 0x44;
    sub_82A0ADF0(pState, &query);
    *(int*)(pThis + 0xA4) = 0;
    *(int*)(pThis + 0xA8) = -1;
    sub_82A1E478(pState, pThis + 0xA0);
    *(unsigned char*)(pThis + 0xB1) = 0;
    *(unsigned char*)(pThis + 0xB2) = 0;
    *(unsigned char*)(pThis + 0xB3) = 0;
    *(float*)(pThis + 0x24) = -1.0f;
}

// retail 82A05060 (vtable 8205323C slot 6) - PROVISIONAL name: CWanderAgent restart from the owner's position.
void CWanderAgent_Slot6_82A05060(char* pThis)
{
    char* pState = pThis + 0x1C;
    char* pExtra = pThis + 0x78;
    const float* pPos = (const float*)(*(char**)(*(char**)(pThis + 8) + 0x14) + 0x30);
    *(float*)(pState + 4) = pPos[0];
    *(float*)(pState + 8) = pPos[1];
    *(float*)(pState + 0xC) = pPos[2];
    *(unsigned char*)(pState + 0x58) = 0;
    *(int*)(pExtra + 4) = 0;
    *(int*)(pExtra + 8) = -1;
    sub_82A1E478(pState, pExtra);
    *(unsigned char*)(pThis + 0x84) = 0;
}

// retail 82A09BE0 (vtable 820534D4 slot 14) - PROVISIONAL name: CHideAgent: true when none of the registered tests
// (+0x44 objects, then the 12-byte records at +0x38) accepts the position.
int CHideAgent_Slot14_82A09BE0(char* pThis)
{
    const float* pPos;
    if (*(unsigned char*)(pThis + 0x6C) != 0)
        pPos = (const float*)(*(char**)(*(char**)(pThis + 8) + 0x14) + 0x30);
    else
        pPos = (const float*)(*(char**)(pThis + 0x54) + 4);
    unsigned int i;
    for (i = 0; i < *(unsigned int*)(pThis + 0x48); i++)
    {
        unsigned char (*pfnTest)(void*, const float*, void*) = *(unsigned char (**)(void*, const float*, void*))(pThis + 0x10);
        if (pfnTest((*(void***)(pThis + 0x44))[i], pPos, *(void**)(pThis + 0x18)))
            return 0;
    }
    for (i = 0; i < *(unsigned int*)(pThis + 0x3C); i++)
    {
        unsigned char (*pfnTest)(void*, const float*, void*) = *(unsigned char (**)(void*, const float*, void*))(pThis + 0xC);
        if (pfnTest(*(char**)(pThis + 0x38) + i * 0xC, pPos, *(void**)(pThis + 0x14)))
            return 0;
    }
    return 1;
}

// retail 82A05BD0 (vtable 820532D0 slot 10) - PROVISIONAL name: CShootAgent: whether both targets are set.
extern "C" bool CShootAgent_Slot10_82A05BD0(const char* p)
{
    bool b = true;
    if (*(void* const*)(p + 0x5C) == 0)
        b = false;
    if (*(void* const*)(p + 0x64) == 0)
        b = false;
    return b;
}

// retail 82A05C38 (vtable 820532D0 slot 12) - PROVISIONAL name: CShootAgent: whether both indices are set.
extern "C" bool CShootAgent_Slot12_82A05C38(const char* p)
{
    bool b = true;
    if (*(const int*)(p + 0x8C) == -1)
        b = false;
    if (*(const int*)(p + 0x90) == -1)
        b = false;
    return b;
}

extern "C" void sub_82A44130(void* pManager, void* pData, float* pPos); // todo callee (retail 82A44130)
extern "C" void sub_82A09318(void* pThis, float fValue);                // todo callee (retail 82A09318)
extern "C" void sub_82A09390(void* pThis, float fValue);                // todo callee (retail 82A09390)
extern "C" void sub_82A092B8(void* pThis);                              // retail 82A092B8
extern "C" void* sub_82A11B20(void* pObj, unsigned nKey);               // todo callee (retail 82A11B20)
extern "C" char sub_82A0CFA8(void* pThis);                              // todo callee (retail 82A0CFA8)
extern "C" void sub_82A0C460(void* pThis);                              // todo callee (retail 82A0C460)
extern "C" void* sub_82A0C798(void* pOut, void* pThis);                 // todo callee (retail 82A0C798)
extern "C" char sub_82A12DD8(void* pWorld, void* pArg, void* pData);    // todo callee (retail 82A12DD8)

static float Kynapse_TimeStep()
{
    return g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
}

// retail 82A05430 (vtable 82053248 slot 0): CWanderAgent deleting destructor.
void* CWanderAgent_DeletingDtor(void* pThis, unsigned nFlags)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053248;
    *(unsigned*)(p + 0x78) = 0x8207CAEC;
    *(unsigned*)(p + 0x1C) = 0x8207CAEC;
    sub_82A1E988(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A0B140 (vtable 820535C4 slot 0): CFollowAgent deleting destructor.
void* CFollowAgent_DeletingDtor(void* pThis, unsigned nFlags)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x820535C4;
    *(unsigned*)(p + 0xA0) = 0x8207CAEC;
    *(unsigned*)(p + 0x44) = 0x8207CAEC;
    sub_82A1E988(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A04F30 (vtable 82053248 slot 1) - PROVISIONAL name: CWanderAgent initialisation.
extern "C" int CWanderAgent_Slot1_82A04F30(char* pThis, int nArg)
{
    int* p = (int*)pThis;
    float* f = (float*)pThis;
    p[3] = sub_82A1B228(p[2], (void*)0x82D22B08);
    p[4] = sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
    p[5] = 0;
    p[6] = 0;
    pThis[0x90] = 0;
    f[0x25] = 45.0f;
    f[0x23] = Kynapse_TimeStep() * 45.0f;
    int nRecord = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D5D8);
    if (!nRecord)
    {
        f[0x22] = 1.0f;
        f[0x22] = Kynapse_TimeStep();
    }
    else
    {
        f[0x22] = *(float*)(nRecord + 4);
    }
    if (!sub_82A1EAA8(pThis, nArg) || !((char (*)(void*))VCALL(pThis, 0x28))(pThis))
        return 0;
    ((void (*)(void*))VCALL(pThis, 0xC))(pThis);
    return 1;
}

// retail 82A05128 (vtable 82053248 slot 6) - PROVISIONAL name: CWanderAgent update.
extern "C" int CWanderAgent_Slot6_82A05128(char* pThis)
{
    int* p = (int*)pThis;
    float* f = (float*)pThis;
    sub_82A1EA10(pThis);
    if (!p[5])
        return 0;
    void* pTarget = (void*)p[3];
    ((void (*)(void*, float))VCALL(pTarget, 0x2C))(pTarget, f[0x22]);
    if (p[4])
    {
        int nData = *(int*)(p[2] + 0x14);
        float x = *(float*)(nData + 0x30) - f[8];
        float y = *(float*)(nData + 0x34) - f[9];
        float z = *(float*)(nData + 0x38) - f[10];
        if (z * z + y * y + x * x < 100.0f)
            sub_82A44E30((void*)p[4], (void*)nData, &f[8], 0.0f);
    }
    pTarget = (void*)p[3];
    if (((char (*)(void*, int*))VCALL(pTarget, 0x24))(pTarget, &p[7]))
    {
        void* pOwner = (void*)p[1];
        ((void (*)(void*, int))VCALL(pOwner, 4))(pOwner, *(int*)(p[3] + 8));
        pTarget = (void*)p[3];
        char cReached = ((char (*)(void*))VCALL(pTarget, 0x40))(pTarget);
        pThis[0x84] = cReached;
        if (cReached)
        {
            if (p[4])
                sub_82A44130((void*)p[4], *(void**)(p[2] + 0x14), &f[8]);
            ((void (*)(void*))VCALL(pThis, 0x2C))(pThis);
        }
    }
    else
    {
        pTarget = (void*)p[3];
        if (((int (*)(void*))VCALL(pTarget, 0x48))(pTarget) == 2)
        {
            ((void (*)(void*))VCALL(pThis, 0x2C))(pThis);
            pThis[0x84] = 0;
        }
    }
    return 1;
}

// retail 82A094B8 (vtable 82053420 slot 1) - PROVISIONAL name: CPathWayAgent initialisation.
extern "C" bool CPathWayAgent_Slot1_82A094B8(char* pThis, int nArg)
{
    int* p = (int*)pThis;
    p[0x14] = 0;
    p[0x16] = 0;
    pThis[0x4F] = 0;
    p[0x18] = 0;
    pThis[0x54] = 0;
    pThis[0x5C] = 0;
    pThis[0x4E] = 0;
    if (nArg)
    {
        p[3] = sub_82A1B228(p[2], (void*)0x82D22B08);
        p[4] = sub_82A15580(g_pKynapseTimer, (void*)0x82D1EFB8);
        p[5] = sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
        if (((char (*)(void*))VCALL(pThis, 0x28))(pThis))
        {
            p[6] = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D5D8);
            if (p[6])
                sub_82A09318(pThis, *(float*)(p[6] + 4));
            if (p[6])
                sub_82A09390(pThis, *(float*)(p[6] + 4));
            if (sub_82A1EAA8(pThis, nArg))
            {
                sub_82A092B8(pThis);
                p[0xD] = (int)sub_82A11B20(*(void**)(p[3] + 8), 0x82D1DA28);
                p[0xE] = (int)sub_82A11B20(*(void**)(p[3] + 8), 0x82D1E604);
                p[7] = (int)sub_82A11B20((void*)p[1], 0x82D1DA28);
                p[8] = (int)sub_82A11B20((void*)p[1], 0x82D1E604);
                p[0xB] = (int)sub_82A11B20((void*)p[1], 0x82D1D800);
                p[0xC] = (int)sub_82A11B20((void*)p[1], 0x82D1E0A0);
                p[9] = (int)sub_82A11B20((void*)p[1], 0x82D1E4F0);
                p[0xA] = (int)sub_82A11B20((void*)p[1], 0x82D1E3DC);
                return ((char (*)(void*))VCALL(pThis, 0x2C))(pThis) != 0;
            }
        }
    }
    return false;
}

// retail 82A0D1D0 (vtable 8205366C slot 6) - PROVISIONAL name: CFleeAgent update.
extern "C" int CFleeAgent_Slot6_82A0D1D0(char* pThis)
{
    int* p = (int*)pThis;
    sub_82A1EA10(pThis);
    pThis[0x20] = 1;
    if (pThis[0xC])
    {
        void* pWorld = sub_82A13D68();
        if (sub_82A12DD8(pWorld, (void*)p[0x21], *(void**)(p[2] + 0x14)))
        {
            pThis[0x88] = sub_82A0CFA8(pThis);
            *(float*)(pThis + 0x8C) = g_fKynapseNow;
        }
    }
    if (!pThis[0xC] || !pThis[0x88])
    {
        sub_82A0C460(pThis);
    }
    else if (p[0xB])
    {
        sub_82A0C160(pThis, 1);
        *(float*)(pThis + 0x78) = g_fKynapseNow;
    }
    if (pThis[0x58] && !pThis[0x88] && !pThis[0x89])
    {
        void* pTarget = (void*)p[5];
        ((void (*)(void*, float))VCALL(pTarget, 0x2C))(pTarget, *(float*)(pThis + 0x90));
        pTarget = (void*)p[5];
        float fOldA = *(float*)((char*)pTarget + 0x14);
        float fOldB = *(float*)((char*)pTarget + 0x18);
        float fStep = Kynapse_TimeStep();
        ((void (*)(void*, float, float))VCALL(pTarget, 0x30))(pTarget, fStep, Kynapse_TimeStep() * 2.0f);
        char aBuffer[0x80];
        void* pGoal = sub_82A0C798(aBuffer, pThis);
        pTarget = (void*)p[5];
        if (((char (*)(void*, void*))VCALL(pTarget, 0x24))(pTarget, pGoal))
        {
            void* pOwner = (void*)p[1];
            ((void (*)(void*, int))VCALL(pOwner, 4))(pOwner, *(int*)(p[5] + 8));
            pTarget = (void*)p[5];
            if (((char (*)(void*))VCALL(pTarget, 0x40))(pTarget))
            {
                pThis[0x89] = 1;
                pThis[0x58] = 0;
            }
        }
        pTarget = (void*)p[5];
        ((void (*)(void*, float, float))VCALL(pTarget, 0x30))(pTarget, fOldA, fOldB);
        pTarget = (void*)p[5];
        if (((int (*)(void*))VCALL(pTarget, 0x48))(pTarget) == 2)
            return 0;
    }
    return 1;
}

// retail 82A0A588 (vtable 820534D4 slot 1) - PROVISIONAL name: CHideAgent initialisation.
extern "C" int CHideAgent_Slot1_82A0A588(char* pThis, int nArg)
{
    int* p = (int*)pThis;
    p[7] = sub_82A1B228(p[2], (void*)0x82D22B08);
    p[9] = sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    p[10] = sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
    p[8] = sub_82A15580(g_pKynapseTimer, (void*)0x82D1F4D8);
    p[0x1D] = -1;
    if (p[7] && p[9])
    {
        int nRecord = sub_82A19468(*(int*)(p[2] + 0x14), 0x82D1D5D8);
        int nValue;
        if (!nRecord)
            nValue = g_pKynapseTimer ? *(int*)((char*)g_pKynapseTimer + 0xC) : 0;
        else
            nValue = *(int*)(nRecord + 4);
        p[0x1C] = nValue;
        p[0x12] = -1;
        if (sub_82A1EAA8(pThis, nArg))
        {
            if (p[0x12] == -1)
                sub_82A0A1B8(pThis, 8, 0);
            int nObj = (int)sub_82A13D68();
            p[0x1D] = sub_82A12898(nObj, 0x82053510);
            p[0xC] = 0;
            if (((char (*)(void*))VCALL(pThis, 0x28))(pThis) && ((char (*)(void*))VCALL(pThis, 0x2C))(pThis))
            {
                ((void (*)(void*))VCALL(pThis, 0xC))(pThis);
                return 1;
            }
        }
    }
    return 0;
}

extern void cPedestrianWanderAgent_NormalizeVec_82185DC0(float* pOut, const float* pIn);
extern "C" void sub_82A069F8(void* pOut, void* pPath, float* pPos, void* pCallback); // todo callee (retail 82A069F8)
extern "C" const float unk_82BA2BE4[3];
extern "C" const char unk_82054D54[];

struct KyShootCallback82054D54
{
    const void* m_pVtbl;
    int         m_nUnknown04;
};

// PROVISIONAL name: CShootAgent vtable slot 15 (per 820532D0): samples shot positions either side of the line.
extern "C" int CShootAgent_Slot15_82A073D8(char* p)
{
    char* pList = *(char**)(p + 0xC0);
    while (*(char**)(pList + 8))
    {
        *(*(char**)(pList + 8) + 0x18) = 0;
        char* pNext = *(char**)(*(char**)(pList + 8) + 0x14);
        *(void**)(*(char**)(pList + 8) + 0x14) = *(void**)(pList + 0x10);
        char* pNode = *(char**)(pList + 8);
        *(char**)(pList + 8) = pNext;
        *(char**)(pList + 0x10) = pNode;
    }
    *(int*)(pList + 0xC) = 0;
    *(int*)(pList + 0x14) = 0;
    *(float*)(p + 0xA8) = *(float*)(p + 0x9C) + g_fKynapseNow;
    char* pTarget = *(char**)(p + 0x20);
    float* pPos = (float*)(*(char**)(*(char**)(p + 8) + 0x14) + 0x30);
    float* pTargetPos = (float*)(pTarget + 0x30);
    bool bSame = pPos[0] == pTargetPos[0] && pPos[1] == pTargetPos[1] && pPos[2] == pTargetPos[2];
    if (bSame)
        return 0;
    float fDx = pPos[0] - pTargetPos[0];
    float fDy = pPos[1] - pTargetPos[1];
    float fDz = pPos[2] - pTargetPos[2];
    float afCross[3];
    float afSide[3];
    afCross[0] = unk_82BA2BE4[2] * fDy - fDz * unk_82BA2BE4[1];
    afCross[1] = fDz * unk_82BA2BE4[0] - unk_82BA2BE4[2] * fDx;
    afCross[2] = unk_82BA2BE4[1] * fDx - unk_82BA2BE4[0] * fDy;
    cPedestrianWanderAgent_NormalizeVec_82185DC0(afSide, afCross);
    bool bPlus = true;
    float fDistance = *(float*)(p + 0xBC);
    if (*(unsigned char*)(p + 0xB8))
    {
        float fSideX = afSide[0];
        float fSideY = afSide[1];
        float fSideZ = afSide[2];
        unsigned char i = 0;
        do
        {
            float x = fSideX * fDistance;
            float y = fSideY * fDistance;
            float z = fSideZ * fDistance;
            float* pFrom = (float*)(*(char**)(*(char**)(p + 8) + 0x14) + 0x30);
            float afTry[3];
            char aOut[8];
            KyShootCallback82054D54 callback;
            if (bPlus)
            {
                afTry[0] = x + pFrom[0];
                afTry[1] = pFrom[1] + y;
                afTry[2] = pFrom[2] + z;
                callback.m_pVtbl = unk_82054D54;
                callback.m_nUnknown04 = 0;
                sub_82A069F8(aOut, *(void**)(p + 0xC0), afTry, &callback);
                bPlus = false;
                *(unsigned*)aOut = 0x8207CAEC;
            }
            else
            {
                afTry[0] = pFrom[0] - x;
                afTry[1] = pFrom[1] - y;
                afTry[2] = pFrom[2] - z;
                callback.m_pVtbl = unk_82054D54;
                callback.m_nUnknown04 = 0;
                sub_82A069F8(aOut, *(void**)(p + 0xC0), afTry, &callback);
                fDistance = *(float*)(p + 0xBC) + fDistance;
                bPlus = true;
                *(unsigned*)aOut = 0x8207CAEC;
            }
        } while (++i < *(unsigned char*)(p + 0xB8));
    }
    p[0xD4] = 0;
    p[0xC4] = 1;
    return 1;
}

extern float* sub_82A0AF18(float* pOut, void* pAgent); // todo callee (retail 82A0AF18)

struct KyPathState8207CAEC
{
    unsigned m_nVtbl;
    float    m_afPosition[3];
    int      m_nUnknown10[16];
    char     m_Unknown50[8];
    char     m_bUnknown58;
};

// PROVISIONAL name: CFollowAgent vtable slot 12: repositions the follow goal and relocks points.
extern "C" void CFollowAgent_Slot12_82A0B670(char* p)
{
    char* pState = p + 0x44;
    if (*(float*)(p + 0x10) != 0.0f)
    {
        float* pPos = (float*)(p + 0x48);
        float afPrevious[3];
        float afBuffer[4];
        afPrevious[0] = pPos[0];
        afPrevious[1] = pPos[1];
        afPrevious[2] = pPos[2];
        float* pNew = sub_82A0AF18(afBuffer, p);
        *(float*)(pState + 4) = pNew[0];
        *(float*)(pState + 8) = pNew[1];
        *(float*)(pState + 0xC) = pNew[2];
        pState[0x58] = 0;
        float* pFrom = (float*)(*(char**)(*(char**)(p + 8) + 0x14) + 0x30);
        KyPathState8207CAEC query;
        query.m_nVtbl = 0x8207CAEC;
        query.m_afPosition[0] = pFrom[0];
        query.m_afPosition[1] = pFrom[1];
        query.m_afPosition[2] = pFrom[2];
        for (int i = 0; i < 16; ++i)
            query.m_nUnknown10[i] = 0;
        query.m_bUnknown58 = 0;
        char aResult[0x90];
        sub_82A09850(aResult, pState);
        typedef char (*TestFn)(void*, void*, void*);
        void* pTester = *(void**)(p + 0x18);
        char bFound = (*(TestFn**)pTester)[0x4C / 4](pTester, &query, aResult);
        void* pLock = *(void**)(p + 0x1C);
        if (!bFound)
        {
            if (pLock)
                sub_82A44130(pLock, *(void**)(*(char**)(p + 8) + 0x14), afPrevious);
        }
        else
        {
            if (!pLock)
                return;
            sub_82A44130(pLock, *(void**)(*(char**)(p + 8) + 0x14), afPrevious);
            if (!(*(cPointLockQuery**)(p + 0x1C))->FindFirst(pPos, *(float*)(p + 0x40)))
            {
                sub_82A44E30(*(void**)(p + 0x1C), *(void**)(*(char**)(p + 8) + 0x14), pPos, 0.0f);
                p[0xB2] = 0;
                return;
            }
        }
        float* pGoal = (float*)(*(char**)(p + 0xC) + 0x30);
        *(float*)(pState + 4) = pGoal[0];
        *(float*)(pState + 8) = pGoal[1];
        *(float*)(pState + 0xC) = pGoal[2];
        pState[0x58] = 0;
        sub_82A1E478(pState, p + 0xA0);
    }
    else
    {
        float* pGoal = (float*)(*(char**)(p + 0xC) + 0x30);
        KyPathState8207CAEC state;
        state.m_nVtbl = 0x8207CAEC;
        state.m_afPosition[0] = pGoal[0];
        state.m_afPosition[1] = pGoal[1];
        state.m_afPosition[2] = pGoal[2];
        for (int i = 0; i < 16; ++i)
            state.m_nUnknown10[i] = 0;
        state.m_bUnknown58 = 0;
        sub_82A0ADF0(p + 0x44, &state);
    }
    p[0xB2] = 1;
}

extern "C" void sub_82A11980(void* p); // retail 82A11980

// retail 82A1EA10 (agent base vtable 82054140 slot 6): releases the object at +4 unless it is the owner's (+8 -> +0x18).
extern "C" int sub_82A1EA10(void* pThis)
{
    char* p = (char*)pThis;
    void* pObj = *(void**)(p + 4);
    if (pObj != *(void**)(*(char**)(p + 8) + 0x18))
        sub_82A11980(pObj);
    return 1;
}

extern "C" void sub_82A19AA0(void* pArg, void* pThis);                     // retail 82A19AA0
extern "C" void kyFilter_AddNode_82A19A00(void* pArg, void* pThis);                     // retail 82A19A00
extern "C" void sub_82A15320(void* pOwner, void* pIterator);               // retail 82A15320
extern "C" void sub_82A1C280(void* pOut, void* pList, void* pValue, void* pIterator); // retail 82A1C280
extern "C" void* g_apNodeIteratorVtbl_8207CAEC[];                          // retail 8207CAEC

struct sNodeIterator
{
    void** m_pVtbl;
    char* m_pNode;
};

extern "C" void* g_apNodeIteratorVtbl_82054D54[];                          // retail 82054D54
struct KyList_82A06770 { virtual void* Destroy(int nFlag) = 0; };
extern "C" void* sub_82A06770(void* pMem, void* pParam);                   // retail 82A06770
extern "C" void sub_82A196C0(void* pOut, void* pList, void* pValue, void* pIterator); // retail 82A196C0 (list insert)

// retail 82A19A00 (PROVISIONAL name): adds pItem to the list at pOwner+0x2C, replacing a full list with one twice the size.
extern "C" void kyFilter_AddNode_82A19A00(void* pOwner, void* pItem)
{
    char* p = (char*)pOwner;
    void* pValue = pItem;
    char* pList = *(char**)(p + 0x2C);
    int nCapacity = *(int*)(pList + 0x18);
    if (*(int*)(pList + 0x14) == nCapacity)
    {
        if (pList)
        {
            ((KyList_82A06770*)pList)->Destroy(1);
            *(void**)(p + 0x2C) = 0;
        }
        void* pMem = sub_82185520(0x1C);
        *(void**)(p + 0x2C) = pMem ? sub_82A06770(pMem, (void*)(nCapacity << 1)) : 0;
    }
    sNodeIterator it;
    char out[8];
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    it.m_pNode = 0;
    sub_82A196C0(out, *(void**)(p + 0x2C), &pValue, &it);
}

// retail 82A19AA0 (PROVISIONAL name): removes the node holding pItem from the list at pOwner+0x2C.
extern "C" void kyFilter_RemoveNode_82A19AA0(void* pOwner, void* pItem)
{
    char* pList = *(char**)((char*)pOwner + 0x2C);
    sNodeIterator it;
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    for (it.m_pNode = *(char**)(pList + 8); it.m_pNode != 0; it.m_pNode = *(char**)(it.m_pNode + 0xC))
    {
        if (*(void**)(it.m_pNode + 4) == pItem)
        {
            sub_82A15320(pList, &it);
            return;
        }
    }
}

// retail 82A1F330 (filter vtable 82054188 slot 3): detaches pArg, then removes its node from the list at this+8 -> +8.
extern "C" void sub_82A1F330(void* pThis, void* pArg)
{
    kyFilter_RemoveNode_82A19AA0(pArg, pThis);
    char* pList = *(char**)((char*)pThis + 8);
    sNodeIterator it;
    it.m_pVtbl = g_apNodeIteratorVtbl_8207CAEC;
    for (it.m_pNode = *(char**)(pList + 8); it.m_pNode != 0; it.m_pNode = *(char**)(it.m_pNode + 0xC))
    {
        if (*(void**)(it.m_pNode + 4) == pArg)
        {
            sub_82A15320(pList, &it);
            return;
        }
    }
}

// retail 82A1F110 (filter vtable 82054188 slot 2): adds pArg to the list at this+8 unless it is full (+0x14 == +0x18).
extern "C" int sub_82A1F110(void* pThis, void* pArg)
{
    char* pList = *(char**)((char*)pThis + 8);
    if (*(int*)(pList + 0x14) == *(int*)(pList + 0x18))
        return 0;
    void* pValue = pArg;
    sNodeIterator it;
    it.m_pVtbl = g_apNodeIteratorVtbl_8207CAEC;
    it.m_pNode = 0;
    sNodeIterator out;
    sub_82A1C280(&out, pList, &pValue, &it);
    out.m_pVtbl = g_apNodeIteratorVtbl_8207CAEC;
    kyFilter_AddNode_82A19A00(pArg, pThis);
    return 1;
}

// retail 82A08808 (PROVISIONAL layout: offsets from the constructor only)
CPathWayAgent::CPathWayAgent(void* pParam)
{
    char* p = (char*)this;
    sub_82A1E968(this, pParam);
    *(void***)this = g_CPathWayAgentVtbl;
    float f = 0.0f;
    *(float*)(p + 0x3C) = f;
    *(int*)(p + 0xC) = 0;
    *(float*)(p + 0x40) = f;
    *(int*)(p + 0x10) = 0;
    *(float*)(p + 0x50) = f;
    *(int*)(p + 0x18) = 0;
    *(float*)(p + 0x58) = f;
    *(int*)(p + 0x1C) = 0;
    *(float*)(p + 0x60) = f;
    for (int i = 0x20; i <= 0x38; i += 4)
        *(int*)(p + i) = 0;
    *(int*)(p + 0x44) = 0;
    *(int*)(p + 0x48) = 0;
    p[0x4C] = 1;
    p[0x4D] = 1;
    p[0x4E] = 0;
    p[0x4F] = 0;
    p[0x54] = 0;
    p[0x5C] = 0;
}

extern const float Glob_82D224A8[3];   // retail 82D224A8 (zero vector)

// retail 82A05A40 (PROVISIONAL name): CShootAgent constructor (vtable 820532D0).
void* CShootAgent_Ctor_82A05A40(char* p, void* pParam)
{
    sub_82A1E968(p, pParam);
    float f = 0.0f;
    *(float*)(p + 0x24) = f;
    *(float*)(p + 0x28) = f;
    *(float*)(p + 0x2C) = f;
    *(float*)(p + 0x30) = f;
    *(unsigned*)p = 0x820532D0;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x20) = 0;
    *(float*)(p + 0x34) = Glob_82D224A8[0];
    *(float*)(p + 0x38) = Glob_82D224A8[1];
    *(float*)(p + 0x3C) = Glob_82D224A8[2];
    *(float*)(p + 0x40) = f;
    *(float*)(p + 0x44) = f;
    *(float*)(p + 0x48) = f;
    *(float*)(p + 0x50) = f;
    *(float*)(p + 0x54) = f;
    *(float*)(p + 0x58) = f;
    *(int*)(p + 0x5C) = 0;
    *(float*)(p + 0xAC) = 0.5f;
    *(int*)(p + 0x60) = 0;
    *(float*)(p + 0xBC) = f;
    *(int*)(p + 0x64) = 0;
    *(int*)(p + 0x68) = 0;
    *(int*)(p + 0x6C) = 0;
    *(int*)(p + 0x70) = 0;
    p[0xB0] = 0x14;
    *(int*)(p + 0xB4) = 0;
    p[0xB8] = 0x14;
    *(int*)(p + 0xC0) = 0;
    *(float*)(p + 0xC8) = f;
    *(float*)(p + 0xCC) = f;
    *(float*)(p + 0xD0) = f;
    return p;
}

// retail 82A05B30 (PROVISIONAL name): CShootAgent destructor body; deletes the two owned objects (+0xC0, +0xB4).
void CShootAgent_DtorBody_82A05B30(int* p)
{
    void* pOwned = (void*)p[0x30];
    *(unsigned*)p = 0x820532D0;
    if (pOwned && pOwned)
    {
        (*(void (***)(void*, int))pOwned)[0](pOwned, 1);
        p[0x30] = 0;
    }
    pOwned = (void*)p[0x2D];
    if (pOwned && pOwned)
    {
        (*(void (***)(void*, int))pOwned)[0](pOwned, 1);
        p[0x2D] = 0;
    }
    sub_82A1E988(p);
}

extern "C" void* sub_82A06770(void* pMem, void* pParam); // retail 82A06770 (0x1C list constructor)

// retail 82A1F1E8 (PROVISIONAL name): composite filter (vtable 82054188) constructor: keeps a copy of the name and a new child list.
void* kyCompositeFilter_Ctor_82A1F1E8(char* pThis, void* pParam, const char* pName)
{
    *(unsigned*)pThis = 0x82054188;
    *(int*)(pThis + 0x10) = 0;
    *(unsigned*)(pThis + 0xC) = 0x82054D54;
    pThis[0x14] = 0;
    if (!pName)
    {
        *(char**)(pThis + 4) = 0;
    }
    else
    {
        const char* q = pName;
        while (*q++) {}
        char* pCopy = (char*)sub_82185520((size_t)(q - pName));
        *(char**)(pThis + 4) = pCopy;
        char c;
        do
        {
            c = *pName++;
            *pCopy++ = c;
        } while (c);
    }
    void* pList = sub_82185520(0x1C);
    if (pList)
        pList = sub_82A06770(pList, pParam);
    *(void**)(pThis + 8) = pList;
    return pThis;
}

// retail 82A1E0E0 (PROVISIONAL name): appends pItem to the list at pThis+8 when it is not full.
extern "C" int kyList_TryAdd_82A1E0E0(void* pThis, void* pItem)
{
    char* p = (char*)pThis;
    if (*(int*)(*(char**)(p + 8) + 0x18) == *(int*)(*(char**)(p + 8) + 0x14))
        return 0;
    void* pValue = pItem;
    sNodeIterator it;
    char out[8];
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    it.m_pNode = 0;
    sub_82A196C0(out, *(void**)(p + 8), &pValue, &it);
    return 1;
}

// retail 82A1E150 (PROVISIONAL name): removes pItem from the list at pThis+8.
extern "C" int kyList_Remove_82A1E150(void* pThis, void* pItem)
{
    char* pList = *(char**)((char*)pThis + 8);
    sNodeIterator it;
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    for (it.m_pNode = *(char**)(pList + 8); it.m_pNode != 0; it.m_pNode = *(char**)(it.m_pNode + 0xC))
    {
        if (*(void**)(it.m_pNode + 4) == pItem)
        {
            sub_82A15320(*(void**)((char*)pThis + 8), &it);
            return 1;
        }
    }
    return 0;
}

// retail 82A20B98 (PROVISIONAL name): pops the first value of entry nIndex's list (at +8 of the entry).
extern "C" int kyList_PopEntry_82A20B98(char* pThis, unsigned nIndex)
{
    if (nIndex <= *(unsigned*)(pThis + 0x20))
    {
        char* pEntry = *(char**)(*(char**)(pThis + 0x18) + nIndex * 8 + 4);
        sNodeIterator it;
        it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
        it.m_pNode = *(char**)(pEntry + 0x10);
        if (it.m_pNode != 0)
        {
            int nValue = *(int*)(it.m_pNode + 4);
            sub_82A15320(pEntry + 8, &it);
            return nValue;
        }
    }
    return 0;
}

extern "C" void sub_82A2F758(void* pList, void* pIterator);     // retail 82A2F758

// retail 82A301A8 (PROVISIONAL name): removes the node matching all three keys from the list at pThis+0x20.
extern "C" void kyList_RemoveTriple_82A301A8(char* pThis, int nA, int nB, int nC)
{
    char* pList = *(char**)(pThis + 0x20);
    sNodeIterator it;
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    for (it.m_pNode = *(char**)(pList + 8); it.m_pNode != 0; it.m_pNode = *(char**)(it.m_pNode + 0x14))
    {
        if (*(int*)(it.m_pNode + 4) == nA && *(int*)(it.m_pNode + 8) == nB && *(int*)(it.m_pNode + 0xC) == nC)
        {
            sub_82A2F758(pList, &it);
            return;
        }
    }
}

// retail 82A09B58: vtable 820534D4 slot 11 (PROVISIONAL name): CHideAgent: a point index is set.
extern "C" bool CHideAgent_Slot11_82A09B58(char* p)
{
    return *(int*)(p + 0x74) != -1;
}

// retail 82A0AEA8: vtable 820535C4 slot 11 (PROVISIONAL name): CFollowAgent: a target index is set.
extern "C" bool CFollowAgent_Slot11_82A0AEA8(char* p)
{
    return *(int*)(p + 0x20) != -1;
}

// retail 82A05DB0: vtable 820532D0 slot 17 (PROVISIONAL name): CShootAgent: restarts the aim delay.
extern "C" void CShootAgent_Slot17_82A05DB0(char* p)
{
    *(int*)(p + 0xC) = 0;
    *(float*)(p + 0xA4) = *(float*)(p + 0x98) + g_fKynapseNow;
}

// retail 82A04510 - PROVISIONAL name: fetches the handle of the current entry
extern "C" int sub_82A04510(char* pThis, int* pOut)
{
    int nIndex = *(int*)(pThis + 0x38);
    if (nIndex == -1)
        return 0;
    char* pList = *(char**)(pThis + 4);
    int nEntry = 0;
    if ((unsigned)nIndex < *(unsigned*)(pList + 0xC))
    {
        int* pEntry = (int*)(*(char**)(pList + 0x18) + nIndex * 0x14);
        if (*pEntry != -1)
            nEntry = (int)pEntry;
    }
    *pOut = nEntry;
    return nEntry != 0;
}

// retail 82A04BA0 - PROVISIONAL name: returns the word at +4 through the out param
extern "C" int sub_82A04BA0(char* pThis, int* pOut)
{
    *pOut = *(int*)(pThis + 4);
    return 1;
}

// retail 82A06008 - PROVISIONAL name: whether the entity is one of the tracked ones
extern "C" bool sub_82A06008(char* pThis, char* pFrom, char* pEntity)
{
    if (*(unsigned*)(pFrom + 0x60) == *(unsigned*)(pThis + 8))
    {
        unsigned nTarget = *(unsigned*)(pEntity + 0x60);
        if (nTarget != 0)
        {
            unsigned nCount = *(unsigned*)(pThis + 0x78);
            unsigned* pList = *(unsigned**)(pThis + 0x70);
            for (unsigned i = 0; i < nCount; ++i)
                if (pList[i] == nTarget)
                    return true;
        }
    }
    return false;
}

// retail 82A092B8 - PROVISIONAL name: wraps the path-way index and clears the state flags
extern "C" void sub_82A092B8(void* pThis)
{
    char* p = (char*)pThis;
    unsigned nIndex = *(unsigned*)(p + 0x48);
    if (nIndex == 0 || nIndex >= *(unsigned*)(*(char**)(p + 0x44) + 8))
    {
        if (p[0x4E] != 0)
            *(unsigned*)(p + 0x48) = *(unsigned*)(*(char**)(p + 0x44) + 8) - 1;
        else
            *(unsigned*)(p + 0x48) = 0;
    }
    p[0x4C] = 0;
    p[0x4D] = 0;
    p[0x4F] = 0;
    p[0x54] = 0;
    p[0x5C] = 0;
}

// retail 82A09848 - PROVISIONAL name: tail call into 82A092B8
extern "C" void sub_82A09848(void* pThis)
{
    sub_82A092B8(pThis);
}

// retail 82A09B70 - PROVISIONAL name: copies the path point at an index
extern "C" int sub_82A09B70(char* pThis, unsigned nIndex, float* pOut)
{
    if (nIndex >= *(unsigned*)(pThis + 0x3C))
        return 0;
    const float* pPoint = (const float*)(*(char**)(pThis + 0x38) + nIndex * 0xC);
    for (int i = 0; i < 3; ++i)
        pOut[i] = pPoint[i];
    return 1;
}

// retail 82A09BB0 - PROVISIONAL name: fetches the word at an index
extern "C" int sub_82A09BB0(char* pThis, unsigned nIndex, int* pOut)
{
    if (nIndex >= *(unsigned*)(pThis + 0x48))
        return 0;
    *pOut = (*(int**)(pThis + 0x44))[nIndex];
    return 1;
}

// retail 82A0AE90 - PROVISIONAL name: whether the word at +0x18 is set
extern "C" bool sub_82A0AE90(char* pThis)
{
    return *(int*)(pThis + 0x18) != 0;
}

struct KynapsePoint_82A0A0E0
{
    float m_af[3];
    KynapsePoint_82A0A0E0()
    {
        for (int i = 0; i < 3; ++i)
            m_af[i] = g_f82000A94;
    }
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A0A0E0 - PROVISIONAL name: grows the path point buffer
extern "C" void sub_82A0A0E0(void* pThis, int nCount, int bForce)
{
    char* p = (char*)pThis;
    if ((char)bForce == 0 && (unsigned)nCount <= *(unsigned*)(p + 0x40))
        return;
    void* pOld = *(void**)(p + 0x38);
    *(unsigned*)(p + 0x40) = nCount;
    if (pOld != 0)
    {
        if (pOld != 0)
        {
            g_pKynapseFree(pOld);
            *(void**)(p + 0x38) = 0;
        }
    }
    unsigned n = *(unsigned*)(p + 0x40);
    if (n == 0)
        *(void**)(p + 0x38) = 0;
    else
        *(KynapsePoint_82A0A0E0**)(p + 0x38) = new KynapsePoint_82A0A0E0[n];
    *(int*)(p + 0x3C) = 0;
}

// retail 82A0A1B8 - PROVISIONAL name: grows the path handle buffer
extern "C" void sub_82A0A1B8(void* pThis, int nCount, int bForce)
{
    char* p = (char*)pThis;
    if ((char)bForce == 0 && (unsigned)nCount <= *(unsigned*)(p + 0x4C))
        return;
    void* pOld = *(void**)(p + 0x44);
    *(unsigned*)(p + 0x4C) = nCount;
    if (pOld != 0)
        g_pKynapseFree(pOld);
    unsigned n = *(unsigned*)(p + 0x4C);
    if (n == 0)
        *(void**)(p + 0x44) = 0;
    else
        *(void**)(p + 0x44) = sub_82185520(n > 0x3FFFFFFF ? 0xFFFFFFFF : n * 4);
    *(int*)(p + 0x48) = 0;
}

extern "C" float* sub_82A11638(float* pOut, float* pAngles);

// retail 82A0AF18 - PROVISIONAL name: the point a target view looks at, else the owner position
extern "C" void sub_82A0AF18(float* pOut, char* pView)
{
    char* pTarget = *(char**)(pView + 0xC);
    if (pTarget != 0)
    {
        float afAngles[4];
        float afDir[4];
        for (int i = 0; i < 3; ++i)
            afAngles[i] = ((const float*)(pTarget + 0x3C))[i];
        afAngles[1] += *(const float*)(pView + 0x14);
        afAngles[0] = g_f82000A94;
        sub_82A11638(afDir, afAngles);
        float fScale = *(const float*)(pView + 0x10);
        const float* pBase = (const float*)(*(char**)(pView + 0xC) + 0x30);
        for (int j = 0; j < 3; ++j)
            pOut[j] = pBase[j] + afDir[j] * fScale;
    }
    else
    {
        const float* pPos = (const float*)(*(char**)(*(char**)(pView + 8) + 0x14) + 0x30);
        for (int k = 0; k < 3; ++k)
            pOut[k] = pPos[k];
    }
}

extern "C" char g_vtbl_820535C4[], g_vtbl_82053964[]; // retail 820535C4 / 82053964
extern "C" int sub_82A07990(void* pMetric, void* pFrom, const void* pTo, float* pDistance, int a, int b); // todo callee (retail 82A07990)
extern "C" char sub_82A1EE48(const float* pPoint, const float* pA, const float* pB, float f1, float f2); // todo callee (retail 82A1EE48)

// retail 82A0B078 - PROVISIONAL name: constructs the follow-style agent
extern "C" void* sub_82A0B078(void* pThis, void* pParent)
{
    char* p = (char*)pThis;
    sub_82A1E968(pThis, pParent);
    *(void**)p = g_vtbl_820535C4;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1C) = 0;
    for (int i = 0; i < 6; ++i)
        ((float*)(p + 0x28))[i] = g_f82000A94;
    char* pPath = p + 0x44;
    *(void**)pPath = g_vtbl_8207CAEC;
    for (int j = 0; j < 3; ++j)
        ((float*)(pPath + 4))[j] = g_f82000A94;
    int* pWords = (int*)(pPath + 0x10);
    for (int k = 0; k < 16; ++k)
        pWords[k] = 0;
    pPath[0x58] = 0;
    *(int*)(p + 0xA4) = 0;
    *(int*)(p + 0xA8) = -1;
    *(void**)(p + 0xA0) = g_vtbl_8205323C;
    p[0xB0] = 1;
    p[0xB2] = 0;
    return pThis;
}

// retail 82A0CEF0 - PROVISIONAL name: path distance to a point, else straight line
extern "C" float sub_82A0CEF0(char* pThis, const float* pTo)
{
    void* pMetric = *(void**)(pThis + 0x28);
    if (pMetric != 0)
    {
        float fDistance = *(const float*)0x820ED64C;
        if (sub_82A07990(pMetric, *(void**)(*(char**)(pThis + 8) + 0x14), pTo, &fDistance, 1, 2))
            return fDistance;
    }
    const float* pFrom = (const float*)(*(char**)(*(char**)(pThis + 8) + 0x14) + 0x30);
    float x = pTo[0] - pFrom[0];
    float y = pTo[1] - pFrom[1];
    float z = pTo[2] - pFrom[2];
    return sqrtf(x * x + y * y + z * z);
}

// retail 82A0D9F8 - PROVISIONAL name: whether a point is within an entity's view
extern "C" char sub_82A0D9F8(const float* pPoint, char* pEntity)
{
    if (pEntity == 0)
        return 0;
    float fAngle = *(const float*)0x82001C04;
    char* pView = (char*)sub_82A19468((int)pEntity, 0x82D1E82C);
    if (pView != 0)
        fAngle = *(const float*)(pView + 8);
    float afEye[4];
    float afLook[4];
    for (int i = 0; i < 3; ++i)
    {
        afEye[i] = ((const float*)(pEntity + 0x30))[i];
        afLook[i] = ((const float*)(pEntity + 0x48))[i];
    }
    char* pEyes = (char*)sub_82A19468((int)pEntity, 0x82D1DE78);
    if (pEyes != 0)
        for (int j = 0; j < 3; ++j)
            afEye[j] = ((const float*)(pEyes + 4))[j];
    char* pDir = (char*)sub_82A19468((int)pEntity, 0x82D1EB68);
    if (pDir != 0)
        for (int k = 0; k < 3; ++k)
            afLook[k] = ((const float*)(pDir + 4))[k];
    return sub_82A1EE48(pPoint, afEye, afLook, fAngle, *(const float*)0x82000E2C);
}

// retail 82A0E030 - PROVISIONAL name: initializes the timer-based settings
extern "C" void* sub_82A0E030(void* pThis)
{
    char* p = (char*)pThis;
    *(void**)p = g_vtbl_82053964;
    float fStep = g_pKynapseTimer != 0 ? *(float*)((char*)g_pKynapseTimer + 0xC) : g_f82000A94;
    *(float*)(p + 4) = fStep * *(const float*)0x82000A88;
    *(float*)(p + 8) = *(const float*)0x82000BBC;
    return pThis;
}

// retail 82A0E4D0 - PROVISIONAL name: whether the three property keys are registered
extern "C" bool sub_82A0E4D0()
{
    return *(const int*)0x82D1EFBC != -1 && *(const int*)0x82D1F4DC != -1 && *(const int*)0x82D1F5F0 != -1;
}

