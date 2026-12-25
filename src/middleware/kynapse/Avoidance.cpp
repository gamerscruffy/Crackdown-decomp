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

extern "C" void sub_82A27E68(void* pThis); // todo callee: traversal base constructor (retail 82A27E68)
extern "C" void sub_82A04C18(); // todo callee: stored callback at +0x40 (retail 82A04C18)
extern "C" void sub_82A04D38(); // todo callee: stored callback at +0x44 (retail 82A04D38)
extern "C" void* g_CHidingTraversalVtbl[]; // retail vtable 820531C8 (slot 0 = 82A04BB0)

// Constructor 82A04E58.
class CHidingTraversal
{
public:
    CHidingTraversal();
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CHidingTraversal* Create();

    unsigned char m_Unknown00[0x5C];
};

// retail 82A04E58 (PROVISIONAL layout: offsets from the constructor only)
CHidingTraversal::CHidingTraversal()
{
    sub_82A27E68(this);
    *(void***)this = g_CHidingTraversalVtbl;
    *(float*)((char*)this + 0x54) = 10.0f;
    *(int*)((char*)this + 0x38) = -1;
    *(void**)((char*)this + 0x40) = (void*)sub_82A04C18;
    *(void**)((char*)this + 0x44) = (void*)sub_82A04D38;
    *(int*)((char*)this + 0x3C) = 0;
    *(int*)((char*)this + 0x48) = 0;
    *(int*)((char*)this + 0x4C) = 0;
    *(unsigned char*)((char*)this + 0x50) = 1;
}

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

// retail 82A3FD38: CGapManager destructor body (PROVISIONAL free-function form; symbol name kept so FreeDeletingDtor_82A3FE28 links).
// Deletes the object at +4 through its vtable slot 0 (deleting destructor, flag 1) and installs the base vtable 8207CAEC.
void Dtor_82A3FD38(void* pThis)
{
    int* p = (int*)pThis;
    *(unsigned*)pThis = 0x820551B4;
    if (p[1] != 0)
    {
        void* pObj = (void*)p[1];
        ((void* (*)(void*, int))(*(void***)pObj)[0])(pObj, 1);
        p[1] = 0;
    }
    *(unsigned*)pThis = 0x8207CAEC;
}
