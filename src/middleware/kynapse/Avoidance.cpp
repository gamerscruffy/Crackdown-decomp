// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Traversals and dynamic avoidance.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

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

// Constructor 82A04E58 (not decompiled yet).
class CHidingTraversal
{
public:
    CHidingTraversal();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CHidingTraversal* Create();

    unsigned char m_Unknown00[0x5C];
};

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
