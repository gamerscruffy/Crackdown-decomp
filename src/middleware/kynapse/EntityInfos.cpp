// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Entity information providers.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

// Base of the CNearest*EntityInfo classes; PROVISIONAL name; constructor 82A476F8 (not decompiled yet), size 0x78 as far as known.
class CNearestEntityInfoBase
{
public:
    CNearestEntityInfoBase(void* pA, void* pB, void* pC);
    virtual void Unknown00();

    unsigned char m_Unknown04[0x78 - 4];
};

class CNearestReachableVertexEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestReachableVertexEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestReachableVertexEntityInfo* Create(void* pA, void* pB, void* pC);

};

// retail 82A47008
CNearestReachableVertexEntityInfo* CNearestReachableVertexEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestReachableVertexEntityInfo(pA, pB, pC);
}

class CNearestSeenEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestSeenEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestSeenEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A479B8
CNearestSeenEntityEntityInfo* CNearestSeenEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestSeenEntityEntityInfo(pA, pB, pC);
}

class CNearestVisibleEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestVisibleEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestVisibleEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A48008
CNearestVisibleEntityEntityInfo* CNearestVisibleEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestVisibleEntityEntityInfo(pA, pB, pC);
}

class CNearestEnemyEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestEnemyEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown88 = 15;
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown80 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestEnemyEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    unsigned char m_Unknown84[4];
    int m_nUnknown88;
};

// retail 82A48970
CNearestEnemyEntityInfo* CNearestEnemyEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestEnemyEntityInfo(pA, pB, pC);
}

class CNearestEntityEntityInfo : public CNearestEntityInfoBase
{
public:
    CNearestEntityEntityInfo(void* pA, void* pB, void* pC) : CNearestEntityInfoBase(pA, pB, pC)
    {
        m_nUnknown78 = 0;
        m_nUnknown7C = 0;
        m_nUnknown84 = 15;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestEntityEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknown78;
    int m_nUnknown7C;
    int m_nUnknown80;
    int m_nUnknown84;
};

// retail 82A48700
CNearestEntityEntityInfo* CNearestEntityEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestEntityEntityInfo(pA, pB, pC);
}

// Constructor 82A482D8 (not decompiled yet).
class CNearestVisibleEnemyEntityInfo
{
public:
    CNearestVisibleEnemyEntityInfo(void* pA, void* pB, void* pC);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestVisibleEnemyEntityInfo* Create(void* pA, void* pB, void* pC);

    unsigned char m_Unknown00[0x90];
};

// retail 82A483A8
CNearestVisibleEnemyEntityInfo* CNearestVisibleEnemyEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestVisibleEnemyEntityInfo(pA, pB, pC);
}

// Base of CSightEntityInfo; PROVISIONAL name; constructor 82185AD0 (not decompiled yet), size 0xD8 as far as known.
class CSightEntityInfoBase
{
public:
    CSightEntityInfoBase(void* pA, void* pB, void* pC);
    virtual void Unknown00();

    unsigned char m_Unknown04[0xD8 - 4];
};

class CSightEntityInfo : public CSightEntityInfoBase
{
public:
    CSightEntityInfo(void* pA, void* pB, void* pC) : CSightEntityInfoBase(pA, pB, pC)
    {
        m_nUnknownD8 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CSightEntityInfo* Create(void* pA, void* pB, void* pC);

    int m_nUnknownD8;
};

// retail 82A48CD0
CSightEntityInfo* CSightEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CSightEntityInfo(pA, pB, pC);
}
