// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Entity information providers.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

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
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CNearestReachableVertexEntityInfo* Create(void* pA, void* pB, void* pC);

};

// retail 82A47008
CNearestReachableVertexEntityInfo* CNearestReachableVertexEntityInfo::Create(void* pA, void* pB, void* pC)
{
    return new CNearestReachableVertexEntityInfo(pA, pB, pC);
}

// retail 82A46FF8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A53C) the Kynapse property lookups use
const void* CNearestReachableVertexEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A53C;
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
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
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

// retail 82A479A8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A650) the Kynapse property lookups use
const void* CNearestSeenEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A650;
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
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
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

// retail 82A47FF8 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2A878) the Kynapse property lookups use
const void* CNearestVisibleEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2A878;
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
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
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

// retail 82A48960 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2ABB4) the Kynapse property lookups use
const void* CNearestEnemyEntityInfo::GetClassKey()
{
    return (const void*)0x82D2ABB4;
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
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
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

// retail 82A486F0 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D2AAA0) the Kynapse property lookups use
const void* CNearestEntityEntityInfo::GetClassKey()
{
    return (const void*)0x82D2AAA0;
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

// retail 82A468F8 (PROVISIONAL name): returns the class key (retail 82D2A428) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CDistanceEntityInfo_GetClassKey_82A468F8()
{
    return (const void*)0x82D2A428;
}

// retail 82A47D98 (PROVISIONAL name): returns the class key (retail 82D2A764) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CNearestSeenEnemyEntityInfo_GetClassKey_82A47D98()
{
    return (const void*)0x82D2A764;
}

// retail 82A48330 (PROVISIONAL name): returns the class key (retail 82D2A98C) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CNearestVisibleEnemyEntityInfo_GetClassKey_82A48330()
{
    return (const void*)0x82D2A98C;
}

// retail 82A48C68 (PROVISIONAL name): returns the class key (retail 82D2ACC8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSightEntityInfo_GetClassKey_82A48C68()
{
    return (const void*)0x82D2ACC8;
}

// ---- slot "resolve properties" functions of the CNearest*EntityInfo classes (PROVISIONAL names; free-function form, class layout not modelled
// here): run the base step, then look up the property objects of the entity at this+8 by class key into this+0x78 (and this+0x7C); the
// result is the base step's result, zeroed when a lookup fails ----
extern "C" int sub_82A16C48(int nObj, unsigned nKey); // todo callee (retail 82A16C48), as declared in Agents.cpp
extern int sub_82A1CD08(int);                         // retail 82A1CD08, as declared in LeafAccessors.cpp

// retail 82A47068 (vtable 8205547C): keys 82D2A428 and 82D2ACC8
int CNearestSeenEntityEntityInfo_Resolve_82A47068(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2ACC8);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A47DF0 (vtable 82055568 slot 1): keys 82D2A428 and 82D2A200
int CNearestVisibleEntityEntityInfo_Resolve_82A47DF0(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A200);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}

// retail 82A483F0 (vtable 82055620 slot 1): key 82D2A428 only
int CNearestEntityEntityInfo_Resolve_82A483F0(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    int nProp = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x78) = nProp;
    if (nProp == 0)
        nResult = 0;
    return nResult;
}

// retail 82A48770 (vtable 82055678 slot 1): keys 82D2A428 and 82D2A314
int CNearestEnemyEntityInfo_Resolve_82A48770(char* pThis)
{
    int nResult = sub_82A1CD08((int)pThis);
    *(int*)(pThis + 0x78) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A428);
    *(int*)(pThis + 0x7C) = sub_82A16C48(*(int*)(pThis + 8), 0x82D2A314);
    if (*(int*)(pThis + 0x78) == 0)
        nResult = 0;
    if (*(int*)(pThis + 0x7C) == 0)
        nResult = 0;
    return nResult;
}
