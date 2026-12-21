// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Agents.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

// Constructor 82A05390 (not decompiled yet).
class CWanderAgent
{
public:
    CWanderAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CWanderAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x98];
};

// retail 82A056D8
CWanderAgent* CWanderAgent::Create(void* pParam)
{
    return new CWanderAgent(pParam);
}

// Constructor 82A08808 (not decompiled yet).
class CPathWayAgent
{
public:
    CPathWayAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CPathWayAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x64];
};

// retail 82A09408
CPathWayAgent* CPathWayAgent::Create(void* pParam)
{
    return new CPathWayAgent(pParam);
}

// Constructor 82A0A908 (not decompiled yet).
class CGotoAgent
{
public:
    CGotoAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CGotoAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x24];
};

// retail 82A0AC88
CGotoAgent* CGotoAgent::Create(void* pParam)
{
    return new CGotoAgent(pParam);
}

// Constructor 82A0B078 (not decompiled yet).
class CFollowAgent
{
public:
    CFollowAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFollowAgent* Create(void* pParam);

    unsigned char m_Unknown00[0xB8];
};

// retail 82A0BB48
CFollowAgent* CFollowAgent::Create(void* pParam)
{
    return new CFollowAgent(pParam);
}

// Constructor 82A0BDE0 (not decompiled yet).
class CFleeAgent
{
public:
    CFleeAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CFleeAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x9C];
};

// retail 82A0C248
CFleeAgent* CFleeAgent::Create(void* pParam)
{
    return new CFleeAgent(pParam);
}

// Constructor 82A098B8 (not decompiled yet).
class CHideAgent
{
public:
    CHideAgent(void* pParam);
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CHideAgent* Create(void* pParam);

    unsigned char m_Unknown00[0x78];
};

// retail 82A09D90
CHideAgent* CHideAgent::Create(void* pParam)
{
    return new CHideAgent(pParam);
}
