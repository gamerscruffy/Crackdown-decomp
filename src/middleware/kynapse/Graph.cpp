// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Graph and A* data.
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
