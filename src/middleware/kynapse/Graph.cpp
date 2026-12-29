// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Graph and A* data.
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

extern "C" void* g_CPathCostDataVtbl[];  // retail vtable 82054724
extern "C" void* g_CGraphGenDataVtbl[];  // retail vtable 820548B4

// Constructor 82A2EB18.
class CPathCostData
{
public:
    CPathCostData(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathCostData* Create(void* pParam);

    unsigned char m_Unknown00[0x18];
};

// retail 82A2EB18 (PROVISIONAL layout: offsets from the constructor only)
CPathCostData::CPathCostData(void* pParam)
{
    char* p = (char*)this;
    *(float*)(p + 0x10) = 0.0f;
    *(void**)(p + 4) = pParam;
    *(void***)p = g_CPathCostDataVtbl;
    *(int*)(p + 0x14) = 0;
    int n = *(int*)((char*)pParam + 0x14);
    *(int*)(p + 0xC) = n;
    if (n)
        *(void**)(p + 8) = sub_82185520(n * n);
    else
        *(int*)(p + 8) = 0;
}

// retail 82A2F3A0
CPathCostData* CPathCostData::Create(void* pParam)
{
    return new CPathCostData(pParam);
}

// Constructor 82A324E0.
class CGraphGenData
{
public:
    CGraphGenData(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGraphGenData* Create(void* pParam);

    unsigned char m_Unknown00[0x18];
};

// retail 82A324E0 (PROVISIONAL layout: offsets from the constructor only)
CGraphGenData::CGraphGenData(void* pParam)
{
    char* p = (char*)this;
    *(void**)(p + 4) = pParam;
    *(void***)p = g_CGraphGenDataVtbl;
    unsigned n = *(unsigned*)((char*)pParam + 0x14);
    *(unsigned*)(p + 0xC) = n;
    if (n < 10000)
        *(unsigned*)(p + 0xC) = 10000;
    n = *(unsigned*)((char*)pParam + 0x30);
    *(unsigned*)(p + 0x14) = n;
    if (n < 10000)
        *(unsigned*)(p + 0x14) = 10000;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0x10) = 0;
}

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

extern "C" void sub_82A1AEC8(void* pThis);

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
    char m_Unknown58[0x60 - 0x58];
    unsigned int (*m_pfnWrite)(const void*, unsigned int, unsigned int, void*);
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

// retail 82A2EC60 (vtable 82054724 slot 5) - PROVISIONAL name: CPathCostData: loads its grid from the file manager.
extern "C" int CPathCostData_Slot5_82A2EC60(char* pThis, int nHandle)
{
    void* pFile = *(void**)((char*)g_pKynapseTimer + 4);
    void** pVt = *(void***)pFile;
    if (!((char (*)(void*))pVt[2])(pFile))
        return 0;
    char aTag[0x18];
    unsigned long nVersion;
    if (((int (*)(void*, int, void*, int))(*(void***)pFile)[3])(pFile, nHandle, aTag, 0x15) == 0x15
        && ((int (*)(void*, int, void*, int))(*(void***)pFile)[3])(pFile, nHandle, &nVersion, 4) == 4)
    {
        nVersion = _byteswap_ulong(nVersion);
        aTag[0x15] = 0;
        if (!strcmp((const char*)0x82054708, aTag) && nVersion == 1)
        {
            unsigned long* pSize = (unsigned long*)(pThis + 0x10);
            if (((int (*)(void*, int, void*, int))(*(void***)pFile)[3])(pFile, nHandle, pSize, 4) == 4)
            {
                *pSize = _byteswap_ulong(*pSize);
                int nCells = *(int*)(pThis + 0xC) * *(int*)(pThis + 0xC);
                if (((int (*)(void*, int, void*, int))(*(void***)pFile)[3])(pFile, nHandle, *(void**)(pThis + 8), nCells)
                    == *(int*)(pThis + 0xC) * *(int*)(pThis + 0xC))
                {
                    ((void (*)(void*, int))(*(void***)pFile)[4])(pFile, nHandle);
                    return 1;
                }
            }
        }
    }
    ((void (*)(void*, int))(*(void***)pFile)[4])(pFile, nHandle);
    return 0;
}

extern "C" char sub_82185F18(const float* pFrom, const float* pTo, int nFlags, float fRadius, int nArg); // todo callee (retail 82185F18)

struct KyVertexList82A0F7F8
{
    virtual void Unused0() = 0;
    virtual void Unused1() = 0;
    virtual unsigned int GetCount() = 0;
    virtual float* GetPosition(unsigned int nIndex) = 0;
};

// retail 82A0F7F8 (vtable 82053AC0 slot 10) - PROVISIONAL name: CPointMapper: nearest visible vertex.
extern "C" int CPointMapper_Slot10_82A0F7F8(char* pThis, int, KyVertexList82A0F7F8* pList, const float* pPos)
{
    int nBest = -1;
    float fBest = 3.4e38f;
    for (unsigned int i = 0; i < pList->GetCount(); ++i)
    {
        float* pVertex = pList->GetPosition(i);
        float dy = pVertex[1] - pPos[1];
        if ((dy < 0.0f ? -dy : dy) <= *(float*)(pThis + 4))
        {
            float dx = pVertex[0] - pPos[0];
            float dz = pVertex[2] - pPos[2];
            float fDist = dz * dz + (dy * dy + dx * dx);
            if (fDist <= fBest && !sub_82185F18(pPos, pVertex, 2, *(float*)(pThis + 8), 0) && fDist < fBest)
            {
                fBest = fDist;
                nBest = (int)i;
            }
        }
    }
    return nBest;
}

// retail 82A2F250 (vtable 82054724 slot 4) - PROVISIONAL name: CPathCostData: saves its grid.
extern "C" int CPathCostData_Slot4_82A2F250(char* pThis, const void* pPath)
{
    if (*(void**)(pThis + 8) && *(int*)(pThis + 0xC) > 0)
    {
        void* pFile = g_KyCallbacks82BA2C08.m_pfnOpen(pPath, "wb");
        if (pFile)
        {
            unsigned long nSize = _byteswap_ulong(*(unsigned long*)(pThis + 0x10));
            unsigned long nVersion = _byteswap_ulong(1);
            if (g_KyCallbacks82BA2C08.m_pfnWrite((const void*)0x82054708, 1, 0x15, pFile) == 0x15
                && g_KyCallbacks82BA2C08.m_pfnWrite(&nVersion, 4, 1, pFile) == 1
                && g_KyCallbacks82BA2C08.m_pfnWrite(&nSize, 4, 1, pFile) == 1
                && g_KyCallbacks82BA2C08.m_pfnWrite(*(void**)(pThis + 8), 1, *(int*)(pThis + 0xC) * *(int*)(pThis + 0xC), pFile)
                       == (unsigned int)(*(int*)(pThis + 0xC) * *(int*)(pThis + 0xC)))
            {
                g_KyCallbacks82BA2C08.m_pfnClose(pFile);
                return 1;
            }
            g_KyCallbacks82BA2C08.m_pfnClose(pFile);
        }
    }
    return 0;
}

struct KySegment8205331C
{
    float m_aStart[3];
    float m_aEnd[3];
    KySegment8205331C()
    {
        m_aStart[0] = m_aStart[1] = m_aStart[2] = 0.0f;
        m_aEnd[0] = m_aEnd[1] = m_aEnd[2] = 0.0f;
    }
    virtual ~KySegment8205331C() {}
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A381F8 (vtable 82054C30 slot 15) - PROVISIONAL name: CSeedPathObject: builds its segment list.
extern "C" KySegment8205331C* CSeedPathObject_Slot15_82A381F8(char* p)
{
    if (!*(KySegment8205331C**)(p + 0x188))
    {
        char* pData = *(char**)(p + 0x184);
        int nVertices = *(int*)(pData + 0x14);
        int nEdges = *(int*)(pData + 0x30);
        unsigned int nTotal = nVertices + nEdges;
        *(unsigned int*)(p + 0x18C) = nTotal;
        *(KySegment8205331C**)(p + 0x188) = new KySegment8205331C[nTotal];
        int i;
        for (i = 0; i < nVertices; ++i)
        {
            char* pMesh = *(char**)(p + 0x184);
            int* pVertex = 0;
            if ((unsigned int)i < *(unsigned int*)(pMesh + 0xC))
            {
                pVertex = (int*)(*(char**)(pMesh + 0x18) + i * 0x14);
                if (*pVertex == -1)
                    pVertex = 0;
            }
            // ORIGINAL BUG: a missing vertex is read through a null pointer
            KySegment8205331C* pSegments = *(KySegment8205331C**)(p + 0x188);
            pSegments[i].m_aStart[0] = ((float*)pVertex)[1];
            pSegments[i].m_aStart[1] = ((float*)pVertex)[2];
            pSegments[i].m_aStart[2] = ((float*)pVertex)[3];
            pSegments = *(KySegment8205331C**)(p + 0x188);
            pSegments[i].m_aEnd[0] = ((float*)pVertex)[1];
            pSegments[i].m_aEnd[1] = ((float*)pVertex)[2];
            pSegments[i].m_aEnd[2] = ((float*)pVertex)[3];
        }
        for (i = 0; i < nEdges; ++i)
        {
            char* pMesh = *(char**)(p + 0x184);
            int* pEdge = 0;
            if ((unsigned int)i < *(unsigned int*)(pMesh + 0x28))
            {
                pEdge = (int*)(*(char**)(pMesh + 0x34) + i * 8);
                if (*pEdge == -1)
                    pEdge = 0;
            }
            KySegment8205331C* pSegments = *(KySegment8205331C**)(p + 0x188);
            char* pGraph = (char*)pEdge[1];
            float* pFrom = (float*)(*(char**)(pGraph + 0x18) + (*(int**)(pGraph + 0x38))[pEdge[0]] * 0x14);
            KySegment8205331C& segment = pSegments[nVertices + i];
            segment.m_aStart[0] = pFrom[1];
            segment.m_aStart[1] = pFrom[2];
            segment.m_aStart[2] = pFrom[3];
            pGraph = (char*)pEdge[1];
            float* pTo = (float*)(*(char**)(pGraph + 0x18) + (*(int**)(pGraph + 0x3C))[pEdge[0]] * 0x14);
            KySegment8205331C& segment2 = (*(KySegment8205331C**)(p + 0x188))[nVertices + i];
            segment2.m_aEnd[0] = pTo[1];
            segment2.m_aEnd[1] = pTo[2];
            segment2.m_aEnd[2] = pTo[3];
        }
    }
    return *(KySegment8205331C**)(p + 0x188);
}

extern int Wrapper_82A34BE8(int p0, int p1, int p2, int p3); // retail 82A34BE8 (really takes (this, writer, float, int))
extern "C" int sub_82A375D0();                  // todo callee (retail 82A375D0)
extern "C" void sub_82A2C5E8(void* pWriter);    // todo callee (retail 82A2C5E8)
extern "C" int sub_82A367D8(void* pThis);       // todo callee (retail 82A367D8)
extern "C" int sub_82A34EE0(void* pThis);       // todo callee (retail 82A34EE0)
extern "C" int sub_82A34420(void* pThis);       // todo callee (retail 82A34420)
extern "C" unsigned char g_nKyGenState82D28320; // retail 82D28320
extern "C" unsigned char g_bKyGenDirty82BA2E04; // retail 82BA2E04

struct KyWriter82D28300
{
    virtual void Unused0() = 0;
    virtual void Unused1() = 0;
    virtual bool Exists(const char* pPath) = 0;
    virtual void Unused3() = 0;
    virtual void Unused4() = 0;
    virtual void Unused5() = 0;
    virtual void Unused6() = 0;
    virtual void Unused7() = 0;
    virtual void Unused8() = 0;
    virtual bool Save(const char* pPath, int nSize) = 0;
    virtual void Unused10() = 0;
    virtual void Abort() = 0;

    int m_nUnknown04;
    float m_fValue;
};

// retail 82A32E78 (vtable 820548E0 slot 6) - PROVISIONAL name: CGraphGeneratorAgent: advances the generation state machine.
extern "C" int CGraphGeneratorAgent_Slot6_82A32E78(char* p)
{
    int nResult = 0;
    KyWriter82D28300*& pWriter = *(KyWriter82D28300**)&g_nKy82D28300;
    if (p[0x74] && g_nKyGenState82D28320 == 1)
    {
        nResult = sub_82A375D0();
        if (p[0x22])
        {
            sub_82A2C5E8(pWriter);
            pWriter->m_fValue = *(float*)(p + 0x78);
            pWriter->Save((const char*)0x82D27F00, 0x1F);
            ((void (*)(void*, void*, float, int))Wrapper_82A34BE8)(p, pWriter, 0.0f, 1);
            pWriter->Save((const char*)0x82D27B00, 0x1F);
            g_nKyGenState82D28320 = 2;
            p[0x22] = 0;
            g_bKyGenDirty82BA2E04 = 1;
        }
    }
    if (p[0x76] && g_nKyGenState82D28320 == 2)
    {
        nResult = sub_82A367D8(p);
        if (p[0x22])
        {
            sub_82A2C5E8(pWriter);
            g_nKyGenState82D28320 = 3;
            p[0x22] = 0;
            g_bKyGenDirty82BA2E04 = 1;
        }
    }
    if (p[0x75] && g_nKyGenState82D28320 == 3)
    {
        nResult = sub_82A34EE0(p);
        if (p[0x22])
        {
            sub_82A2C5E8(pWriter);
            pWriter->m_fValue = *(float*)(p + 0xC0);
            if (!pWriter->Save((const char*)0x82D27700, 0x1F) || !pWriter->Exists((const char*)0x82D27700))
            {
                pWriter->Abort();
                return 0;
            }
            g_nKyGenState82D28320 = 5;
            p[0x22] = 0;
            g_bKyGenDirty82BA2E04 = 1;
        }
    }
    if (g_nKyGenState82D28320 == 5)
    {
        nResult = sub_82A34420(p);
        if (p[0x22])
            g_nKyGenState82D28320 = 6;
    }
    if (g_nKyGenState82D28320 == 6)
        nResult = 1;
    return nResult;
}

struct KyGenVec3
{
    float x, y, z;
    KyGenVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct KyGenCell820548C8
{
    unsigned char m_b04;
    unsigned char m_b05;
    int m_n08;
    float m_f0C;
    float m_f10;
    KyGenVec3 m_aPoint[36];
    float m_afDistance[36];
    unsigned char m_abFree[36];
    KyGenCell820548C8();
    virtual ~KyGenCell820548C8() {}
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A32670 - PROVISIONAL name: graph generation cell constructor (vtable 820548C8).
KyGenCell820548C8::KyGenCell820548C8() : m_b04(0), m_b05(0), m_n08(-1), m_f0C(0.0f), m_f10(0.0f)
{
    for (int i = 0; i < 36; ++i)
    {
        m_aPoint[i].x = m_aPoint[i].y = m_aPoint[i].z = 0.0f;
        m_afDistance[i] = 0.0f;
        m_abFree[i] = 1;
    }
}

struct KyGenEntry820546AC
{
    unsigned char m_b04;
    unsigned char m_b05;
    KyGenEntry820546AC() : m_b04(0), m_b05(0) {}
    virtual ~KyGenEntry820546AC() {}
    void* operator new[](size_t nSize) throw() { return sub_82185520(nSize); }
};

// retail 82A32830 (vtable 820548B4 slot 1) - PROVISIONAL name: CGraphGenData: allocates its arrays.
extern "C" bool CGraphGenData_Slot1_82A32830(char* p)
{
    *(KyGenCell820548C8**)(p + 8) = new KyGenCell820548C8[*(unsigned int*)(p + 0xC)];
    if (!*(KyGenCell820548C8**)(p + 8))
        return false;
    *(KyGenEntry820546AC**)(p + 0x10) = new KyGenEntry820546AC[*(unsigned int*)(p + 0x14)];
    return *(KyGenEntry820546AC**)(p + 0x10) != 0;
}

extern "C" int g_nKyFindData82D23EF0; // retail 82D23EF0 (element read by the sort comparators)

typedef int (*tKyCompare)(const void*, const void*);

// retail 82A23898 (vtable 82054358 slot 3) - PROVISIONAL name: CFindNearestData: builds the three sorted index tables.
extern "C" int CFindNearestData_Slot3_82A23898(char* p)
{
    (*(void (**)(void*))(*(char**)p + 0x14))(p);
    int n = *(int*)(*(char**)(p + 4) + 0x14);
    *(int*)(p + 8) = n;
    *(int**)(p + 0xC) = (int*)sub_82185520((unsigned)(n * 3) > 0x3FFFFFFF ? 0xFFFFFFFF : n * 12);
    *(int**)(p + 0x10) = (int*)sub_82185520((unsigned)(*(int*)(p + 8) * 3) > 0x3FFFFFFF ? 0xFFFFFFFF : *(int*)(p + 8) * 12);
    *(int**)(p + 0x14) = (int*)sub_82185520((unsigned)*(int*)(p + 8) > 0x3FFFFFFF ? 0xFFFFFFFF : *(int*)(p + 8) * 4);
    int i;
    for (i = 0; i < *(int*)(p + 8); ++i)
    {
        (*(int**)(p + 0xC))[i] = i;
        (*(int**)(p + 0xC))[*(int*)(p + 8) + i] = i;
        (*(int**)(p + 0xC))[*(int*)(p + 8) * 2 + i] = i;
    }
    g_nKyFindData82D23EF0 = *(int*)(p + 4);
    qsort(*(int**)(p + 0xC), *(int*)(p + 8), 4, (tKyCompare)0x82A236D0);
    qsort(*(int**)(p + 0xC) + *(int*)(p + 8), *(int*)(p + 8), 4, (tKyCompare)0x82A23768);
    qsort(*(int**)(p + 0xC) + *(int*)(p + 8) * 2, *(int*)(p + 8), 4, (tKyCompare)0x82A23800);
    int k = 0;
    for (int nOffset = 0; nOffset < 0x63; nOffset += 0x21, ++k)
    {
        for (i = 0; i < *(int*)(p + 8); ++i)
        {
            int j;
            for (j = 0; j < *(int*)(p + 8); ++j)
            {
                if ((*(int**)(p + 0xC))[*(int*)(p + 8) * k + i] == j)
                {
                    (*(int**)(p + 0x10))[*(int*)(p + 8) * k + j] = i;
                    break;
                }
            }
            if (*(void (**)(int))(p + 0x18))
            {
                int nCount = *(int*)(p + 8);
                (*(void (**)(int))(p + 0x18))((nCount * i + j) * 0x21 / (nCount * nCount) + nOffset);
            }
        }
    }
    return 1;
}

extern "C" void (*g_pKynapseFree)(void* p); // retail 82BA2BFC
extern void sub_82A25C70(void* pVisitor, void* pData); // todo callee (retail 82A25C70)

struct KyAccessWaysVisitor820547D4
{
    unsigned m_nVtbl;
    unsigned m_nUnknown04;
    void*    m_pOwner;
};

// PROVISIONAL name: CAccessWaysData vtable slot 3 (per 820547C0): builds the index tables.
extern "C" int CAccessWaysData_Slot3_82A30E18(char* p)
{
    char* pData = *(char**)(p + 4);
    unsigned nCount = *(unsigned*)(pData + 0x14);
    if (!nCount || !*(void**)(pData + 0x30))
        return 0;
    *(short*)(p + 0x10) = (short)nCount;
    int n = *(short*)(p + 0x10);
    *(void**)(p + 0xC) = sub_82185520((unsigned)n > 0x7FFFFFFF ? 0xFFFFFFFF : n * 2);
    memset(*(void**)(p + 0xC), 0, *(short*)(p + 0x10) * 2);
    n = *(short*)(p + 0x10);
    *(void**)(p + 8) = sub_82185520((unsigned)n > 0x3FFFFFFF ? 0xFFFFFFFF : n * 4);
    memset(*(void**)(p + 8), 0, *(short*)(p + 0x10) * 4);
    KyAccessWaysVisitor820547D4 visitor;
    visitor.m_pOwner = p;
    visitor.m_nVtbl = 0x820547D4;
    sub_82A25C70(&visitor, *(void**)(p + 4));
    return 1;
}

extern void sub_82A25D20(void* pVisitor, void* pData); // todo callee (retail 82A25D20)
extern void sub_82A30B20(void* pVisitor); // todo callee (retail 82A30B20)

struct KyAccessWaysBuilder820547E8
{
    unsigned m_nVtbl;
    float    m_afPos[3];
    void*    m_pOwner;
    int      m_nUnknown14;
    void*    m_pData;
    short    m_nCount;
};

// PROVISIONAL name: CAccessWaysData vtable slot 8 (per 820547C0): builds one node's access way list.
extern "C" int CAccessWaysData_Slot8_82A30C58(char* p, const int* pNode)
{
    KyAccessWaysBuilder820547E8 builder;
    builder.m_nVtbl = 0x820547E8;
    builder.m_afPos[0] = ((const float*)pNode)[1];
    builder.m_afPos[1] = ((const float*)pNode)[2];
    builder.m_afPos[2] = ((const float*)pNode)[3];
    builder.m_nUnknown14 = 0;
    builder.m_pData = 0;
    builder.m_nCount = 0;
    builder.m_pOwner = *(void**)(p + 8);
    sub_82A25C70(&builder, *(void**)(p + 4));
    sub_82A25D20(&builder, *(void**)(p + 4));
    int nCount = builder.m_nCount;
    (*(short**)(*(char**)(p + 8) + 0xC))[*pNode] = builder.m_nCount;
    void* pList = sub_82185520((unsigned)nCount > 0x7FFFFFFF ? 0xFFFFFFFF : nCount * 2);
    (*(void***)(*(char**)(p + 8) + 8))[*pNode] = pList;
    memcpy((*(void***)(*(char**)(p + 8) + 8))[*pNode], builder.m_pData, nCount * 2);
    void (*pfnProgress)(unsigned) = *(void (**)(unsigned))(*(char**)(p + 8) + 0x14);
    if (pfnProgress)
        pfnProgress((unsigned)(*pNode * 100) / *(unsigned*)(*(char**)(p + 4) + 0x14));
    sub_82A30B20(&builder);
    return 1;
}

// PROVISIONAL name: CAstarData vtable slot 4 (per 82054828): writes the byte-swapped table to a file.
extern "C" int CAstarData_Slot4_82A314A8(char* p, const void* pFileName)
{
    if (*(int*)(p + 8) <= 0 || !*(void**)(p + 0xC))
        return 0;
    void* pFile = g_KyCallbacks82BA2C08.m_pfnOpen(pFileName, "wb");
    if (!pFile)
        return 0;
    unsigned nVersion = 0x01000000;
    if (g_KyCallbacks82BA2C08.m_pfnWrite((const void*)0x82054810, 1, 0x12, pFile) != 0x12)
        return 0;
    if (g_KyCallbacks82BA2C08.m_pfnWrite(&nVersion, 4, 1, pFile) != 1)
        return 0;
    unsigned* pRow = 0;
    int nCount = *(int*)(p + 8);
    if (nCount > 0)
        pRow = (unsigned*)sub_82185520((unsigned)nCount > 0x3FFFFFFF ? 0xFFFFFFFF : nCount * 4);
    for (int i = 0; i < *(int*)(p + 8); ++i)
    {
        for (int j = 0; j < *(int*)(p + 8); ++j)
        {
            unsigned v = (*(unsigned***)(p + 0xC))[i][j];
            pRow[j] = (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
        }
        g_KyCallbacks82BA2C08.m_pfnWrite(pRow, 4, *(int*)(p + 8), pFile);
    }
    if (pRow)
        g_pKynapseFree(pRow);
    g_KyCallbacks82BA2C08.m_pfnClose(pFile);
    return 1;
}

extern "C" int g_nKynapseIterIndex_82D21C94; // retail 82D21C94 PROVISIONAL name: index of the entry being processed

// retail 82A1AEC8 (vtable 82053E40 slot 4): virtual 3 on every entry of the lists at +0xC (count +0x10) and +4 (count +8).
extern "C" void sub_82A1AEC8(void* pThis)
{
    typedef void (*tSlot)(void*);
    char* p = (char*)pThis;
    for (int i = 0; i < *(int*)(p + 0x10); ++i)
    {
        void* pObj = (*(void***)(p + 0xC))[i];
        (*reinterpret_cast<tSlot**>(pObj))[0xC / 4](pObj);
    }
    for (int j = 0; j < *(int*)(p + 8); ++j)
    {
        void* pObj = (*(void***)(p + 4))[j];
        (*reinterpret_cast<tSlot**>(pObj))[0xC / 4](pObj);
    }
}

// retail 82A1AF60 (vtable 82053E40 slot 5): virtual 5 on the +0xC entries, then virtual 7 on the +4 entries, with the index
// kept in the global at 82D21C94.
extern "C" void sub_82A1AF60(void* pThis)
{
    typedef void (*tSlot)(void*);
    char* p = (char*)pThis;
    for (g_nKynapseIterIndex_82D21C94 = 0; g_nKynapseIterIndex_82D21C94 < *(int*)(p + 0x10); ++g_nKynapseIterIndex_82D21C94)
    {
        void* pObj = (*(void***)(p + 0xC))[g_nKynapseIterIndex_82D21C94];
        (*reinterpret_cast<tSlot**>(pObj))[0x14 / 4](pObj);
    }
    for (g_nKynapseIterIndex_82D21C94 = 0; g_nKynapseIterIndex_82D21C94 < *(int*)(p + 8); ++g_nKynapseIterIndex_82D21C94)
    {
        void* pObj = (*(void***)(p + 4))[g_nKynapseIterIndex_82D21C94];
        (*reinterpret_cast<tSlot**>(pObj))[0x1C / 4](pObj);
    }
}

extern unsigned int sub_82186A98(void* pVertex); // callee (retail 82186A98): element count
extern int* sub_82186C88(void* pVertex, unsigned int nIndex); // callee (retail 82186C88)
extern void* sub_82A32A38(void* pData, int nIndex); // todo callee (retail 82A32A38)
extern void* sub_82A32B70(void* pData, int nIndex); // todo callee (retail 82A32B70)

typedef void (*KyDrawPoint82A31F28)(const void* pPos, int r, int g, int b);
typedef void (*KyDrawLine82A31F28)(const void* pFrom, const void* pTo, int r, int g, int b);

// PROVISIONAL name: vtable 82054850 slot 16: debug-draws a vertex and its links.
extern "C" int Kynapse_Slot16_82A31F28(char* pThis, int* pVertex)
{
    unsigned char bFlag = *((unsigned char*)sub_82A32A38(*(void**)(pThis + 4), pVertex[0]) + 4);
    KyDrawPoint82A31F28 pfnPoint = *(KyDrawPoint82A31F28*)((char*)&g_KyCallbacks82BA2C08 + 0x4C);
    if (pfnPoint)
    {
        if (bFlag)
            pfnPoint(pVertex + 1, 0xFF, 0, 0);
        else
            pfnPoint(pVertex + 1, 0, 0, 0xFF);
    }
    int nCount = sub_82186A98(pVertex);
    for (int i = 0; i < nCount; ++i)
    {
        unsigned char nType = *((unsigned char*)sub_82A32B70(*(void**)(pThis + 4), *sub_82186C88(pVertex, i)) + 5);
        int r = nType == 1 ? 0xFF : 0;
        int b = nType == 1 ? 0 : 0xFF;
        int* pLink = sub_82186C88(pVertex, i);
        KyDrawLine82A31F28 pfnLine = *(KyDrawLine82A31F28*)((char*)&g_KyCallbacks82BA2C08 + 0x48);
        if (pfnLine)
        {
            const char* pGraph = (const char*)pLink[1];
            int nVertex = (*(const int**)(pGraph + 0x3C))[pLink[0]];
            pfnLine(*(const char**)(pGraph + 0x18) + nVertex * 0x14 + 4, pVertex + 1, r, 0, b);
        }
    }
    return 1;
}

extern int sub_82A286C8(void* pThis, const void* pFrom, const void* pTo); // todo callee (retail 82A286C8)

static void KyDrawGraphLink82A31D88(const int* pLink, int r, int g, int b)
{
    KyDrawLine82A31F28 pfnLine = *(KyDrawLine82A31F28*)((char*)&g_KyCallbacks82BA2C08 + 0x48);
    if (pfnLine)
    {
        const char* pGraph = (const char*)pLink[1];
        const char* pVertices = *(const char**)(pGraph + 0x18);
        int nTo = (*(const int**)(pGraph + 0x3C))[pLink[0]];
        int nFrom = (*(const int**)(pGraph + 0x38))[pLink[0]];
        pfnLine(pVertices + nFrom * 0x14 + 4, pVertices + nTo * 0x14 + 4, r, g, b);
    }
}

// PROVISIONAL name: vtable 82054850 slot 12: debug-draws a graph link coloured by its type.
extern "C" int Kynapse_Slot12_82A31D88(char* pThis, int* pLink)
{
    if (*((unsigned char*)sub_82A32B70(*(void**)(pThis + 4), pLink[0]) + 5) == 1)
    {
        KyDrawGraphLink82A31D88(pLink, 0xFF, 0, 0);
    }
    else if (*((unsigned char*)sub_82A32B70(*(void**)(pThis + 4), pLink[0]) + 4) == 1)
    {
        const char* pGraph = (const char*)pLink[1];
        const char* pVertices = *(const char**)(pGraph + 0x18);
        int bResult = sub_82A286C8(*(void**)(pThis + 8),
            pVertices + (*(const int**)(pGraph + 0x3C))[pLink[0]] * 0x14,
            pVertices + (*(const int**)(pGraph + 0x38))[pLink[0]] * 0x14);
        KyDrawGraphLink82A31D88(pLink, 0xFF, bResult ? 0 : 0xC8, 0);
    }
    else
    {
        KyDrawGraphLink82A31D88(pLink, 0, 0, 0xFF);
    }
    return 1;
}

extern "C" void sub_82A26818(void* pThis); // retail 82A26818 (base destructor body)
extern int Glob_82D28450;                  // retail 82D28450

// retail 82A37FE0 (PROVISIONAL name): CSeedPathObject destructor body (vtable 82054C30): releases the array at +0x188.
void CSeedPathObject_DtorBody_82A37FE0(char* pThis)
{
    *(unsigned*)pThis = 0x82054C30;
    Glob_82D28450 = 0;
    int* pArray = *(int**)(pThis + 0x188);
    if (pArray && pArray)
    {
        if (pArray[-1])
            (*(void (***)(void*, int))pArray)[0](pArray, 3);
        else
            operator delete[](pArray - 1);
        *(int**)(pThis + 0x188) = 0;
    }
    sub_82A26818(pThis);
}

extern "C" void sub_82A1E968(void* pThis, void* pParent);       // retail 82A1E968 (agent base constructor body)
extern "C" char* sub_82A21240();                                // retail 82A21240
extern "C" void sub_82A1A1B0(void* pKernel, void (*pfn)(), int nArg); // retail 82A1A1B0
extern "C" void sub_82A1A1C0(void* pKernel, void (*pfn)(), int nArg); // retail 82A1A1C0
extern "C" void sub_82A32CD8();                                 // retail 82A32CD8
extern "C" void sub_82A32D80();                                 // retail 82A32D80
extern char* Glob_82D1FF2C;                                     // retail 82D1FF2C (Kynapse kernel instance)
extern unsigned Glob_82D28310;                                  // retail 82D28310
extern void** Glob_82D28308;                                    // retail 82D28308
extern char** Glob_82D2830C;                                    // retail 82D2830C
extern void* Glob_82D28318;                                     // retail 82D28318
extern void* Glob_82D2831C;                                     // retail 82D2831C

// retail 82A341F8 (PROVISIONAL layout: offsets from the constructor only)
CGraphGeneratorAgent::CGraphGeneratorAgent(void* pParam)
{
    char* p = (char*)this;
    sub_82A1E968(this, pParam);
    *(unsigned*)p = 0x820548E0;
    static const int s_anZero[] = { 0x10, 0x14, 0x18, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0xDC, 0xE0,
        0xE4, 0xEC, 0xF0, 0xF4, 0xF8, 0xFC, 0x100 };
    for (int k = 0; k < sizeof(s_anZero) / sizeof(s_anZero[0]); k++)
        *(float*)(p + s_anZero[k]) = 0.0f;
    *(int*)(p + 0x70) = 0;
    if (Glob_82D28310 == 0)
    {
        unsigned n = *(unsigned*)(sub_82A21240() + 0x400);
        Glob_82D28310 = n;
        if (n != 0)
        {
            Glob_82D28308 = (void**)sub_82185520(n > 0x3FFFFFFFu ? (unsigned)-1 : n << 2);
            n = Glob_82D28310;
            Glob_82D2830C = (char**)sub_82185520(n > 0x3FFFFFFFu ? (unsigned)-1 : n << 2);
            for (unsigned i = 0; i < Glob_82D28310; i++)
            {
                Glob_82D28308[i] = 0;
                char* pBuf = (char*)sub_82185520(0x400);
                Glob_82D2830C[i] = pBuf;
                Glob_82D2830C[i][0] = 0;
            }
        }
    }
    if (Glob_82D28318 == 0)
    {
        unsigned n = *(unsigned*)(Glob_82D1FF2C + 0x10);
        Glob_82D28318 = sub_82185520(n > 0x3FFFFFFFu ? (unsigned)-1 : n << 2);
        memset(Glob_82D28318, 0, *(unsigned*)(Glob_82D1FF2C + 0x10) << 2);
        Glob_82D2831C = sub_82185520(*(unsigned*)(Glob_82D1FF2C + 0x10));
        memset(Glob_82D2831C, 0, *(unsigned*)(Glob_82D1FF2C + 0x10));
        sub_82A1A1B0(Glob_82D1FF2C, sub_82A32CD8, 0);
        sub_82A1A1C0(Glob_82D1FF2C, sub_82A32D80, 0);
    }
}

struct KyDeletable_82A330A0 { virtual void* Destroy(int nFlag) = 0; };
extern int Glob_82D28314;                                       // retail 82D28314
extern "C" void sub_82A1A700(int nHandle);                      // retail 82A1A700
extern "C" void sub_82A1A1B8(void* pKernel, void (*pfn)(), int nArg); // retail 82A1A1B8
extern "C" void sub_82A1A1C8(void* pKernel, void (*pfn)(), int nArg); // retail 82A1A1C8
extern "C" void sub_82A1E988(void* pThis);                      // retail 82A1E988 (agent base destructor body)

// retail 82A330A0 (PROVISIONAL name): CGraphGeneratorAgent destructor body; releases the generator globals.
extern "C" void CGraphGeneratorAgent_DtorBody_82A330A0(char* p)
{
    *(unsigned*)p = 0x820548E0;
    if (g_nKyGenState82D28320 == 1)
    {
        if (*(int*)(p + 0x34) != -1)
            *(int*)((char*)sub_82A32A38((void*)g_nKy82D28304, *(int*)(p + 0x34)) + 8) = -1;
    }
    else if (g_nKyGenState82D28320 == 3)
    {
        if (*(int*)(p + 0x38) != -1)
            *((char*)sub_82A32B70((void*)g_nKy82D28304, *(int*)(p + 0x38)) + 4) = 0;
    }
    if (Glob_82D28314 == 0)
    {
        if (g_nKy82D28300)
        {
            ((KyDeletable_82A330A0*)g_nKy82D28300)->Destroy(1);
            g_nKy82D28300 = 0;
        }
        if (g_nKy82D28304)
        {
            ((KyDeletable_82A330A0*)g_nKy82D28304)->Destroy(1);
            g_nKy82D28304 = 0;
        }
        if (Glob_82D28308)
        {
            for (unsigned i = 0; i < Glob_82D28310; i++)
            {
                while (Glob_82D28308[i])
                {
                    ((KyDeletable_82A330A0*)Glob_82D28308[i])->Destroy(1);
                    Glob_82D28308[i] = 0;
                }
                g_pKynapseFree(Glob_82D2830C[i]);
            }
            g_pKynapseFree(Glob_82D28308);
            g_pKynapseFree(Glob_82D2830C);
            Glob_82D2830C = 0;
            Glob_82D28308 = 0;
            Glob_82D28310 = 0;
        }
        if (Glob_82D28450)
            sub_82A1A700(Glob_82D28450);
        if (Glob_82D28318)
        {
            g_pKynapseFree(Glob_82D28318);
            Glob_82D28318 = 0;
        }
        if (Glob_82D2831C)
        {
            g_pKynapseFree(Glob_82D2831C);
            Glob_82D2831C = 0;
            sub_82A1A1B8(Glob_82D1FF2C, sub_82A32CD8, 0);
            sub_82A1A1C8(Glob_82D1FF2C, sub_82A32D80, 0);
        }
        *(char*)0x82D27F00 = 0;
        *(char*)0x82D27B00 = 0;
        *(char*)0x82D27700 = 0;
        g_bKyGenDirty82BA2E04 = 1;
        g_nKyGenState82D28320 = 0;
    }
    sub_82A1E988(p);
}

extern "C" void sub_82A16FE8(void* pList, void* pThis);                  // retail 82A16FE8
extern "C" void sub_82A179A8(void* pOut, void* pList, void* pThis);      // retail 82A179A8

// retail 82A19498: cGraphSeed vtable 82054C30 slot 6 (PROVISIONAL name): closes the child and unregisters.
extern "C" void CSeedPathObject_Slot6_82A19498(char* p)
{
    void* pChild = *(void**)(p + 0x18);
    if (pChild)
        (*(void (**)(void*))(*(char**)pChild + 0x1C))(pChild);
    if (*(void**)(p + 0x60))
        sub_82A16FE8(*(void**)(p + 0x60), p);
}

// retail 82A194F8: vtable 82054C30 slot 7 (PROVISIONAL name): opens the child and registers.
extern "C" void CSeedPathObject_Slot7_82A194F8(char* p)
{
    void* pChild = *(void**)(p + 0x18);
    if (pChild)
        (*(void (**)(void*))(*(char**)pChild + 0x20))(pChild);
    if (*(void**)(p + 0x60))
    {
        char acOut[0x20];
        sub_82A179A8(acOut, *(void**)(p + 0x60), p);
    }
}

// retail 82A268A0: vtable 82054C30 slot 3 (PROVISIONAL name): resets the best-distance state.
extern "C" void CSeedPathObject_Slot3_82A268A0(char* p)
{
    *(unsigned*)(p + 0x7C) = 0x7F7FC99E;
    *(int*)(p + 0x80) = 0;
}

extern unsigned char sub_82A20260(void* pRegistry, int nId); // retail 82A20260

// retail 82A269B0: vtable 82054C30 slot 19 (PROVISIONAL name): drops every entry keyed by nId.
extern "C" void CSeedPathObject_Slot19_82A269B0(char* p, int nId)
{
    if (*(unsigned*)(p + 0x70))
    {
        (*(void (**)(char*, int))(*(char**)p + 0x54))(p, nId);
        unsigned i = 0;
        while (i < *(unsigned*)(p + 0x70))
        {
            char* pEntry = *(char**)(p + 0x6C) + i * 0x10;
            if (*(int*)(pEntry + 4) == nId)
                (*(void (**)(char*, int, int))(*(char**)p + 0x48))(p, nId, *(int*)(pEntry + 8));
            else
                ++i;
        }
    }
}

// retail 82A268B8: vtable 82054C30 slot 20 (PROVISIONAL name): releases all entries.
extern "C" void CSeedPathObject_Slot20_82A268B8(char* p)
{
    if (*(unsigned*)(p + 0x70))
    {
        char* pRegistry = (char*)sub_82A15580(Glob_82D1FF2C, (void*)0x82D23DA0);
        if (pRegistry)
        {
            for (unsigned i = 0; i < *(unsigned*)(pRegistry + 8); ++i)
            {
                int nId = *(int*)((*(char***)(pRegistry + 4))[i] + 0x84);
                if (sub_82A20260(pRegistry, nId) && *(unsigned char*)((*(char***)(pRegistry + 4))[i] + 0x88))
                    (*(void (**)(char*, int))(*(char**)p + 0x54))(p, nId);
            }
            while (*(unsigned*)(p + 0x70))
            {
                char* pEntry = *(char**)(p + 0x6C);
                if (!sub_82A20260(pRegistry, *(int*)(pEntry + 4)))
                    break;
                (*(void (**)(char*, int, int))(*(char**)p + 0x48))(p, *(int*)(pEntry + 4), *(int*)(pEntry + 8));
            }
        }
    }
}

extern "C" float g_fKynapseNow; // retail 82D1FF14
extern int Linear_82A30230(int p0, int p1, int p2); // retail 82A30230

// retail 82A26BB8 (PROVISIONAL name; vtable 82054C30 slot 13): forwards a changed value (or the first of a new tick) to the object at +0x74.
void CGraph_Slot13_82A26BB8(char* pThis, int nValue)
{
    int nObject = *(int*)(pThis + 0x74);
    if (nObject != 0)
    {
        float fNow = g_fKynapseNow;
        if (*(unsigned*)(pThis + 0x80) != (unsigned)nValue || *(float*)(pThis + 0x7C) != fNow)
        {
            Linear_82A30230(nObject, (int)pThis, nValue);
            *(float*)(pThis + 0x7C) = fNow;
            *(int*)(pThis + 0x80) = nValue;
        }
    }
}

// retail 82A230D0 (PROVISIONAL name): CFindNearestData constructor (vtable 82054358).
void* CFindNearestData_Ctor_82A230D0(char* p, char* pOwner)
{
    *(char**)(p + 4) = pOwner;
    *(unsigned*)p = 0x82054358;
    *(int*)(p + 8) = pOwner ? *(int*)(pOwner + 0x14) : 0;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(int*)(p + 0x18) = 0;
    *(unsigned char*)(p + 0x1C) = 0;
    return p;
}

// retail 82A38130 (CSeedPathObject slot 14) - PROVISIONAL name
extern "C" char* CSeedPathObject_Slot14_82A38130(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x184);
    return *(char**)(pOwner + 0x14) + *(int*)(pOwner + 0x30);
}
