// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Path constraints.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A24B30 (not decompiled yet).
class CConstraintPointToFleePath
{
public:
    CConstraintPointToFleePath();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintPointToFleePath* Create();

    unsigned char m_Unknown00[0x158];
};

// retail 82A25648
CConstraintPointToFleePath* CConstraintPointToFleePath::Create()
{
    return new CConstraintPointToFleePath();
}

// Constructor 82A24F80 (not decompiled yet).
class CConstraintStealthPath
{
public:
    CConstraintStealthPath();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintStealthPath* Create();

    unsigned char m_Unknown00[0x158];
};

// retail 82A25A30
CConstraintStealthPath* CConstraintStealthPath::Create()
{
    return new CConstraintStealthPath();
}

class CConstraintShortestPath
{
public:
    CConstraintShortestPath()
    {
        m_nUnknown04 = 0;
    }
    virtual void Unknown00(); // slot 0, not identified
    virtual void Unknown01(); // slot 1, not identified
    virtual const void* GetClassKey(); // slot 2
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintShortestPath* Create();

    int m_nUnknown04;
};

// retail 82A24A28
CConstraintShortestPath* CConstraintShortestPath::Create()
{
    return new CConstraintShortestPath();
}

// retail 82A24A18 (PROVISIONAL name): vtable slot 2, returns the class key (retail 82D24638) the Kynapse property lookups use
const void* CConstraintShortestPath::GetClassKey()
{
    return (const void*)0x82D24638;
}

// retail 82A24A70 (PROVISIONAL name, free-function form): vtable 8207CAF4 slot 2 of CConstraintShortestPath; the cost of a step is the straight-line distance between the two points.
extern "C" float sqrtf(float);
bool CConstraintShortestPath_StepCost_82A24A70(void* pThis, void* pUnused, const float* pFrom, const float* pTo, float* pCost)
{
    float fX = pTo[0] - pFrom[0];
    float fY = pTo[1] - pFrom[1];
    float fZ = pTo[2] - pFrom[2];
    *pCost = sqrtf(fX * fX + fY * fY + fZ * fZ);
    return true;
}

class CSphereConstraint
{
public:
    CSphereConstraint()
    {
        m_nUnknown04 = 0;
        for (int i = 0; i < 4; i++)
            m_fUnknown08[i] = 0.0f;
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CSphereConstraint* Create();

    int m_nUnknown04;
    float m_fUnknown08[4];
};

// retail 82A24C88
CSphereConstraint* CSphereConstraint::Create()
{
    return new CSphereConstraint();
}

// retail 82A249E0 (PROVISIONAL name): returns the class key (retail 82D24A88) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CSphereConstraint_GetClassKey_82A249E0()
{
    return (const void*)0x82D24A88;
}

// retail 82A24B20 (PROVISIONAL name): returns the class key (retail 82D24524) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintConeVisionStealthPath_GetClassKey_82A24B20()
{
    return (const void*)0x82D24524;
}

// retail 82A24BA0 (PROVISIONAL name): returns the class key (retail 82D24CB0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintPointToFleePath_GetClassKey_82A24BA0()
{
    return (const void*)0x82D24CB0;
}

// retail 82A25008 (PROVISIONAL name): returns the class key (retail 82D24860) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CConstraintStealthPath_GetClassKey_82A25008()
{
    return (const void*)0x82D24860;
}
