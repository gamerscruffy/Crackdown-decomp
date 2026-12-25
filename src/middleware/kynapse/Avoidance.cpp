// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Traversals and dynamic avoidance.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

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

// retail 82A271C0: traversal root constructor body.
extern "C" void sub_82A271C0(void* pThis)
{
    char* p = (char*)pThis;
    *(void**)(p + 4) = 0;
    *(unsigned*)p = 0x82054588;
    *(int*)(p + 8) = -1;
    *(char*)(p + 0xC) = 0;
    *(int*)(p + 0x10) = -1;
}

// retail 82A27AE0: traversal base destructor body; releases the two owned buffers (+0x14 / +0x18) when the +0x30 flag says they are owned.
extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC
extern "C" void sub_82A27AE0(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x820545E0;
    if (*(void**)(p + 0x14) && *(unsigned char*)(p + 0x30) == 1)
        g_pKynapseFree(*(void**)(p + 0x14));
    if (*(void**)(p + 0x18) && *(unsigned char*)(p + 0x30) == 1)
        g_pKynapseFree(*(void**)(p + 0x18));
    *(unsigned*)p = 0x8207CAEC;
}

// retail 82A27E68: traversal base constructor body; runs the root constructor, sets the vtable and the default state (+0x34 = 3.4e38f).
extern "C" void sub_82A27E68(void* pThis)
{
    char* p = (char*)pThis;
    sub_82A271C0(pThis);
    *(unsigned*)p = 0x820545E0;
    *(float*)(p + 0x34) = 3.4e38f;
    *(int*)(p + 0x14) = 0;
    *(int*)(p + 0x18) = 0;
    *(int*)(p + 0x1C) = 0;
    *(int*)(p + 0x20) = 0;
    *(int*)(p + 0x24) = 0;
    *(int*)(p + 0x28) = -1;
    *(int*)(p + 0x2C) = 0;
    *(char*)(p + 0x30) = 1;
}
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

// retail 82A03C98 (PROVISIONAL name): returns the class key (retail 82D1CC24) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFleeingTraversal_GetClassKey_82A03C98()
{
    return (const void*)0x82D1CC24;
}

// retail 82A04488 (PROVISIONAL name): returns the class key (retail 82D1CD38) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CHidingTraversal_GetClassKey_82A04488()
{
    return (const void*)0x82D1CD38;
}

// retail 82A3E9F0 (PROVISIONAL name): returns the class key (retail 82D29DB0) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGapDynamicAvoidance_GetClassKey_82A3E9F0()
{
    return (const void*)0x82D29DB0;
}

// retail 82A3FDA0 (PROVISIONAL name): returns the class key (retail 82D29EC4) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CGapManager_GetClassKey_82A3FDA0()
{
    return (const void*)0x82D29EC4;
}

// retail 82A43440 (PROVISIONAL name): returns the class key (retail 82D29FD8) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CRepulsorDynamicAvoidance_GetClassKey_82A43440()
{
    return (const void*)0x82D29FD8;
}

// retail 82A44A08 (PROVISIONAL name): returns the class key (retail 82D2A0EC) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CPointLockManager_GetClassKey_82A44A08()
{
    return (const void*)0x82D2A0EC;
}
