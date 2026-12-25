// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Graph and A* data.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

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

extern "C" void sub_82A1AD58(void* pThis); // CGraphGeneratorBrainBase destructor body (retail 82A1AD58)

// retail 82A31CC8 scalar deleting destructor (PROVISIONAL free-function form; vtable 82054850 is the one CGraphGeneratorBrain::Create stores)
void* CGraphGeneratorBrain_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x82054850;
    sub_82A1AD58(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}
