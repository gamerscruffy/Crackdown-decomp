// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Traversals and dynamic avoidance.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A03C40 (not decompiled yet).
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

extern "C" void sub_82A40488(void* pThis, float a, float b, float c); // todo callee (retail 82A40488)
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
    sub_82A40488(p, -1.0f, 1.0f, 3.4e38f);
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
