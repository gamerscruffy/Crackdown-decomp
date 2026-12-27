// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Graph and A* data.
#include <string.h>
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A2EB18 (not decompiled yet).
class CPathCostData
{
public:
    CPathCostData(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathCostData* Create(void* pParam);

    unsigned char m_Unknown00[0x18];
};

// retail 82A2F3A0
CPathCostData* CPathCostData::Create(void* pParam)
{
    return new CPathCostData(pParam);
}

// Constructor 82A324E0 (not decompiled yet).
class CGraphGenData
{
public:
    CGraphGenData(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphGenData* Create(void* pParam);

    unsigned char m_Unknown00[0x18];
};

// retail 82A32790
CGraphGenData* CGraphGenData::Create(void* pParam)
{
    return new CGraphGenData(pParam);
}

// Constructor 82A341F8 (not decompiled yet).
class CGraphGeneratorAgent
{
public:
    CGraphGeneratorAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphGeneratorAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x11C];
};

// retail 82A343D8
CGraphGeneratorAgent* CGraphGeneratorAgent::Create(void* pParam)
{
    return new CGraphGeneratorAgent(pParam);
}

class CGraphWrapper
{
public:
    CGraphWrapper()
    {
        m_nUnknown04 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphWrapper* Create();

    int m_nUnknown04;
};

// retail 82A2E8F8
CGraphWrapper* CGraphWrapper::Create()
{
    return new CGraphWrapper();
}

class CPointMapper
{
public:
    CPointMapper()
    {
        for (int i = 0; i < 5; i++)
            m_nUnknown0C[i] = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPointMapper* Create();

    int m_nUnknown04;
    int m_nUnknown08;
    int m_nUnknown0C[5];
};

// retail 82A0F980
CPointMapper* CPointMapper::Create()
{
    return new CPointMapper();
}

class CFindNearestData
{
public:
    CFindNearestData(void* pParam)
    {
        m_pOwner = pParam;
        m_nUnknown08 = pParam ? *reinterpret_cast<int*>(static_cast<char*>(pParam) + 0x14) : 0;
        for (int i = 0; i < 4; i++)
            m_nUnknown0C[i] = 0;
        m_bUnknown1C = false;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFindNearestData* Create(void* pParam);

    void* m_pOwner;
    int m_nUnknown08;
    int m_nUnknown0C[4];
    bool m_bUnknown1C;
    unsigned char m_Unknown1D[0x20 - 0x1D];
};

// retail 82A23FA8
CFindNearestData* CFindNearestData::Create(void* pParam)
{
    return new CFindNearestData(pParam);
}

class CAstarData
{
public:
    CAstarData(void* pParam)
    {
        m_pOwner = pParam;
        m_nUnknown08 = *reinterpret_cast<int*>(static_cast<char*>(pParam) + 0x14);
        m_nUnknown0C = 0;
        m_nUnknown10 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CAstarData* Create(void* pParam);

    void* m_pOwner;
    int m_nUnknown08;
    int m_nUnknown0C;
    int m_nUnknown10;
};

// retail 82A31650
CAstarData* CAstarData::Create(void* pParam)
{
    return new CAstarData(pParam);
}

// Constructor 82A37F80 (not decompiled yet).
class CSeedPathObject
{
public:
    CSeedPathObject(void* pA, void* pB);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CSeedPathObject* Create(void* pA, void* pB);

    unsigned char m_Unknown00[0x190];
};

// retail 82A38148
CSeedPathObject* CSeedPathObject::Create(void* pA, void* pB)
{
    return new CSeedPathObject(pA, pB);
}

// Base of CGraphGeneratorBrain; PROVISIONAL name; constructor 82A1B948 (not decompiled yet), size 0x1C as far as known.
class CGraphGeneratorBrainBase
{
public:
    CGraphGeneratorBrainBase(void* pA, void* pB);
    virtual void Unknown00();

    unsigned char m_Unknown04[0x1C - 4];
};

class CGraphGeneratorBrain : public CGraphGeneratorBrainBase
{
public:
    CGraphGeneratorBrain(void* pA, void* pB) : CGraphGeneratorBrainBase(pA, pB)
    {
        m_nUnknown1C = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphGeneratorBrain* Create(void* pA, void* pB);

    int m_nUnknown1C;
};

// retail 82A31C68
CGraphGeneratorBrain* CGraphGeneratorBrain::Create(void* pA, void* pB)
{
    return new CGraphGeneratorBrain(pA, pB);
}

extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC

// retail 82A30F10: CAstarData destructor body (PROVISIONAL free-function form; symbol name kept so the free-deleting destructor links).
// Frees each of the m_nUnknown08 buffers in the pointer array at +0xC, then the array itself.
void Dtor_82A30F10(void* pThis)
{
    int* p = (int*)pThis;
    *(unsigned*)pThis = 0x82054828;
    if (p[3] != 0)
    {
        for (int i = 0; i < p[2]; ++i)
            g_pKynapseFree(((void**)p[3])[i]);
        g_pKynapseFree((void*)p[3]);
    }
    *(unsigned*)pThis = 0x8207CAEC;
}

extern "C" int* sub_82A1B338(); // retail 82A1B338 (returns the kynapse global block; +0x400 = element count)
extern "C" int* sub_82A1B2C0(); // retail 82A1B2C0 (same block through a second accessor)

// retail 82A1B948: CGraphGeneratorBrainBase constructor body (r4 stored at +0x14, r5 = descriptor whose +8 is a factory called for +0x18).
void* sub_82A1B948(void* pThis, void* pOwner, void* pDesc)
{
    char* p = (char*)pThis;
    *(void**)(p + 0x14) = pOwner;
    *(unsigned*)p = 0x82053E40;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0x10) = 0;
    unsigned nCount = (unsigned)sub_82A1B338()[0x400 / 4];
    if (nCount)
    {
        nCount = (unsigned)sub_82A1B338()[0x400 / 4];
        *(void**)(p + 4) = sub_82185520(nCount > 0x3FFFFFFF ? (size_t)-1 : (size_t)(nCount << 2));
    }
    else
        *(void**)(p + 4) = 0;
    nCount = (unsigned)sub_82A1B2C0()[0x400 / 4];
    if (nCount)
    {
        nCount = (unsigned)sub_82A1B2C0()[0x400 / 4];
        *(void**)(p + 0xC) = sub_82185520(nCount > 0x3FFFFFFF ? (size_t)-1 : (size_t)(nCount << 2));
    }
    else
        *(void**)(p + 0xC) = 0;
    void* pFactory = *(void**)((char*)pDesc + 8);
    if (!pFactory)
        *(void**)(p + 0x18) = 0;
    else
        *(void**)(p + 0x18) = ((void* (*)())pFactory)();
    return pThis;
}

// retail 82A1AD58: CGraphGeneratorBrainBase destructor body; deletes every object in the pointer arrays at +4 (count +8) and +0xC (count +0x10), frees the arrays, deletes the object at +0x18, then sets the root vtable.
extern "C" void sub_82A1AD58(void* pThis)
{
    typedef void (*DtorFn)(void*, int);
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053E40;
    if (*(int**)(p + 4))
    {
        for (int i = 0; i < *(int*)(p + 8); i++)
        {
            void* pObj = (*(void***)(p + 4))[i];
            if (pObj)
            {
                if (pObj)
                    (*(DtorFn**)pObj)[0](pObj, 1);
                (*(void***)(p + 4))[i] = 0;
            }
        }
        g_pKynapseFree(*(void**)(p + 4));
    }
    if (*(void**)(p + 0x18))
    {
        void* pObj = *(void**)(p + 0x18);
        (*(DtorFn**)pObj)[0](pObj, 1);
        *(void**)(p + 0x18) = 0;
    }
    if (*(int**)(p + 0xC))
    {
        for (int i = 0; i < *(int*)(p + 0x10); i++)
        {
            void* pObj = (*(void***)(p + 0xC))[i];
            if (pObj)
            {
                if (pObj)
                    (*(DtorFn**)pObj)[0](pObj, 1);
                (*(void***)(p + 0xC))[i] = 0;
            }
        }
        g_pKynapseFree(*(void**)(p + 0xC));
    }
    *(unsigned*)p = 0x8207CAEC;
}

// retail 82A31CC8 scalar deleting destructor (PROVISIONAL free-function form; vtable 82054850 is the one CGraphGeneratorBrain::Create stores)
void* CGraphGeneratorBrain_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x82054850;
    sub_82A1AD58(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A0F7E8 (PROVISIONAL name): returns the class key (retail 82D1F4D8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPointMapper_GetClassKey_82A0F7E8()
{
    return (const void*)0x82D1F4D8;
}

// retail 82A23118 (PROVISIONAL name): returns the class key (retail 82D23EF4) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFindNearestData_GetClassKey_82A23118()
{
    return (const void*)0x82D23EF4;
}

// retail 82A2E8E0 (PROVISIONAL name): returns the class key (retail 82D26E3C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGraphWrapper_GetClassKey_82A2E8E0()
{
    return (const void*)0x82D26E3C;
}

// retail 82A2EB90 (PROVISIONAL name): returns the class key (retail 82D27064) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPathCostData_GetClassKey_82A2EB90()
{
    return (const void*)0x82D27064;
}

// retail 82A30338 (PROVISIONAL name): returns the class key (retail 82D2728C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CAccessWaysData_GetClassKey_82A30338()
{
    return (const void*)0x82D2728C;
}

// retail 82A30F00 (PROVISIONAL name): returns the class key (retail 82D273A0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CAstarData_GetClassKey_82A30F00()
{
    return (const void*)0x82D273A0;
}

// retail 82A31B78 (PROVISIONAL name): returns the class key (retail 82D274BC) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGraphGeneratorBrain_GetClassKey_82A31B78()
{
    return (const void*)0x82D274BC;
}

// retail 82A32530 (PROVISIONAL name): returns the class key (retail 82D275E8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGraphGenData_GetClassKey_82A32530()
{
    return (const void*)0x82D275E8;
}

// retail 82A33318 (PROVISIONAL name): returns the class key (retail 82D28324) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGraphGeneratorAgent_GetClassKey_82A33318()
{
    return (const void*)0x82D28324;
}

// retail 82A37FD0 (PROVISIONAL name): returns the class key (retail 82D28454) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSeedPathObject_GetClassKey_82A37FD0()
{
    return (const void*)0x82D28454;
}

// retail 82A1B0A0: vtable 82054850 slot 6 (PROVISIONAL name): forwards to both child lists.
void kyGraph_Slot6_82A1B0A0(char* pThis)
{
    typedef void (*tCall)(void*);
    for (int i = 0; i < *(int*)(pThis + 0x10); i++)
    {
        void* pItem = (*(void***)(pThis + 0xC))[i];
        ((tCall)(*(void***)pItem)[0x18 / 4])(pItem);
    }
    for (int j = 0; j < *(int*)(pThis + 8); j++)
    {
        void* pItem = (*(void***)(pThis + 4))[j];
        ((tCall)(*(void***)pItem)[0x20 / 4])(pItem);
    }
}

// retail 82A1B138: vtable 82054850 slot 7 (PROVISIONAL name): forwards to both child lists.
void kyGraph_Slot7_82A1B138(char* pThis)
{
    typedef void (*tCall)(void*);
    for (int i = 0; i < *(int*)(pThis + 0x10); i++)
    {
        void* pItem = (*(void***)(pThis + 0xC))[i];
        ((tCall)(*(void***)pItem)[0x1C / 4])(pItem);
    }
    for (int j = 0; j < *(int*)(pThis + 8); j++)
    {
        void* pItem = (*(void***)(pThis + 4))[j];
        ((tCall)(*(void***)pItem)[0x24 / 4])(pItem);
    }
}

extern bool sub_82A1B5B8(void* pThis);
extern void* sub_82A1B028(void* pThis, const void* pKey);
extern char g_KyKey82D28324[];
extern int g_nKy82D28300;
extern int g_nKy82D28304;
extern int g_nKy82D274B4;
extern int g_nKy82D274B8;

// retail 82A31B88: vtable 82054850 slot 2 (PROVISIONAL name).
bool kyGraph_Slot2_82A31B88(char* pThis)
{
    if (sub_82A1B5B8(pThis))
    {
        void* p = sub_82A1B028(pThis, g_KyKey82D28324);
        *(void**)(pThis + 0x1C) = p;
        if (p)
        {
            g_nKy82D274B4 = g_nKy82D28300;
            g_nKy82D274B8 = g_nKy82D28304;
            return true;
        }
    }
    return false;
}

extern void sub_82A1AEC8(void* pThis);

// retail 82A31C08: vtable 82054850 slot 4 (PROVISIONAL name).
void kyGraph_Slot4_82A31C08(char* pThis)
{
    sub_82A1AEC8(pThis);
    if (*(int*)(*(char**)(pThis + 0x1C) + 0xC) == 0)
    {
        g_nKy82D274B4 = g_nKy82D28300;
        g_nKy82D274B8 = g_nKy82D28304;
    }
}

extern int sub_82A15580(void* pRegistry, void* pKey);
extern "C" void* g_pKynapseTimer;
extern int sub_82A0E630(int nClass, const void* pName);

// retail 82A2E818: vtable 820546C8 slot 1 (PROVISIONAL name): binds the object named by the node.
bool kyGraph_Slot1_82A2E818(char* pThis, const char* pNode)
{
    if (!pNode)
        return false;
    const void* pName = *(const void* const*)(pNode + 0xC);
    if (!pName)
        return false;
    int nClass = sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    if (!nClass)
        return false;
    int nObject = sub_82A0E630(nClass, pName);
    *(int*)(pThis + 4) = nObject;
    return nObject != 0;
}

// retail 82A2E8A8: vtable 820546C8 slot 3 (PROVISIONAL name): data of entry nIndex.
// ORIGINAL BUG: returns address 4, not null, for a missing entry.
void* kyGraph_Slot3_82A2E8A8(char* pThis, unsigned int nIndex)
{
    char* pTable = *(char**)(pThis + 4);
    char* pEntry = 0;
    if (nIndex < *(unsigned int*)(pTable + 0xC))
    {
        char* p = *(char**)(pTable + 0x18) + nIndex * 0x14;
        if (*(int*)p != -1)
            pEntry = p;
    }
    return pEntry + 4;
}

extern "C" int _stricmp(const char* a, const char* b);                     // retail 82ABD120
extern void* sub_82A18768(const void* pNode, const char* pName);           // retail 82A18768 (XML node's named attribute)
extern unsigned char sub_82A231B0(void* pThis, void* pRaw, int nFlag);     // retail 82A231B0
extern void (*g_pfnKyFree82BA2BFC)(void* p);

// retail 82A0F758 (vtable 82053AC0 slot 6) - PROVISIONAL name: CPointMapper: index of a key in the table at +0x18.
int CPointMapper_Slot6_82A0F758(const char* pThis, int nKey, int* pIndex)
{
    unsigned int i = 0;
    unsigned int nCount = *(const unsigned int*)(pThis + 0xC);
    if (nCount != 0)
    {
        const int* pKeys = *(int* const*)(pThis + 0x18);
        do
        {
            if (*pKeys == nKey)
            {
                *pIndex = i;
                return 1;
            }
            i++;
            pKeys++;
        } while (i < nCount);
    }
    return 0;
}

// retail 82A0F678 (vtable 82053AC0 slot 7) - PROVISIONAL name: CPointMapper: index of a name in the table at +0x14.
int CPointMapper_Slot7_82A0F678(const char* pThis, const char* pName, unsigned int* pIndex)
{
    for (*pIndex = 0; *pIndex < *(const unsigned int*)(pThis + 0xC); ++*pIndex)
    {
        if (_stricmp(pName, (*(const char** const*)(pThis + 0x14))[*pIndex]) == 0)
            return 1;
    }
    return 0;
}

// retail 82A0F6F8 (vtable 82053AC0 slot 8) - PROVISIONAL name: CPointMapper: maps a point handle to another index.
int CPointMapper_Slot8_82A0F6F8(const char* pThis, const char* pHandle, int nTo, int* pOut)
{
    int nIndex = *(const int*)(pHandle + 0x50);
    int nFrom = *(const int*)(pHandle + 0x54);
    if (*(const unsigned char*)(pHandle + 0x58) == 0)
        return 0;
    if (nFrom == nTo)
    {
        *pOut = nIndex;
        return 1;
    }
    int nValue = (*(int** const* const*)(pThis + 0x1C))[nFrom][nTo][nIndex];
    *pOut = nValue;
    if (nValue == -1)
        return 0;
    return 1;
}

// retail 82A23128 (vtable 82054358 slot 5) - PROVISIONAL name: CFindNearestData: drops its three buffers.
void CFindNearestData_Slot5_82A23128(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x1C) != 0)
    {
        *(unsigned char*)(pThis + 0x1C) = 0;
    }
    else
    {
        if (*(void**)(pThis + 0xC) != 0)
            g_pfnKyFree82BA2BFC(*(void**)(pThis + 0xC));
        if (*(void**)(pThis + 0x10) != 0)
            g_pfnKyFree82BA2BFC(*(void**)(pThis + 0x10));
        if (*(void**)(pThis + 0x14) != 0)
            g_pfnKyFree82BA2BFC(*(void**)(pThis + 0x14));
    }
    *(void**)(pThis + 0xC) = 0;
    *(void**)(pThis + 0x10) = 0;
    *(void**)(pThis + 0x14) = 0;
}

// retail 82A24608 (vtable 82054358 slot 1) - PROVISIONAL name: CFindNearestData: loads the element's raw data.
int CFindNearestData_Slot1_82A24608(void* pThis, void* pNode)
{
    void* pRaw = sub_82A18768(pNode, "RawData");
    if (pRaw == 0)
        return 0;
    return sub_82A231B0(pThis, pRaw, 0);
}

extern "C" int sub_82A303E8(void* pThis, void* pRaw); // todo callee (retail 82A303E8)

// retail 82A2EC00 (vtable 82054724 slot 1) - PROVISIONAL name: CPathCostData: loads the element's raw data.
extern "C" int CPathCostData_Slot1_82A2EC00(void* pThis, void* pNode)
{
    void* pRaw = sub_82A18768(pNode, "RawData");
    if (pRaw == 0)
        return 0;
    return (*(int (**)(void*, void*))(*(char**)pThis + 0x14))(pThis, pRaw);
}

// retail 82A30DC8 (vtable 820547C0 slot 1) - PROVISIONAL name: CAccessWaysData: loads the element's raw data.
extern "C" int CAccessWaysData_Slot1_82A30DC8(void* pThis, void* pNode)
{
    void* pRaw = sub_82A18768(pNode, "RawData");
    if (pRaw == 0)
        return 0;
    return sub_82A303E8(pThis, pRaw);
}

// retail 82A30A50 (vtable 820547C0 slot 12) - PROVISIONAL name: CAccessWaysData: allocates the index list.
extern "C" void CAccessWaysData_Slot12_82A30A50(char* pThis, const char* pGraph)
{
    unsigned int nCount = *(const unsigned int*)(pGraph + 0x30);
    void* pList = sub_82185520(nCount > 0x7FFFFFFF ? 0xFFFFFFFF : nCount * 2);
    *(void**)(pThis + 0x18) = pList;
    *(short*)(pThis + 0x1C) = 0;
}

struct KyVertexRef82A30AA8
{
    int nIndex;
    char m_Unknown04[0x10];
};

// retail 82A30AA8 (vtable 820547C0 slot 14) - PROVISIONAL name: CAccessWaysData: collects one-way vertices.
extern "C" int CAccessWaysData_Slot14_82A30AA8(char* pThis, const int* pArg)
{
    int nEdge = pArg[0];
    const char* pGraph = (const char*)pArg[1];
    unsigned char* pMarks = *(unsigned char**)(pThis + 0x14);
    KyVertexRef82A30AA8* pRefs = *(KyVertexRef82A30AA8**)(pGraph + 0x18);
    if (pMarks[pRefs[(*(int**)(pGraph + 0x3C))[nEdge]].nIndex] == 1
        && pMarks[pRefs[(*(int**)(pGraph + 0x38))[nEdge]].nIndex] == 0)
    {
        (*(short**)(pThis + 0x18))[*(short*)(pThis + 0x1C)] = (short)nEdge;
        ++*(short*)(pThis + 0x1C);
    }
    return 1;
}

extern bool PathVisibilityTest_82185F18(void* sub, int a, int mode, int b, int c, float f); // retail 82185F18

// retail 82A30B90 (vtable 820547C0 slot 13) - PROVISIONAL name: CAccessWaysData: marks a blocked vertex.
extern "C" int CAccessWaysData_Slot13_82A30B90(char* pThis, const int* pArg, int a, int b)
{
    bool bVisible = PathVisibilityTest_82185F18(pThis + 4, (int)(pArg + 1), 1, b, 0, 0.0f);
    (*(unsigned char**)(pThis + 0x14))[pArg[0]] = !bVisible;
    return 1;
}

struct KyCallbacks82BA2C08
{
    char m_Unknown00[0x4C];
    void (*m_pfn4C)(void*, int, int, int);
    void* (*m_pfnOpen)(const void*, const char*);
    void (*m_pfnClose)(void*);
};
extern "C" KyCallbacks82BA2C08 g_KyCallbacks82BA2C08; // retail 82BA2C08

// retail 82A31D30 (vtable 82054850 slot 11) - PROVISIONAL name: CGraphGeneratorBrain: calls the draw hook.
extern "C" int CGraphGeneratorBrain_Slot11_82A31D30(void* pThis, char* pArg)
{
    if (g_KyCallbacks82BA2C08.m_pfn4C)
        g_KyCallbacks82BA2C08.m_pfn4C(pArg + 4, 0xFF, 0, 0);
    return 1;
}

// retail 82A32610 (vtable 820548B4 slot 4) - PROVISIONAL name: CGraphGenData: creates the file.
extern "C" int CGraphGenData_Slot4_82A32610(void* pThis, const void* pPath)
{
    void* pFile = g_KyCallbacks82BA2C08.m_pfnOpen(pPath, "wb");
    if (pFile)
        g_KyCallbacks82BA2C08.m_pfnClose(pFile);
    return 1;
}

struct KyParam82A32DE8
{
    int m_Unknown00;
    float m_fValue;
};

// retail 82A32DE8 (vtable 820548E0 slot 5) - PROVISIONAL name: CGraphGeneratorAgent: scales its parameters.
extern "C" int CGraphGeneratorAgent_Slot5_82A32DE8(char* p)
{
#define KY_F(o) (*(float*)(p + (o)))
#define KY_P(o) ((*(KyParam82A32DE8**)(p + (o)))->m_fValue)
    KY_F(0x118) = KY_P(0x104);
    KY_F(0x88) = KY_F(0x8C) * KY_P(0x108);
    KY_F(0x90) = KY_F(0x94) * KY_P(0x10C);
    KY_F(0xA0) = KY_F(0xA4) * KY_P(0x10C);
    KY_F(0xA8) = KY_F(0xAC) * KY_P(0x108);
    KY_F(0x98) = KY_F(0x9C) * KY_P(0x10C);
    KY_F(0xB0) = KY_F(0xB4) * KY_P(0x10C);
    KY_F(0xB8) = KY_F(0xBC) * KY_P(0x10C);
#undef KY_F
#undef KY_P
    return 1;
}

extern "C" bool sub_82A26C90(void* pThis, void* pNode);       // todo callee (retail 82A26C90)
extern "C" const char* sub_82A18878(void* pNode, const char* pName); // todo callee (retail 82A18878)
extern int sub_82A0E630(void* pManager, const char* pName);    // retail 82A0E630, as declared in Agents.cpp
extern int sub_82A15580(void* pObj, void* pKey);

// retail 82A38078 (vtable 82054C30 slot 1) - PROVISIONAL name: CSeedPathObject: reads the seed graph.
extern "C" bool CSeedPathObject_Slot1_82A38078(char* pThis, void* pNode)
{
    if (!sub_82A26C90(pThis, pNode))
        return false;
    const char* pName = sub_82A18878(pNode, "SEED_GRAPH");
    if (!pName)
        return false;
    strcpy(pThis + 0x84, pName);
    void* pManager = (void*)sub_82A15580(g_pKynapseTimer, (void*)0x82D23DA0);
    if (!pManager)
        return false;
    int nGraph = sub_82A0E630(pManager, pThis + 0x84);
    *(int*)(pThis + 0x184) = nGraph;
    return nGraph != 0;
}

extern "C" int sub_82A30FA0(void* pThis, void* pRaw); // todo callee (retail 82A30FA0)

// retail 82A31710 (vtable 82054828 slot 1) - PROVISIONAL name: CAstarData: allocates the rows and loads.
extern "C" int CAstarData_Slot1_82A31710(char* p, void* pNode)
{
    if (*(int*)(p + 8) > 0)
    {
        unsigned int nCount = *(int*)(p + 8);
        *(void***)(p + 0xC) = (void**)sub_82185520(nCount > 0x3FFFFFFF ? 0xFFFFFFFF : nCount * 4);
        for (int i = 0; i < *(int*)(p + 8); ++i)
        {
            unsigned int nRow = *(int*)(p + 8);
            void* pRow = sub_82185520(nRow > 0x3FFFFFFF ? 0xFFFFFFFF : nRow * 4);
            (*(void***)(p + 0xC))[i] = pRow;
        }
        void* pRaw = sub_82A18768(pNode, "RawData");
        if (pRaw)
            return sub_82A30FA0(p, pRaw);
    }
    else
    {
        *(void**)(p + 0xC) = 0;
    }
    return 0;
}
