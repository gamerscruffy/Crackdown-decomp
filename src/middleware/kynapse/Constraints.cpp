// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Path constraints.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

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
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CConstraintShortestPath* Create();

    int m_nUnknown04;
};

// retail 82A24A28
CConstraintShortestPath* CConstraintShortestPath::Create()
{
    return new CConstraintShortestPath();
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
