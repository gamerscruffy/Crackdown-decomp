// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Traversals and dynamic avoidance.
#include <ppcintrinsics.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "ai/cPointLockQuery.h"

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A03C40.
class CFleeingTraversal
{
public:
    CFleeingTraversal();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFleeingTraversal* Create();

    unsigned char m_Unknown00[0x54];
};

// retail 82A040F0
CFleeingTraversal* CFleeingTraversal::Create()
{
    return new CFleeingTraversal();
}

// retail 82A271C0: traversal root constructor body.
extern "C" void sub_82A271C0(void* pThis)
{
    char* p = (char*)pThis;
    *(void**)(p + 4) = 0;
    *(unsigned*)p = 0x82054588;
    *(int*)(p + 8) = -1;
    *(char*)(p + 0xC) = 0;
    *(int*)(p + 0x10) = -1;
}

// retail 82A27AE0: traversal base destructor body; releases the two owned buffers (+0x14 / +0x18) when the +0x30 flag says they are owned.
extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC
extern "C" void sub_82A27AE0(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x820545E0;
    if (*(void**)(p + 0x14) && *(unsigned char*)(p + 0x30) == 1)
        g_pKynapseFree(*(void**)(p + 0x14));
    if (*(void**)(p + 0x18) && *(unsigned char*)(p + 0x30) == 1)
        g_pKynapseFree(*(void**)(p + 0x18));
    *(unsigned*)p = 0x8207CAEC;
}

// retail 82A27E68: traversal base constructor body; runs the root constructor, sets the vtable and the default state (+0x34 = 3.4e38f).
extern "C" void sub_82A27E68(void* pThis)
{
    char* p = (char*)pThis;
    sub_82A271C0(pThis);
    *(unsigned*)p = 0x820545E0;
    *(float*)(p + 0x34) = 3.4e38f;
    *(int*)(p + 0x14) = 0;
    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1C) = 0;
    *(int*)(p + 0x20) = 0;
    *(int*)(p + 0x24) = 0;
    *(int*)(p + 0x28) = -1;
    *(int*)(p + 0x2C) = 0;
    *(char*)(p + 0x30) = 1;
}
extern "C" void* g_CFleeingTraversalVtbl[]; // retail vtable 82053168

// retail 82A03C40 (PROVISIONAL layout: offsets from the constructor only)
CFleeingTraversal::CFleeingTraversal()
{
    char* p = (char*)this;
    sub_82A27E68(this);
    *(float*)(p + 0x40) = 3.4e38f;
    *(void***)this = g_CFleeingTraversalVtbl;
    *(int*)(p + 0x38) = 0;
    *(char*)(p + 0x3C) = 0;
    *(int*)(p + 0x50) = 0;
}

extern "C" void sub_82A04C18(); // todo callee: stored callback at +0x40 (retail 82A04C18)
extern "C" void sub_82A04D38(); // todo callee: stored callback at +0x44 (retail 82A04D38)
extern "C" void* g_CHidingTraversalVtbl[]; // retail vtable 820531C8 (slot 0 = 82A04BB0)

// Constructor 82A04E58.
class CHidingTraversal
{
public:
    CHidingTraversal();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CHidingTraversal* Create();

    unsigned char m_Unknown00[0x5C];
};

// retail 82A04E58 (PROVISIONAL layout: offsets from the constructor only)
CHidingTraversal::CHidingTraversal()
{
    sub_82A27E68(this);
    *(void***)this = g_CHidingTraversalVtbl;
    *(float*)((char*)this + 0x54) = 10.0f;
    *(int*)((char*)this + 0x38) = -1;
    *(void**)((char*)this + 0x40) = (void*)sub_82A04C18;
    *(void**)((char*)this + 0x44) = (void*)sub_82A04D38;
    *(int*)((char*)this + 0x3C) = 0;
    *(int*)((char*)this + 0x48) = 0;
    *(int*)((char*)this + 0x4C) = 0;
    *(unsigned char*)((char*)this + 0x50) = 1;
}

// retail 82A04ED8
CHidingTraversal* CHidingTraversal::Create()
{
    return new CHidingTraversal();
}

// Constructor 82A44948 (not decompiled yet).
class CPointLockManager
{
public:
    CPointLockManager();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPointLockManager* Create();

    unsigned char m_Unknown00[0x58];
};

// retail 82A451B0
CPointLockManager* CPointLockManager::Create()
{
    return new CPointLockManager();
}

// Constructor 82A3F958 (not decompiled yet).
class CGapDynamicAvoidance
{
public:
    CGapDynamicAvoidance(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGapDynamicAvoidance* Create(void* pParam);

    unsigned char m_Unknown00[0x110];
};

// retail 82A3FCF0
CGapDynamicAvoidance* CGapDynamicAvoidance::Create(void* pParam)
{
    return new CGapDynamicAvoidance(pParam);
}

// Constructor 82A43218 (not decompiled yet).
class CRepulsorDynamicAvoidance
{
public:
    CRepulsorDynamicAvoidance(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CRepulsorDynamicAvoidance* Create(void* pParam);

    unsigned char m_Unknown00[0x100];
};

// retail 82A43788
CRepulsorDynamicAvoidance* CRepulsorDynamicAvoidance::Create(void* pParam)
{
    return new CRepulsorDynamicAvoidance(pParam);
}

class CGapManager
{
public:
    CGapManager()
    {
        m_nUnknown04 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGapManager* Create();

    int m_nUnknown04;
    unsigned char m_Unknown08[0x18 - 0x8];
};

// retail 82A40440
CGapManager* CGapManager::Create()
{
    return new CGapManager();
}

// retail 82A3FD38: CGapManager destructor body (PROVISIONAL free-function form; symbol name kept so FreeDeletingDtor_82A3FE28 links).
// Deletes the object at +4 through its vtable slot 0 (deleting destructor, flag 1) and installs the base vtable 8207CAEC.
void Dtor_82A3FD38(void* pThis)
{
    int* p = (int*)pThis;
    *(unsigned*)pThis = 0x820551B4;
    if (p[1] != 0)
    {
        void* pObj = (void*)p[1];
        ((void* (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
        p[1] = 0;
    }
    *(unsigned*)pThis = 0x8207CAEC;
}

// retail 82A03C98 (PROVISIONAL name): returns the class key (retail 82D1CC24) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFleeingTraversal_GetClassKey_82A03C98()
{
    return (const void*)0x82D1CC24;
}

// retail 82A04488 (PROVISIONAL name): returns the class key (retail 82D1CD38) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CHidingTraversal_GetClassKey_82A04488()
{
    return (const void*)0x82D1CD38;
}

// retail 82A3E9F0 (PROVISIONAL name): returns the class key (retail 82D29DB0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGapDynamicAvoidance_GetClassKey_82A3E9F0()
{
    return (const void*)0x82D29DB0;
}

// retail 82A3FDA0 (PROVISIONAL name): returns the class key (retail 82D29EC4) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGapManager_GetClassKey_82A3FDA0()
{
    return (const void*)0x82D29EC4;
}

// retail 82A43440 (PROVISIONAL name): returns the class key (retail 82D29FD8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CRepulsorDynamicAvoidance_GetClassKey_82A43440()
{
    return (const void*)0x82D29FD8;
}

// retail 82A44A08 (PROVISIONAL name): returns the class key (retail 82D2A0EC) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPointLockManager_GetClassKey_82A44A08()
{
    return (const void*)0x82D2A0EC;
}

extern void sub_82A27AE0(void* pThis);
extern void (*g_pfnKyFree82BA2BFC)(void* p);

// retail 82A04BB0: vtable 820531C8 slot 0: deleting destructor.
void* kyAvoidance_Slot0_82A04BB0(void* pThis, unsigned int nFlags)
{
    extern void* const g_vt820531C8[];
    *(void* const**)pThis = g_vt820531C8;
    sub_82A27AE0(pThis);
    if (nFlags & 1)
        g_pfnKyFree82BA2BFC(pThis);
    return pThis;
}

extern char* sub_82A283E0(void* pThis, int nIndex);

// retail 82A28498: vtable 820531C8 slot 13 (PROVISIONAL name): current entry, or the cached one after a flush.
char* kyAvoidance_Slot13_82A28498(char* pThis)
{
    if (*(int*)(pThis + 0x28) == -1)
    {
        *(int*)(pThis + 0x28) = -2;
        return *(char**)(pThis + 0x2C);
    }
    const int* pRef = (const int*)sub_82A283E0(pThis, 0);
    if (!pRef)
        return 0;
    const char* pTable = (const char*)pRef[1];
    int nIndex = (*(const int* const*)(pTable + 0x3C))[pRef[0]];
    return *(char* const*)(pTable + 0x18) + nIndex * 0x14;
}

typedef void (*tKyDrawLine)(const void* pA, const void* pB, int r, int g, int b);
extern tKyDrawLine g_pfnKyDrawLine82BA2C50;

// retail 82A27D88: vtable 820531C8 slot 16 (PROVISIONAL name): debug-draws the edges listed at +0x14.
void kyAvoidance_Slot16_82A27D88(char* pThis)
{
    for (unsigned int i = 0; i < *(unsigned int*)(pThis + 0x20); i++)
    {
        unsigned int nId = (*(const unsigned int* const*)(pThis + 0x14))[i];
        const char* pTable = *(const char* const*)(pThis + 4);
        const int* pRef = 0;
        if (nId < *(const unsigned int*)(pTable + 0x28))
        {
            pRef = (const int*)(*(const char* const*)(pTable + 0x34) + nId * 8);
            if (pRef[0] == -1)
                pRef = 0;
        }
        const char* pGraph = (const char*)pRef[1];
        if (g_pfnKyDrawLine82BA2C50)
        {
            int nEdge = pRef[0];
            int nA = (*(const int* const*)(pGraph + 0x38))[nEdge];
            int nB = (*(const int* const*)(pGraph + 0x3C))[nEdge];
            const char* pVerts = *(const char* const*)(pGraph + 0x18);
            g_pfnKyDrawLine82BA2C50(pVerts + nA * 0x14 + 4, pVerts + nB * 0x14 + 4, 0xFF, 0xFF, 0xFF);
        }
    }
}

extern "C" int* g_pKynapseTimer;
extern const char* sub_82690BC0(const void* pNode); // XML node name (folded getter)
extern const char* sub_8290FF18(const void* pNode); // XML node value (folded getter)
extern bool sub_82A27838(void* pThis, void* pNode);
extern void sub_82A27B78(void* pThis, int nCount);

// retail 82A27F38: vtable 820531C8 slot 2 (PROVISIONAL name): reads one setting node.
bool kyAvoidance_Slot2_82A27F38(char* pThis, void* pNode)
{
    if (sub_82A27838(pThis, pNode))
        return true;
    if (_stricmp(sub_82690BC0(pNode), "MaxEdgeCount") == 0)
    {
        sub_82A27B78(pThis, atoi(sub_8290FF18(pNode)));
        return true;
    }
    if (_stricmp(sub_82690BC0(pNode), "MaxDistance") == 0)
    {
        float fScale = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC)
                                       : *(const float*)0x82000A94;
        float f = (float)atof(sub_8290FF18(pNode)) * fScale;
        *(float*)(pThis + 0x34) = f * f;
        return true;
    }
    return false;
}

// retail 82A03E00: vtable 820531C8 slot 14 (PROVISIONAL name): forwards a node reference's position to vt+0x3C.
void kyAvoidance_Slot14_82A03E00(void* pThis, const int* pRef)
{
    const char* pGraph = (const char*)pRef[1];
    int nIndex = (*(const int* const*)(pGraph + 0x3C))[pRef[0]];
    typedef void (*tCall)(void*, const void*);
    ((tCall)(*(void***)pThis)[0x3C / 4])(pThis, *(const char* const*)(pGraph + 0x18) + nIndex * 0x14);
}

extern bool kyAgent_ReadChildren_82A271F0(void* pThis, const char* pNode);
extern int sub_82A15580(void* pObj, void* pKey);

// retail 82A04498: vtable 820531C8 slot 1 (PROVISIONAL name): loads the settings and registers.
bool kyAvoidance_Slot1_82A04498(char* pThis, const char* pNode)
{
    if (!kyAgent_ReadChildren_82A271F0(pThis, pNode))
        return false;
    *(int*)(pThis + 0x58) = sub_82A15580(g_pKynapseTimer, (void*)0x82D2A0EC);
    if (!*(void**)(pThis + 0x1C))
        sub_82A27B78(pThis, 0x64);
    return true;
}

extern const char* sub_82690BC0(const void* pNode);                    // retail 82690BC0 (XML node name)
extern const char* sub_8290FF18(const void* pNode);                    // retail 8290FF18 (XML node value)
extern "C" int _stricmp(const char* a, const char* b);                  // retail 82ABD120
extern "C" int atoi(const char* s);                                     // retail 82AB5EA8
extern void* sub_82A3FF90(void* pThis, int nCount);                     // retail 82A3FF90 (constructor of the 0x1C-byte object at +4)
extern int cTraversalParams_Slot15_82184928(char* pThis, void* pNode);  // retail 82184928 (identical-body fold: base loader)

// retail 82A40278 (vtable 820551B4 slot 2) - PROVISIONAL name: CGapManager XML loader.
int CGapManager_Slot2_82A40278(char* pThis, void* pNode)
{
    if ((unsigned char)cTraversalParams_Slot15_82184928(pThis, pNode) != 0)
        return 1;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "MaxGaps") == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        if (pValue != 0)
        {
            int nCount = atoi(pValue);
            if (nCount > 0)
            {
                void* pGaps = sub_82185520(0x1C);
                *(void**)(pThis + 4) = pGaps != 0 ? sub_82A3FF90(pGaps, nCount) : 0;
            }
        }
        return 1;
    }
    return 0;
}

extern "C" double atof(const char* s);                                  // retail 82AB8488

// retail 82A43FE0 (vtable 820552E0 slot 2) - PROVISIONAL name: CPointLockManager XML loader.
int CPointLockManager_Slot2_82A43FE0(char* pThis, void* pNode)
{
    if ((unsigned char)cTraversalParams_Slot15_82184928(pThis, pNode) != 0)
        return 1;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "MaxLockPerEntity") == 0)
    {
        unsigned int nMax = atoi(sub_8290FF18(pNode));
        *(unsigned int*)(pThis + 0xC) = nMax;
        if (nMax < 1)
            *(unsigned int*)(pThis + 0xC) = 1;
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "ExpirationDelay") == 0)
    {
        float fDelay = (float)atof(sub_8290FF18(pNode));
        *(float*)(pThis + 0x10) = fDelay;
        if (!(fDelay > 0.0f))
            *(float*)(pThis + 0x10) = 0.25f;
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "GridPitch") == 0)
    {
        float fPitch = (float)atof(sub_8290FF18(pNode));
        *(float*)(pThis + 0x1C) = fPitch;
        float fScale = 0.0f;
        if (!(fPitch > 0.0f))
        {
            if (g_pKynapseTimer != 0)
                fScale = *(float*)((char*)g_pKynapseTimer + 0xC);
            *(float*)(pThis + 0x1C) = fScale * 5.0f;
        }
        else
        {
            if (g_pKynapseTimer != 0)
                fScale = *(float*)((char*)g_pKynapseTimer + 0xC);
            *(float*)(pThis + 0x1C) = fPitch * fScale;
        }
        return 1;
    }
    return 0;
}

// retail 82A43450 (vtable 82055200 slot 3) - PROVISIONAL name: CRepulsorDynamicAvoidance XML loader.
int CRepulsorDynamicAvoidance_Slot3_82A43450(char* pThis, void* pNode)
{
    const char* pName;
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "DynDelayTime") == 0)
    {
        *(float*)(pThis + 0xE0) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "DynRatioAttrRep") == 0)
    {
        *(float*)(pThis + 0xDC) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "TimeMinTrigger") == 0)
    {
        *(float*)(pThis + 0xE4) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "TimeMaxTrigger") == 0)
    {
        *(float*)(pThis + 0xE8) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "SlowSpeedFactor") == 0)
    {
        *(float*)(pThis + 0xEC) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "VerySlowSpeedFactor") == 0)
    {
        *(float*)(pThis + 0xF0) = (float)atof(sub_8290FF18(pNode));
        return 1;
    }
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "DetectionDistanceRatio") == 0)
    {
        float fValue = (float)atof(sub_8290FF18(pNode));
        float fBase = *(float*)(pThis + 0x14);
        *(float*)(pThis + 0xF4) = fValue;
        *(float*)(pThis + 0xD8) = fBase * fValue;
        return 1;
    }
    return 0;
}

extern void Linear_82A27C60(void* pThis); // retail 82A27C60

// retail 82A03ED0 (vtable 82053168 slot 5) - PROVISIONAL name: CFleeingTraversal reset.
void CFleeingTraversal_Slot5_82A03ED0(char* pThis)
{
    Linear_82A27C60(pThis);
    *(float*)(pThis + 0x40) = 3.4e+38f;
    *(int*)(pThis + 0x50) = 0;
}

extern "C" void kyGap_RestartSearch_82A40488(void* pThis, float a, float b, float c); // retail 82A40488
extern "C" void sub_82A43DC0(void* pThis, void* pA, void* pB);        // todo callee (retail 82A43DC0)
extern "C" void sub_82A43A78(void* pThis, void* pA);                  // todo callee (retail 82A43A78)
extern "C" void sub_82A436E0(void* pThis, void* pB);                  // todo callee (retail 82A436E0)
extern "C" void sub_82A39430(void* pThis, void* pB, void* pA);        // todo callee (retail 82A39430)
extern "C" float g_fKynapseNow;                                       // retail 82D1FF14

// retail 82A40BD0 (vtable 820551B4 slot 1) - PROVISIONAL name: CGapManager: reads its parameters.
extern "C" int CGapManager_Slot1_82A40BD0(char* p, const char* pNode)
{
    if (!kyAgent_ReadChildren_82A271F0(p, pNode))
        return 0;
    if (*(void**)(p + 4) == 0)
    {
        void* pTable = sub_82185520(0x1C);
        *(void**)(p + 4) = pTable ? sub_82A3FF90(pTable, 0x32) : 0;
    }
    kyGap_RestartSearch_82A40488(p, -1.0f, 1.0f, 3.4e38f);
    return 1;
}

// retail 82A43F28 (vtable 82055200 slot 2) - PROVISIONAL name: CRepulsorDynamicAvoidance: update.
extern "C" void CRepulsorDynamicAvoidance_Slot2_82A43F28(char* p, void* pA, void* pB)
{
    *(float*)(p + 0x20) = *(float*)(*(char**)(p + 0xC) + 0x10);
    sub_82A43DC0(p, pA, pB);
    if (*(unsigned char*)(p + 0x44))
    {
        sub_82A43A78(p, pA);
        sub_82A436E0(p, pB);
        *(unsigned char*)(p + 0xD0) = 1;
        *(float*)(p + 0xD4) = *(float*)(p + 0xE0) + g_fKynapseNow;
    }
    else if (*(unsigned char*)(p + 0xD0) == 1)
    {
        sub_82A436E0(p, pB);
        if (*(float*)(p + 0xD4) < g_fKynapseNow)
            *(unsigned char*)(p + 0xD0) = 0;
    }
    else
    {
        sub_82A39430(*(void**)(p + 0xC), pB, pA);
    }
}

extern int StoreFloatFromFn(int a, int b, int c, float* out); // retail 82A24F48

struct KyCost82A03E30
{
    void* m_pVtable;
    int m_nValue;
};

// retail 82A03E30 (vtable 82053168 slot 17) - PROVISIONAL name: CFleeingTraversal: cost of one edge.
extern "C" void CFleeingTraversal_Slot17_82A03E30(char* pThis, int* pEdge, float* pArg)
{
    KyCost82A03E30 cost;
    cost.m_pVtable = (void*)0x8207CAF4;
    cost.m_nValue = 0;
    void** pCosts = *(void***)(pEdge[1] + 0x50);
    void* pCost = pCosts ? pCosts[pEdge[0]] : 0;
    if (pCost)
    {
        (*(void (**)(void*, void*, int*, KyCost82A03E30*))(*(char**)pCost + 0x20))(
            pCost, *(void**)(*(char**)(*(char**)(pThis + 0x38) + 8) + 0x14), pEdge, &cost);
    }
    else
    {
        StoreFloatFromFn((int)&cost, *(int*)(*(char**)(*(char**)(pThis + 0x38) + 8) + 0x14), (int)pEdge, pArg);
    }
}

extern "C" bool sub_82A42738(void* pThis); // todo callee (retail 82A42738)
extern "C" void sub_82A42B08(void* pThis); // todo callee (retail 82A42B08)

struct KyNode82A3F1C8;
struct KyItem82A3F1C8
{
    char m_Unknown00[0x28];
    KyItem82A3F1C8* m_pNext;
    unsigned char m_bUsed;
};
struct KyList82A3F1C8
{
    int m_Unknown00;
    int m_Unknown04;
    KyItem82A3F1C8* m_pUsed;
    int m_n0C;
    KyItem82A3F1C8* m_pFree;
    int m_n14;
};

// retail 82A3F1C8 (vtable slot 5) - PROVISIONAL name: CGapDynamicAvoidance: resets.
extern "C" void CGapDynamicAvoidance_Slot5_82A3F1C8(char* p)
{
#define KY_F(o) (*(float*)(p + (o)))
#define KY_I(o) (*(int*)(p + (o)))
#define KY_B(o) (*(unsigned char*)(p + (o)))
    KY_B(0xF2) = 1;
    KY_F(0x80) = 0.0f;
    KY_F(0x84) = 0.0f;
    KY_F(0x88) = 0.0f;
    KY_F(0x8C) = 0.0f;
    KY_F(0x90) = KY_F(0x84);
    KY_F(0x94) = KY_F(0x88);
    KY_I(0x98) = 0;
    KY_I(0x108) = 0;
    KY_F(0x70) = g_pKynapseTimer ? *(const float*)((const char*)g_pKynapseTimer + 0xC) : 0.0f;
    KY_F(0xCC) = 0.0f;
    KY_F(0x74) = KY_F(0x70) * 10.0f;
    KY_F(0x78) = KY_F(0x70) * 20.0f;
    KyList82A3F1C8* pList = *(KyList82A3F1C8**)(p + 0xD0);
    if (pList)
    {
        while (pList->m_pUsed)
        {
            pList->m_pUsed->m_bUsed = 0;
            KyItem82A3F1C8* pNext = pList->m_pUsed->m_pNext;
            pList->m_pUsed->m_pNext = pList->m_pFree;
            KyItem82A3F1C8* pItem = pList->m_pUsed;
            pList->m_pUsed = pNext;
            pList->m_pFree = pItem;
        }
        pList->m_n0C = 0;
        pList->m_n14 = 0;
    }
    KY_F(0xD4) = 0.0f;
    KY_F(0xD8) = 0.0f;
    KY_F(0xDC) = 0.0f;
    KY_I(0xEC) = 0;
    KY_F(0xE0) = 0.0f;
    KY_B(0xF1) = 0;
    KY_F(0xF4) = 0.0f;
    KY_B(0xF8) = 0;
}

// retail 82A42F70 (vtable slot 12) - PROVISIONAL name: CGapDynamicAvoidance: processes the gaps.
extern "C" void CGapDynamicAvoidance_Slot12_82A42F70(char* p)
{
    unsigned int i = 0;
    if (KY_B(0xF1))
    {
        KY_B(0xF1) = 0;
        if (sub_82A42738(p))
            return;
        sub_82A42B08(p);
        KY_I(0xEC) = *(int*)(*(char**)(p + 0xD0) + 8);
        if (!KY_I(0xEC))
        {
            KY_F(0xF4) = KY_F(0x24);
            KY_I(0x108) = 5;
        }
    }
    while (KY_I(0xEC))
    {
        if (i >= *(unsigned int*)(p + 0x28))
            break;
        (*(void (**)(void*))(*(char**)p + 0x38))(p);
        ++i;
    }
#undef KY_F
#undef KY_I
#undef KY_B
}

extern "C" void* sub_82A19468(int nObj, unsigned nKey);             // todo callee: property lookup (retail 82A19468)
extern "C" void* sub_82A3F728(void* pMem, int nCount);              // todo callee: constructor of the 0x1C-byte pool (retail 82A3F728)
extern "C" int sub_82A19558(void* pEntity);                         // todo callee: entity slot index (retail 82A19558)
extern "C" void sub_82A443E0(void* pManager, void* pRecord);        // todo callee (retail 82A443E0)
extern "C" float g_fKynapseNow;                                     // retail 82D1FF14

// retail 82A3FBC8 (vtable 82055038 slot 4) - PROVISIONAL name: CGapDynamicAvoidance: resolves its services.
extern "C" int CGapDynamicAvoidance_Slot4_82A3FBC8(char* p)
{
    *(int*)(p + 0x4C) = sub_82A15580(g_pKynapseTimer, (void*)0x82D20B58);
    int nGapManager = sub_82A15580(g_pKynapseTimer, (void*)0x82D29EC4);
    *(int*)(p + 0x50) = nGapManager;
    if (!nGapManager)
        return 0;
    *(void**)(p + 0x6C) = sub_82A19468(*(int*)(p + 0x58), 0x82D1D6EC);
    *(void**)(p + 0x68) = sub_82A19468(*(int*)(p + 0x58), 0x82D1DB3C);
    int nCount = 1 - (int)(*(float*)(p + 0x40) / *(float*)(p + 0xC) * -2.0f);
    void* pPool = sub_82185520(0x1C);
    if (pPool)
        pPool = sub_82A3F728(pPool, nCount);
    else
        pPool = 0;
    *(void**)(p + 0xD0) = pPool;
    if (*(float*)(p + 0x44) != 0.0f && *(float*)(p + 0x3C) != 0.0f)
        *(float*)(p + 0x100) = 1.0f / (*(float*)(p + 0x3C) * *(float*)(p + 0x44));
    return 1;
}

// retail 82A41BB8 (vtable 82055038 slot 14) - PROVISIONAL name: CGapDynamicAvoidance: consumes the pending gap.
extern "C" void CGapDynamicAvoidance_Slot14_82A41BB8(char* p)
{
    char* pGap = *(char**)(p + 0xEC);
    if (*(int*)(*(char**)(p + 0xD0) + 0x14) != 1)
    {
        if (*(float*)(pGap + 0x18) != 0.0f)
        {
            void* pTest = *(void**)(p + 0x48);
            typedef char (*TestFn)(void*, const void*, const void*);
            if (!(*(TestFn*)(*(char**)pTest + 0x50))(pTest, p + 0x5C, pGap + 8)
                || !(*(TestFn*)(*(char**)pTest + 0x50))(pTest, *(char**)(p + 0xEC) + 8, p + 0x80))
            {
                *(int*)(p + 0x8C) = *(int*)(p + 0x80);
                *(int*)(p + 0x90) = *(int*)(p + 0x84);
                *(int*)(p + 0x94) = *(int*)(p + 0x88);
                *(float*)(p + 0xE0) = 0.0f;
                *(float*)(p + 0xD8) = 0.0f;
                *(float*)(p + 0xDC) = 0.0f;
                if (*(int*)(p + 0x108) != 5 && *(int*)(p + 0x108) != 4)
                    *(int*)(p + 0x108) = 2;
                *(char**)(p + 0xEC) = *(char**)(*(char**)(p + 0xEC) + 0x28);
                if (!*(char**)(p + 0xEC))
                {
                    *(int*)(p + 0xF4) = *(int*)(p + 0x24);
                    *(int*)(p + 0x108) = 5;
                }
                return;
            }
        }
        pGap = *(char**)(p + 0xEC);
    }
    *(int*)(p + 0x8C) = *(int*)(pGap + 8);
    *(int*)(p + 0x90) = *(int*)(pGap + 0xC);
    *(int*)(p + 0x94) = *(int*)(pGap + 0x10);
    pGap = *(char**)(p + 0xEC);
    int nValue = *(int*)(pGap + 0x18);
    *(int*)(p + 0xD4) = nValue;
    *(int*)(p + 0xD8) = nValue;
    *(int*)(p + 0xE0) = *(int*)(pGap + 0x1C);
    *(int*)(p + 0xDC) = *(int*)(pGap + 0x14);
    *(int*)(p + 0xE4) = *(int*)(pGap + 0x20);
    *(int*)(p + 0xEC) = 0;
    if (*(int*)(p + 0x108) != 4)
        *(int*)(p + 0x108) = 0;
}

struct KyVec3Av { float x, y, z; };

struct KyAvoidSlot82A44C08
{
    int m_nOwner;
    float m_vPos[3];
    float m_fExpiry;
    int m_n14;
    int m_n18;
    int m_nIndex;
};

struct KyRecord82A443E0
{
    void* m_pEntity;
    float m_vPos[3];
    float m_fTime;
    int m_nCellX;
    int m_nCellZ;
    int m_nIndex;
};

static int KyFloorToInt82A44C08(float f)
{
    int n = (int)f;
    if (f < 0.0f)
        --n;
    return n;
}

// retail 82A44C08 (vtable 820552E0 slot 4) - PROVISIONAL name: CPointLockManager: refreshes every entity's locks.
extern "C" void CPointLockManager_Slot4_82A44C08(char* p)
{
    float fNow = g_fKynapseNow;
    for (char* pNode = *(char**)(*(char**)((char*)g_pKynapseTimer + 0x14) + 8); pNode; pNode = *(char**)(pNode + 0xC))
    {
        char* pEntity = *(char**)(pNode + 4);
        int nSlot = sub_82A19558(pEntity);
        KyAvoidSlot82A44C08* pSlot = (KyAvoidSlot82A44C08*)(*(char**)(p + 4) + *(int*)(p + 0xC) * nSlot * 0x20);
        const float* pPos = (const float*)(pEntity + 0x30);
        float z = pPos[2] - pSlot->m_vPos[2];
        float x = pPos[0] - pSlot->m_vPos[0];
        float y = pPos[1] - pSlot->m_vPos[1];
        if (pSlot->m_fExpiry == 0.0f || z * z + y * y + x * x > *(float*)(p + 0x18))
        {
            if (pSlot->m_nOwner)
                pSlot->m_nOwner = 0;
            *(KyVec3Av*)pSlot->m_vPos = *(const KyVec3Av*)pPos;
            pSlot->m_fExpiry = *(float*)(p + 0x14) + fNow;
        }
        else if (pSlot->m_fExpiry < fNow)
        {
            KyRecord82A443E0 record;
            record.m_pEntity = pEntity;
            record.m_vPos[0] = pPos[0];
            record.m_vPos[1] = pPos[1];
            record.m_vPos[2] = pPos[2];
            record.m_nCellX = KyFloorToInt82A44C08(pSlot->m_vPos[0] / *(float*)(p + 0x1C));
            record.m_nCellZ = KyFloorToInt82A44C08(pSlot->m_vPos[2] / *(float*)(p + 0x1C));
            record.m_fTime = *(float*)(p + 0x10) + fNow;
            record.m_nIndex = pSlot->m_nIndex;
            sub_82A443E0(p, &record);
        }
        unsigned nIndex = *(int*)(p + 0xC) * nSlot + 1;
        unsigned nEnd = (nSlot + 1) * *(int*)(p + 0xC);
        for (; nIndex < nEnd; ++nIndex)
        {
            KyAvoidSlot82A44C08* pOther = (KyAvoidSlot82A44C08*)(*(char**)(p + 4) + nIndex * 0x20);
            if (pOther->m_nOwner && pOther->m_fExpiry < fNow)
                pOther->m_nOwner = 0;
        }
    }
}

extern "C" char sub_82A271F0(void* pThis);                              // todo callee: base init (retail 82A271F0)
extern "C" void sub_82A14F98(void* pManager, void* pfnCallback, void* pThis); // todo callee (retail 82A14F98)

// retail 82A44AC0 (vtable 820552E0 slot 1) - PROVISIONAL name: CPointLockManager: allocates the lock table.
extern "C" int CPointLockManager_Slot1_82A44AC0(char* p)
{
    if (!sub_82A271F0(p))
        return 0;
    unsigned nCount = *(int*)((char*)g_pKynapseTimer + 0x10) * *(int*)(p + 0xC);
    KyAvoidSlot82A44C08* pSlots = (KyAvoidSlot82A44C08*)sub_82185520(nCount > 0x7FFFFFF ? 0xFFFFFFFF : nCount * 0x20);
    if (pSlots)
    {
        KyAvoidSlot82A44C08* pSlot = pSlots;
        for (int i = (int)nCount - 1; i >= 0; --i, ++pSlot)
        {
            pSlot->m_nOwner = 0;
            pSlot->m_vPos[0] = 0;
            pSlot->m_vPos[1] = 0;
            pSlot->m_vPos[2] = 0;
            pSlot->m_n14 = 0x7FFFFFFF;
            pSlot->m_fExpiry = 3.4e38f;
            pSlot->m_n18 = 0x7FFFFFFF;
            pSlot->m_nIndex = -1;
        }
    }
    *(KyAvoidSlot82A44C08**)(p + 4) = pSlots;
    int* pOrder = (int*)sub_82185520(nCount > 0x3FFFFFFF ? 0xFFFFFFFF : nCount * 4);
    *(int**)(p + 8) = pOrder;
    for (unsigned i = 0; i < nCount; ++i)
    {
        (*(KyAvoidSlot82A44C08**)(p + 4))[i].m_nIndex = i;
        (*(int**)(p + 8))[i] = i;
    }
    sub_82A14F98(g_pKynapseTimer, (void*)0x82A443D0, p);
    return 1;
}

extern "C" char sub_82A09BB0(void* pSource, unsigned int nIndex, void** ppOut); // todo callee (retail 82A09BB0)
extern "C" char sub_82A09B70(void* pSource, unsigned int nIndex, float* pOut);  // todo callee (retail 82A09B70)

struct KyHidingCandidate
{
    int m_nId;
    float m_afPosition[3];
};

// retail 82A04568 (vtable 820531C8 slot 15) - PROVISIONAL name: CHidingTraversal: rejects a candidate that is taken.
extern "C" int CHidingTraversal_Slot15_82A04568(char* p, KyHidingCandidate* pCandidate)
{
    if (*(int*)(p + 0x38) != -1)
        return 0;
    if (*(cPointLockQuery**)(p + 0x58))
    {
        float fRadius = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
        void* pRecord = (void*)sub_82A19468(*(int*)(*(char**)(*(char**)(p + 0x3C) + 8) + 0x14), 0x82D1D6EC);
        if (pRecord)
            fRadius = *(float*)((char*)pRecord + 4);
        for (void** ppEntry = (*(cPointLockQuery**)(p + 0x58))->FindFirst(pCandidate->m_afPosition, fRadius * fRadius * 4.0f);
             ppEntry; ppEntry = (*(cPointLockQuery**)(p + 0x58))->FindNext())
        {
            if (*ppEntry != *(void**)(*(char**)(*(char**)(p + 0x3C) + 8) + 0x14))
            {
                float fOther = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
                pRecord = (void*)sub_82A19468((int)*ppEntry, 0x82D1D6EC);
                if (pRecord)
                    fOther = *(float*)((char*)pRecord + 4);
                float fSum = fOther + fRadius;
                float* pPos = (float*)ppEntry + 1;
                float x = pPos[0] - pCandidate->m_afPosition[0];
                float y = pPos[1] - pCandidate->m_afPosition[1];
                float z = pPos[2] - pCandidate->m_afPosition[2];
                if (z * z + (y * y + x * x) < fSum * fSum)
                    return 1;
            }
        }
    }
    void* pItem = 0;
    for (unsigned int i = 0; i < *(unsigned int*)(*(char**)(p + 0x3C) + 0x48); ++i)
    {
        if (sub_82A09BB0(*(void**)(p + 0x3C), i, &pItem) == 1
            && (*(char (**)(void*, const float*, void*))(p + 0x44))(pItem, pCandidate->m_afPosition, *(void**)(p + 0x4C)))
            return 1;
    }
    float afPoint[3];
    afPoint[0] = ((const float*)0x82D224A8)[0];
    afPoint[1] = ((const float*)0x82D224A8)[1];
    afPoint[2] = ((const float*)0x82D224A8)[2];
    for (unsigned int j = 0; j < *(unsigned int*)(*(char**)(p + 0x3C) + 0x3C); ++j)
    {
        if (sub_82A09B70(*(void**)(p + 0x3C), j, afPoint) == 1
            && (*(char (**)(float*, const float*, void*))(p + 0x40))(afPoint, pCandidate->m_afPosition, *(void**)(p + 0x48)))
            return 1;
    }
    *(int*)(p + 0x38) = pCandidate->m_nId;
    return 0;
}

#include "fundamental/Vector.h"
#include "fundamental/Memory.h"
#include "ai/cSpatialQuery.h"

extern "C" int g_nUnknown82BA2E90; // retail 82BA2E90

// PROVISIONAL name: CGapDynamicAvoidance vtable slot 8 (per 82055038): collects the nearby agents.
extern "C" void CGapDynamicAvoidance_Slot8_82A41900(char* p)
{
    p[0xF1] = 0;
    if (*(int*)(p + 0xEC) != 0)
        return;
    float* pLast = (float*)(p + 0x5C);
    float* pPrev = (float*)(p + 0x8C);
    float fDx = pPrev[0] - pLast[0];
    float fDy = pPrev[1] - pLast[1];
    float fDz = pPrev[2] - pLast[2];
    if (sqrtf(fDz * fDz + fDy * fDy + fDx * fDx) * *(float*)(p + 0x104) < *(float*)(p + 8))
    {
        pPrev[0] = *(float*)(p + 0x80);
        pPrev[1] = *(float*)(p + 0x84);
        pPrev[2] = *(float*)(p + 0x88);
    }
    float fNow = g_fKynapseNow;
    if (p[0xF0])
        p[0xF0] = 0;
    else if (fNow < *(float*)(p + 0xCC))
        return;
    *(float*)(p + 0xCC) = *(float*)(p + 8) + fNow;
    g_nUnknown82BA2E90 = sub_82A19558(*(void**)(p + 0x58));
    p[0xF1] = 1;
    float fRange = *(float*)(p + 0xC8) * *(float*)(p + 0x104) + 0.5f;
    float fValue = *(float*)(p + 0x3C);
    if (!(fValue < fRange))
        fValue = fRange;
    *(float*)(p + 0xC0) = fValue;
    kyGap_RestartSearch_82A40488(*(void**)(p + 0x50), -*(float*)(p + 0x40), *(float*)(p + 0x40), fValue);

    typedef char (*FilterFn)(void*, void*);
    typedef void (*AddFn)(char*, void*);
    cSpatialQuery* pQuery = *(cSpatialQuery**)(p + 0x4C);
    if (pQuery)
    {
        for (cSpatialObject* pObject = pQuery->Find((const Fun_Runtime::Vec3*)pLast, *(float*)(p + 4)); pObject;
             pObject = (*(cSpatialQuery**)(p + 0x4C))->Next())
        {
            if ((void*)pObject != *(void**)(p + 0x58))
            {
                FilterFn pfnFilter = *(FilterFn*)(p + 0x54);
                if (!pfnFilter || pfnFilter(*(void**)(p + 0x58), pObject) == 1)
                    (*(AddFn**)p)[0x24 / 4](p, pObject);
            }
        }
    }
    else
    {
        for (sSpatialNode* pNode = g_pSpatialGrid->m_pObjects->m_pFirst; pNode; pNode = pNode->m_pNext)
        {
            cSpatialObject* pObject = pNode->m_pObject;
            if ((void*)pObject != *(void**)(p + 0x58))
            {
                FilterFn pfnFilter = *(FilterFn*)(p + 0x54);
                if (!pfnFilter || pfnFilter(*(void**)(p + 0x58), pObject) == 1)
                {
                    float fRadius = *(float*)(p + 4);
                    float x = pLast[0] - pObject->m_afPosition[0];
                    float y = pLast[1] - pObject->m_afPosition[1];
                    float z = pLast[2] - pObject->m_afPosition[2];
                    if (z * z + y * y + x * x < fRadius * fRadius)
                        (*(AddFn**)p)[0x24 / 4](p, pObject);
                }
            }
        }
    }
}

#include <math.h>

extern "C" float g_fKynapse82D1FF24;
extern "C" float g_fKynapse82BA2EA4;
extern float* sub_82A117B0(float* pOut, float* pDirection); // todo callee (retail 82A117B0)

struct KySteeringOutput82A41EB8
{
    float m_fSpeed;
    float m_afDirection[3];
    float m_afAvoidance[3];
    bool  m_bAvoid;
    bool  m_bUnknown1D;
};

// PROVISIONAL name: CGapDynamicAvoidance vtable slot 15 (per 82055038): builds the steering output.
extern "C" void CGapDynamicAvoidance_Slot15_82A41EB8(char* p, KySteeringOutput82A41EB8* pOut)
{
    pOut->m_fSpeed = *(float*)(p + 0xE4);
    float fDx = *(float*)(p + 0x8C) - *(float*)(p + 0x5C);
    float fDz = *(float*)(p + 0x94) - *(float*)(p + 0x64);
    if (fDx == 0.0f && fDz == 0.0f)
    {
        float* pVelocity = (float*)(*(char**)(p + 0x58) + 0x48);
        pOut->m_afDirection[0] = pVelocity[0];
        pOut->m_afDirection[1] = pVelocity[1];
        pOut->m_afDirection[2] = pVelocity[2];
    }
    else
    {
        float fScale = 1.0f / sqrtf(fDz * fDz + fDx * fDx);
        bool bTurned = false;
        if (p[0x2C])
        {
            float* pForward = (float*)(*(char**)(p + 0x58) + 0x48);
            float fDot = (fDx * pForward[0] + pForward[2] * fDz + pForward[1] * 0.0f) * fScale;
            if (fDot < 0.0f)
                fDot = 0.0f;
            else if (fDot > 1.0f)
                fDot = 1.0f;
            float fStep = g_fKynapse82D1FF24;
            if (fStep > 1.0f)
                fStep = 1.0f;
            float fAngle = *(float*)(p + 0x30) * g_fKynapse82BA2EA4 * fStep;
            if (fAngle > 3.1415927f)
                fAngle = 3.1415927f;
            float fCos = (float)cos(fAngle);
            if (!(fDot > fCos))
            {
                float fForwardX = pForward[0];
                float fForwardY = pForward[1];
                float fForwardZ = pForward[2];
                float fSin;
                if (fForwardX * fDz - fForwardZ * fDx < 0.0f)
                    fSin = -(float)sin(fAngle);
                else
                    fSin = (float)sin(fAngle);
                pOut->m_afDirection[0] = fForwardX * fCos - fSin * fForwardZ;
                pOut->m_afDirection[1] = fForwardY;
                pOut->m_afDirection[2] = fSin * fForwardX + fForwardZ * fCos;
                bTurned = true;
            }
        }
        if (!bTurned)
        {
            pOut->m_afDirection[2] = fDz * fScale;
            pOut->m_afDirection[1] = fScale * 0.0f;
            pOut->m_afDirection[0] = fDx * fScale;
        }
    }
    pOut->m_bAvoid = false;
    float* pDirection = (float*)(p + 0xB4);
    float fLow = *(float*)(p + 0x34);
    float fCross = fabsf(pDirection[2] * fDx - pDirection[0] * fDz);
    float fHigh;
    if (p[0xF8])
    {
        fLow *= 0.9f;
        fHigh = *(float*)(p + 0x38);
    }
    else
        fHigh = *(float*)(p + 0x38) * 0.9f;
    if (fCross > fLow && fCross < fHigh)
    {
        float afVector[4];
        pOut->m_bAvoid = true;
        p[0xF8] = 1;
        float* pVector = sub_82A117B0(afVector, pDirection);
        pOut->m_afAvoidance[0] = pVector[0];
        pOut->m_afAvoidance[1] = pVector[1];
        pOut->m_afAvoidance[2] = pVector[2];
    }
    else
        p[0xF8] = 0;
    pOut->m_bUnknown1D = false;
}

// retail 82A27D10 (traversal base vtable 820545E0 slot 17): straight-line length of an edge. pEdge = { index, graph };
// the graph holds end indices at +0x38 / +0x3C and 0x14-byte points (position at +4) at +0x18.
extern "C" int sub_82A27D10(void* pThis, const int* pEdge, float* pLength)
{
    const char* pGraph = (const char*)pEdge[1];
    int nEdge = pEdge[0];
    const char* pPoints = *(const char* const*)(pGraph + 0x18);
    const float* pA = (const float*)(pPoints + (*(const int* const*)(pGraph + 0x3C))[nEdge] * 0x14 + 4);
    const float* pB = (const float*)(pPoints + (*(const int* const*)(pGraph + 0x38))[nEdge] * 0x14 + 4);
    float x = pA[0] - pB[0];
    float y = pA[1] - pB[1];
    float z = pA[2] - pB[2];
    *pLength = sqrtf(x * x + y * y + z * z);
    return 1;
}

extern void* sub_82A13D68();                           // retail 82A13D68
extern "C" int sub_82A12898(int nObj, unsigned nName); // retail 82A12898

// retail 82A27838 (traversal base vtable 820545E0 slot 2): XML setting reader. Names starting with '_' and "InstanceCount"
// are accepted and ignored; "AperiodicTask" looks the value up and stores the result at +8.
extern "C" int sub_82A27838(char* pThis, const void* pNode)
{
    if (pNode != 0 && sub_82690BC0(pNode) != 0 && *sub_82690BC0(pNode) == '_')
        return 1;
    const char* pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "InstanceCount") == 0)
        return 1;
    pName = sub_82690BC0(pNode);
    if (_stricmp(pName, "AperiodicTask") == 0)
    {
        const char* pValue = sub_8290FF18(pNode);
        int nObj = (int)sub_82A13D68();
        *(int*)(pThis + 8) = sub_82A12898(nObj, (unsigned)pValue);
        return 1;
    }
    return 0;
}

extern "C" void* g_apNodeIteratorVtbl_82054D54[];               // retail 82054D54
extern "C" void sub_82A40328(void* pOut, void* pList, void* pValue, void* pIterator); // retail 82A40328 (heap insert)

struct sGapIterator_82A40488
{
    void** m_pVtbl;
    void* m_pNode;
};

struct sGapValue_82A40488
{
    void** m_pVtbl;
    float m_fA, m_fB, m_fC, m_fBest;
    unsigned char m_bDone;
};

// retail 82A40488 (PROVISIONAL name): recycles every node of the list at +4 to its free chain, then pushes the start entry.
extern "C" void kyGap_RestartSearch_82A40488(void* pThis, float a, float b, float c)
{
    char* p = (char*)pThis;
    char* pList = *(char**)(p + 4);
    *(float*)(p + 0x10) = 3.4e38f;
    while (*(char**)(pList + 8))
    {
        *(*(char**)(pList + 8) + 0x24) = 0;
        char* pNext = *(char**)(*(char**)(pList + 8) + 0x20);
        *(char**)(*(char**)(pList + 8) + 0x20) = *(char**)(pList + 0x10);
        char* pNode = *(char**)(pList + 8);
        *(char**)(pList + 8) = pNext;
        *(char**)(pList + 0x10) = pNode;
    }
    *(int*)(pList + 0xC) = 0;
    *(int*)(pList + 0x14) = 0;

    sGapValue_82A40488 value;
    value.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    value.m_fA = a;
    value.m_fB = b;
    value.m_fC = c;
    value.m_fBest = 3.4e38f;
    value.m_bDone = 0;
    sGapIterator_82A40488 it;
    it.m_pVtbl = g_apNodeIteratorVtbl_82054D54;
    it.m_pNode = 0;
    char out[8];
    sub_82A40328(out, *(void**)(p + 4), &value, &it);
    *(float*)(p + 0x14) = c;
    *(float*)(p + 8) = a;
    *(float*)(p + 0xC) = b;
}

extern "C" void* sub_82A19468(int nObj, unsigned nKey);          // property lookup (retail 82A19468)

// retail 82A43218 (layout: offsets from the constructor only)
CRepulsorDynamicAvoidance::CRepulsorDynamicAvoidance(void* pParam)
{
    char* p = (char*)this;
    *(unsigned*)p = 0x82055200;
    *(int*)(p + 4) = 0;
    int nId = *(int*)(*(char**)((char*)pParam + 4) + 0x14);
    *(float*)(p + 0x18) = 0.0f;
    *(float*)(p + 0x14) = 0.0f;
    *(void**)(p + 0xC) = pParam;
    *(float*)(p + 0x1C) = 0.0f;
    *(float*)(p + 0x20) = 0.0f;
    *(int*)(p + 8) = nId;
    for (int k = 0x24; k <= 0x38; k += 4)
        *(float*)(p + k) = 0.0f;
    p[0x3C] = 0;
    *(float*)(p + 0x40) = 0.0f;
    p[0x44] = 0;
    *(int*)(p + 0x48) = 0;
    *(float*)(p + 0x4C) = 0.0f;
    *(float*)(p + 0x50) = 0.0f;
    *(float*)(p + 0x54) = 0.0f;
    *(int*)(p + 0x5C) = 0;
    *(float*)(p + 0x58) = 0.0f;
    *(float*)(p + 0xC4) = 0.0f;
    *(float*)(p + 0xC8) = 0.0f;
    *(float*)(p + 0xCC) = 0.0f;
    p[0xD0] = 0;
    *(float*)(p + 0xD4) = 0.0f;
    float fTimer = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
    *(float*)(p + 0xD8) = fTimer * 10.0f;
    *(float*)(p + 0xE8) = 10.0f;
    *(float*)(p + 0xDC) = 0.5f;
    *(float*)(p + 0xEC) = 0.5f;
    *(float*)(p + 0xE0) = 0.1f;
    *(float*)(p + 0xE4) = -1.0f;
    *(float*)(p + 0xF0) = 0.25f;
    *(float*)(p + 0xF4) = 5.0f;
    *(float*)(p + 0xFC) = 5.0f;
    *(float*)(p + 0xF8) = 0.7f;
    memset(p + 0x60, 0, 100);

    char* pOwner = *(char**)(p + 0xC);
    if (pOwner)
    {
        void* pRecord = sub_82A19468(*(int*)(*(char**)(pOwner + 4) + 0x14), 0x82D1D6EC);
        if (!pRecord || (*(float*)(p + 0x14) = *(float*)((char*)pRecord + 4)) == 0.0f)
            *(float*)(p + 0x14) = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
        pRecord = sub_82A19468(*(int*)(*(char**)(*(char**)(p + 0xC) + 4) + 0x14), 0x82D1DB3C);
        if (pRecord)
            *(float*)(p + 0x1C) = *(float*)((char*)pRecord + 4);
        pRecord = sub_82A19468(*(int*)(*(char**)(*(char**)(p + 0xC) + 4) + 0x14), 0x82D1D5D8);
        if (pRecord)
            *(float*)(p + 0x20) = *(float*)((char*)pRecord + 4);
    }
    else
    {
        *(float*)(p + 0x14) = g_pKynapseTimer ? *(float*)((char*)g_pKynapseTimer + 0xC) : 0.0f;
    }
    *(int*)(p + 0x10) = sub_82A15580(g_pKynapseTimer, (void*)0x82D20B58);
}

// retail 82A436E0 - PROVISIONAL name: CRepulsorDynamicAvoidance speed and direction output
void CRepulsorDynamicAvoidance_ComputeSteer_82A436E0(char* pThis, float* pOut)
{
    const float* pDir = *(const float**)(pThis + 8);
    float fDot = pDir[0x48 / 4] * *(float*)(pThis + 0xC4) +
                 (pDir[0x50 / 4] * *(float*)(pThis + 0xCC) + pDir[0x4C / 4] * *(float*)(pThis + 0xC8));
    float fScale;
    if (fDot > *(float*)(pThis + 0xF8)) {
        if (*(float*)(pThis + 0x58) < *(float*)(pThis + 0xFC)) {
            pOut[1] = *(float*)(pThis + 0xC4);
            pOut[2] = *(float*)(pThis + 0xC8);
            pOut[3] = *(float*)(pThis + 0xCC);
            pOut[0] = *(float*)(pThis + 0x20);
            return;
        }
        // ORIGINAL BUG: this path leaves the direction in pOut unwritten
        fScale = *(float*)(pThis + 0xEC);
    } else {
        pOut[1] = *(float*)(pThis + 0xC4);
        pOut[2] = *(float*)(pThis + 0xC8);
        pOut[3] = *(float*)(pThis + 0xCC);
        if (*(float*)(pThis + 0x58) < *(float*)(pThis + 0xFC))
            fScale = *(float*)(pThis + 0xF0);
        else
            fScale = *(float*)(pThis + 0xEC);
    }
    pOut[0] = fScale * *(float*)(pThis + 0x20);
}

// retail 82A43608 - PROVISIONAL name: CRepulsorDynamicAvoidance intercept times of a moving point (quadratic roots)
extern const float Glob_82000A8C;
extern const float Glob_82000A94;
extern const float Glob_82000B98;
extern const float Glob_82000B9C;

int CRepulsorDynamicAvoidance_SolveTimes_82A43608(void* pThis, const float* pVel, const float* pOffset,
                                                  const float* pfSpeed, float* pfT1, float* pfT2)
{
    float fRadius = *pfSpeed * Glob_82000B98;
    float fA = pVel[2] * pVel[2] + (pVel[0] * pVel[0] + pVel[1] * pVel[1]);
    float fC = pOffset[2] * pOffset[2] + (pOffset[0] * pOffset[0] + pOffset[1] * pOffset[1]) - fRadius * fRadius;
    float fB = (pOffset[2] * pVel[2] + (pOffset[0] * pVel[0] + pOffset[1] * pVel[1])) * Glob_82000A8C;
    float fZero = Glob_82000A94;
    if (fA == fZero) {
        if (fB == fZero)
            return 0;
        float fT = -(fC / fB);
        *pfT1 = fT;
        *pfT2 = fT;
        return 1;
    }
    float fDisc = fB * fB - fC * fA * Glob_82000B9C;
    if (fDisc < fZero)
        return 0;
    float fRoot = __fsqrts(fDisc);
    float fDen = fA * Glob_82000A8C;
    *pfT1 = (fRoot - fB) / fDen;
    *pfT2 = (-fB - fRoot) / fDen;
    return 1;
}

extern char* Glob_82D1FF2C; // retail 82D1FF2C (world unit settings; +0xC = scale)

// retail 82A44948 (PROVISIONAL name): CPointLockManager constructor (vtable 820552E0).
void* CPointLockManager_Ctor_82A44948(char* p)
{
    *(int*)(p + 4) = 0;
    *(float*)(p + 0x10) = 0.25f;
    *(int*)(p + 8) = 0;
    *(unsigned*)p = 0x820552E0;
    *(float*)(p + 0x14) = 0.5f;
    *(int*)(p + 0xC) = 5;
    float fA = Glob_82D1FF2C ? *(float*)(Glob_82D1FF2C + 0xC) : 0.0f;
    float fB = Glob_82D1FF2C ? *(float*)(Glob_82D1FF2C + 0xC) : 0.0f;
    *(float*)(p + 0x18) = (fB * fA) * 0.025f;
    float fC = Glob_82D1FF2C ? *(float*)(Glob_82D1FF2C + 0xC) : 0.0f;
    *(float*)(p + 0x1C) = fC * 5.0f;
    *(float*)(p + 0x48) = 0.0f;
    *(float*)(p + 0x4C) = 0.0f;
    *(float*)(p + 0x50) = 0.0f;
    return p;
}
