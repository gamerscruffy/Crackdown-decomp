// z:\rtw\depts\prog\libraries\shared\fundamental\Memory.h
// Allocation descriptors (cMemoryAttributes_*), the per-block header and cMemoryBlock, which turns
// attributes into an allocation. Class/method names come from Burn's PDB (Fun_Runtime namespace);
// layouts are retail's, which differ from Burn and from the Apr 2007 build (see notes below).
#ifndef MEMORY_H
#define MEMORY_H

#include <xtl.h>

// ASSERT: Release/Test builds call the assert handler (2007 Release 82D10010) with
// (context, L"file", "file", line, L"Fundamental", L"ASSERT", 3, L"message") and execute
// __debugbreak() (twui r0,0x16) when it returns true. Retail (Final) compiles it out.
#ifndef ASSERT
#define ASSERT(expr) ((void)0)
#endif

// Memory category. Only part of the enum is confirmed: retail's MemoryPool() treats 20-23, 25, 27,
// 29 and 30 as physical, which matches Burn's GFX categories, so Burn's names are used up to 31.
// Values above that differ from Burn (retail's switch only covers 0..0x47).
enum eMemType
{
    eMem_Default = 0,
    eMem_Default_STL = 1,
    eMem_Default_New = 2,
    eMem_Game = 3,
    eMem_PhysicsInternal = 4,
    eMem_Physics = 5,
    eMem_Vehicle_Instance = 6,
    eMem_Character_Instance = 7,
    eMem_Prop_Instance = 8,
    eMem_Equipment_Instance = 9,
    eMem_Player_Instance = 10,
    eMem_AiPlayer_Instance = 11,
    eMem_VehicleController_Instance = 12,
    eMem_AIBehaviour_Instance = 13,
    eMem_Environment_Instance = 14,
    eMem_Misc_Instance = 15,
    eMem_RWS_Entity = 16,
    eMem_RWS_Mission_Entity = 17,
    eMem_Explosion_Manager = 18,
    eMem_Prototype = 19,
    eMem_Env_Shared_Textures = 20,
    eMem_Env_LOD1 = 21,
    eMem_Env_LOD3 = 22,
    eMem_Env_LOD4 = 23,
    eMem_Env_Col = 24,
    eMem_Regular_Vehicle_GFX = 25,
    eMem_Regular_Vehicle_Col = 26,
    eMem_Player_Character_GFX = 27,
    eMem_Star_Character_GFX = 28,
    eMem_Varying_Character_GFX = 29,
    eMem_Prop_GFX = 30,
    eMem_Prop_Col = 31,
    eMem_Max = 0x48
};

// What the XTL attributes report as their category (retail 82380430 returns 0x42).
#define eMem_XTL_Category ((eMemType)0x42)

// XTL allocation category (Burn's names). Retail keeps 20 entries: Burn's 0..18 unchanged, then one
// catch-all where Burn later inserted Avatar/NUI/XRN before eMemType_XTL_Other.
enum eMemType_XTL
{
    eMemType_XTL_D3D = 0,
    eMemType_XTL_D3DShaderCompiler = 1,
    eMemType_XTL_D3DX = 2,
    eMemType_XTL_XGraphics = 3,
    eMemType_XTL_XMV = 4,
    eMemType_XTL_XUI = 5,
    eMemType_XTL_XAudio = 6,
    eMemType_XTL_XACT = 7,
    eMemType_XTL_Voice_HighLevel = 8,
    eMemType_XTL_Voice_LowLevel = 9,
    eMemType_XTL_XOnline = 10,
    eMemType_XTL_Camera = 11,
    eMemType_XTL_USB = 12,
    eMemType_XTL_Async = 13,
    eMemType_XTL_Debug = 14,
    eMemType_XTL_Kernel = 15,
    eMemType_XTL_System = 16,
    eMemType_XTL_Middleware = 17,
    eMemType_XTL_Game = 18,  // also what Normal/Contiguous report (retail 825508C0)
    eMemType_XTL_Other = 19,
    eMemType_XTL_Max = 20    // retail cAllocationTypeSize keeps 20 XTL counters (Burn: 26)
};

namespace Fun_Runtime
{

enum eMemoryAttributeType
{
    eMemoryAttributeType_Normal = 0x53,     // 'S'
    eMemoryAttributeType_Contiguous = 0x74, // 't'
    eMemoryAttributeType_XTL = 0xC5
};

// How a block being freed was allocated (Burn). Retail's cMemoryBlock(void*, eMemCtorType) ignores it.
enum eMemCtorType
{
    eMemCtorType_None = 0,
    eMemCtorType_New = 1,
    eMemCtorType_ArrayNew = 2,
    eMemCtorType_Unknown = 3
};

enum eMemoryPool
{
    eMemoryPool_DougLea = 0,
    eMemoryPool_ContiguousPhysical = 1,
    eMemoryPool_High = 2,
    eMemoryPool_Count = 3
};

// Written in front of every user block. Retail packs it: Normal's m_MemType sits at +0x11.
// The header always occupies 0x18 bytes (HeaderSize), so the user pointer is aligned + 0x18.
#pragma pack(push, 1)
struct cMemoryHeader
{
    unsigned int m_AttributeType;       // +0x00 eMemoryAttributeType
    unsigned int m_nAlignmentIncrement; // +0x04 aligned - unaligned
    unsigned int m_nSize;               // +0x08 user size
};

struct cMemoryHeader_Normal : cMemoryHeader
{
    unsigned int m_nAlignment;          // +0x0c
    bool m_bZero;                       // +0x10
    unsigned int m_MemType;             // +0x11 (unaligned)
};

struct cMemoryHeader_Contiguous : cMemoryHeader
{
    unsigned int m_nAlignment;          // +0x0c
    unsigned int m_MemType;             // +0x10
    unsigned long m_Attributes;         // +0x14
};

struct cMemoryHeader_XTL : cMemoryHeader
{
    unsigned long m_Attributes;         // +0x0c XALLOC_ATTRIBUTES
};
#pragma pack(pop)

enum { kMemoryHeaderSize = 0x18 };

// Vtable order is Burn's and matches retail (8 slots).
class cMemoryAttributes
{
public:
    cMemoryAttributes(unsigned int nSize) : m_nSize(nSize) {}
    cMemoryAttributes() {} // only sets the vtable; cMemoryBlock(void*) fills the fields from the header

    virtual eMemoryAttributeType AttributeType() const = 0;
    virtual unsigned int Alignment() const = 0;
    virtual eMemoryPool MemoryPool() const = 0;
    virtual unsigned long ContiguousAttributes() const = 0;
    virtual bool Zero() const = 0;
    virtual eMemType MemoryType() const = 0;
    virtual eMemType_XTL XTLMemoryType() const;
    virtual void WriteHeader(cMemoryHeader* pHeader) const;

    unsigned int Size() const { return m_nSize; }

protected:
    unsigned int m_nSize; // +0x04
};

// Size 0x14 in retail (Burn/2007: 0x10 with a 16-bit alignment).
class cMemoryAttributes_Normal : public cMemoryAttributes
{
public:
    cMemoryAttributes_Normal(unsigned int nSize, unsigned int nAlignment, bool bZero, eMemType memType)
        : cMemoryAttributes(nSize), m_nAlignment(nAlignment), m_bZero(bZero), m_MemType(memType) {}
    cMemoryAttributes_Normal() {}

    virtual eMemoryAttributeType AttributeType() const;   // retail 82380260
    virtual unsigned int Alignment() const;               // retail 82694D90 (folded)
    virtual eMemoryPool MemoryPool() const;               // retail 823802D0
    virtual unsigned long ContiguousAttributes() const;   // retail 82426528 (folded)
    virtual bool Zero() const;                            // retail 821E0880 (folded)
    virtual eMemType MemoryType() const;                  // retail 82690BC0 (folded)
    virtual eMemType_XTL XTLMemoryType() const;           // retail 825508C0 (folded)
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380268

private:
    friend class cMemoryBlock;
    unsigned int m_nAlignment; // +0x08
    bool m_bZero;              // +0x0c
    eMemType m_MemType;        // +0x10
};

// Size 0x14.
class cMemoryAttributes_Contiguous : public cMemoryAttributes
{
public:
    cMemoryAttributes_Contiguous(unsigned int nSize, unsigned int nAlignment, eMemType memType, unsigned long attributes)
        : cMemoryAttributes(nSize), m_nAlignment(nAlignment), m_MemType(memType), m_Attributes(attributes) {}
    cMemoryAttributes_Contiguous() {}

    virtual eMemoryAttributeType AttributeType() const;   // retail 82380760
    virtual unsigned int Alignment() const;               // retail 82694D90 (folded)
    virtual eMemoryPool MemoryPool() const;               // retail 82A25DD0 (folded)
    virtual unsigned long ContiguousAttributes() const;   // retail 82690BC0 (folded)
    virtual bool Zero() const;                            // retail 827B76E8 (folded)
    virtual eMemType MemoryType() const;                  // retail 82690BB8 (folded)
    virtual eMemType_XTL XTLMemoryType() const;           // retail 825508C0 (folded)
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380768

private:
    friend class cMemoryBlock;
    unsigned int m_nAlignment;  // +0x08
    eMemType m_MemType;         // +0x0c
    unsigned long m_Attributes; // +0x10 XPhysicalAlloc protect flags
};

// Size 0x0c. Everything is decoded from the XALLOC_ATTRIBUTES dword.
class cMemoryAttributes_XTL : public cMemoryAttributes
{
public:
    cMemoryAttributes_XTL(unsigned int nSize, unsigned long attributes)
        : cMemoryAttributes(nSize), m_Attributes(attributes) {}
    cMemoryAttributes_XTL() {}

    virtual eMemoryAttributeType AttributeType() const;   // retail 82380428
    virtual unsigned int Alignment() const;               // retail 82380490
    virtual eMemoryPool MemoryPool() const;               // retail 823805B0
    virtual unsigned long ContiguousAttributes() const;   // retail 823805D0
    virtual bool Zero() const;                            // retail 82380750
    virtual eMemType MemoryType() const;                  // retail 82380430
    virtual eMemType_XTL XTLMemoryType() const;           // retail 82380630
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380438

private:
    friend class cMemoryBlock;
    unsigned long m_Attributes; // +0x08 XALLOC_ATTRIBUTES
};

// Size 0x3c in retail (Burn: 0x38). Holds all three attribute kinds side by side; m_AttributeType picks the live one.
class cMemoryBlock
{
public:
    explicit cMemoryBlock(const cMemoryAttributes_Normal& attrs)
        : m_AttributeType(eMemoryAttributeType_Normal), m_Attributes_Normal(attrs) {} // m_pMemoryAligned is left unset
    explicit cMemoryBlock(const cMemoryAttributes_Contiguous& attrs)
        : m_AttributeType(eMemoryAttributeType_Contiguous), m_Attributes_Contiguous(attrs) {}
    explicit cMemoryBlock(const cMemoryAttributes_XTL& attrs)
        : m_AttributeType(eMemoryAttributeType_XTL), m_Attributes_XTL(attrs) {}
    cMemoryBlock(void* pUser, eMemCtorType ctorType); // retail 82380BC0 (leaf, no .pdata)

    void Allocate();                       // retail 82380A78
    void AllocatePhysical();               // retail 823808C8
    void Deallocate();                     // retail 82380C78 (2516 callers: inlined delete)
    unsigned char* MemoryUser() const { return m_pMemoryAligned + kMemoryHeaderSize; }
    unsigned char* MemoryAligned() const { return m_pMemoryAligned; }
    unsigned char* MemoryUnaligned() const { return m_pMemoryAligned - Header().m_nAlignmentIncrement; }
    unsigned int SizeActual() const;       // retail 82380DB0
    const cMemoryAttributes& Attributes() const;

private:
    cMemoryHeader& Header() const { return *(cMemoryHeader*)m_pMemoryAligned; }

    unsigned char* m_pMemoryAligned;                     // +0x00
    eMemoryAttributeType m_AttributeType;                // +0x04
    cMemoryAttributes_Normal m_Attributes_Normal;        // +0x08
    cMemoryAttributes_Contiguous m_Attributes_Contiguous; // +0x1c
    cMemoryAttributes_XTL m_Attributes_XTL;              // +0x30
};

// Allocates through the pool the attributes pick. Inlined into operator new, cAllocator::allocate,
// FunMalloc and FunRealloc.
inline void* AllocateNormal(unsigned int nSize, unsigned int nAlignment, eMemType memType, bool bZero = false)
{
    cMemoryBlock block(cMemoryAttributes_Normal(nSize, nAlignment, bZero, memType));
    if (block.Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    return block.MemoryUser();
}

// C-style entry points (names/signatures from Burn's PDB). Callers pass __FILE__/__LINE__ even in
// Final; retail ignores pFile/nLine and, apart from FunFree, the ctor type.
void* FunMalloc(unsigned int nSize, unsigned int nAlignment, eMemType memType, bool bZero,
                eMemCtorType ctorType, const char* pFile, unsigned int nLine);               // retail 82380E50
void* FunMalloc_Contiguous(unsigned int nSize, unsigned int nAlignment, eMemType memType, unsigned long attributes,
                           eMemCtorType ctorType, const char* pFile, unsigned int nLine);    // retail 82380EE8
void* FunRealloc(void* p, unsigned int nSize, unsigned int nAlignment,
                 eMemCtorType ctorType, const char* pFile, unsigned int nLine);              // retail 82380F80
void FunFree(void* p, eMemCtorType ctorType, const char* pFile, unsigned int nLine);         // retail 82381170

// Critical-section wrapper (Burn: Fun_Runtime::Mutex, 0x1c). Burn also has a destructor; retail never
// destroys the memory manager's mutexes, so none is visible here.
class Mutex
{
public:
    Mutex() { InitializeCriticalSection(&m_Lock); } // RtlInitializeCriticalSection
    void Lock() { EnterCriticalSection(&m_Lock); }
    void Unlock() { LeaveCriticalSection(&m_Lock); }

private:
    CRITICAL_SECTION m_Lock; // +0x00
};

// One TLS slot per instance (Burn: cPerThread<T>, 4 bytes).
template <class T>
class cPerThread
{
public:
    cPerThread() : m_nTlsIndex(TlsAlloc()) {} // KeTlsAlloc

private:
    DWORD m_nTlsIndex; // +0x00
};

// Per-category memory counters and the Doug Lea heap locks (Burn: Fun_Runtime::cAllocationTypeSize).
// Retail size 0x940 (Burn 0xb68): 0x48 categories and 20 XTL categories instead of 89 and 26.
class cAllocationTypeSize
{
public:
    static cAllocationTypeSize& Instance(); // retail 823807D0

    // Burn's getters. Each reads one counter under its lock; the 0..eMem_Max range check is done by
    // the callers (it comes before the Instance() call in retail).
    unsigned __int64 Get(eMemType memType)
    {
        m_Lock.Lock();
        unsigned __int64 n = m_SizeMem[memType];
        m_Lock.Unlock();
        return n;
    }
    unsigned __int64 GetMax(eMemType memType)
    {
        m_Lock.Lock();
        unsigned __int64 n = m_SizeMaxMem[memType];
        m_Lock.Unlock();
        return n;
    }
    unsigned __int64 GetAverage(eMemType memType)
    {
        m_LockAverage.Lock();
        unsigned __int64 n = m_SizeAverageMem[memType];
        m_LockAverage.Unlock();
        return n;
    }

    Mutex m_DLHeapLock;  // +0x000 guards DougLea_Malloc/DougLea_Free
    Mutex m_DLHeapLock2; // +0x01c

private:
    cAllocationTypeSize(); // inlined into Instance()

    unsigned __int64 m_SizeAllocation[eMemoryPool_Count];       // +0x038
    unsigned __int64 m_SizeMem[eMem_Max];                       // +0x050
    unsigned __int64 m_SizeMaxMem[eMem_Max];                    // +0x290
    unsigned __int64 m_SizeAverageMem[eMem_Max];                // +0x4d0
    unsigned __int64 m_SizeCurrent_XTL[eMemType_XTL_Max];       // +0x710
    unsigned __int64 m_SizeMax_XTL[eMemType_XTL_Max];           // +0x7b0
    unsigned __int64 m_SizeAverage_XTL[eMemType_XTL_Max];       // +0x850
    unsigned __int64 m_nLastAverage;                            // +0x8f0
    unsigned __int64 m_nLastDougLeaSample;                      // +0x8f8
    Mutex m_Lock;                                               // +0x900
    Mutex m_LockAverage;                                        // +0x91c
    struct cMapping;                                            // Burn: cVector<cVector<eMemType>>
    cPerThread<cMapping> m_Mapping;                             // +0x938
};

// STL allocator. Name and members come from Burn's PDB, where it also takes a file/line function;
// retail shows no trace of one. Elements are __alignof(T)-aligned and not zeroed.
// Retail 823C6508 = allocate() for 12-byte list nodes of pointers with eMem_Game, n folded to 1.
template <class T, eMemType MemType>
class cAllocator
{
public:
    typedef unsigned int size_type;
    typedef int difference_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef T value_type;

    template <class U> struct rebind { typedef cAllocator<U, MemType> other; };

    cAllocator() {}
    cAllocator(const cAllocator&) {}
    template <class U> cAllocator(const cAllocator<U, MemType>&) {}

    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }

    pointer allocate(size_type n) { return (pointer)AllocateNormal(n * sizeof(T), __alignof(T), MemType); }
    pointer allocate(size_type n, const void*) { return allocate(n); }
    void deallocate(pointer p, size_type)
    {
        cMemoryBlock block(p, eMemCtorType_None); // ctor type unknown; retail ignores it
        block.Deallocate();
    }
    void construct(pointer p, const T& val) { new ((void*)p) T(val); }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const { size_type n = (size_type)(-1) / sizeof(T); return 0 < n ? n : 1; }
};

template <class T, class U, eMemType M>
inline bool operator==(const cAllocator<T, M>&, const cAllocator<U, M>&) { return true; }
template <class T, class U, eMemType M>
inline bool operator!=(const cAllocator<T, M>&, const cAllocator<U, M>&) { return false; }

// Which counter a budget compares against.
enum eMemoryStat
{
    eMemoryStat_Current = 0,
    eMemoryStat_Average = 1,
    eMemoryStat_Max = 2,
    eMemoryStat_Count = 3
};

// Per-category memory budgets, checked by the MemoryUsage.txt dump (retail 8237FDE8). No name survives
// in any build or in Burn; class and member names are provisional. Size 0x7a0, allocated with
// eMemType 0x23 from Memory.cpp line 2670.
class cMemoryBudget
{
public:
    cMemoryBudget(); // inlined into CreateMemoryBudget (retail 8237FD10)

    // retail 823817F8. Does not use this.
    unsigned __int64 Usage(eMemType memType, eMemoryStat stat) const;

    unsigned __int64 m_Budget[eMemoryStat_Count][eMem_Max];  // +0x000 0 = no budget
    bool m_bExceeded[eMemoryStat_Count][eMem_Max];           // +0x6c0
    LARGE_INTEGER m_StartTime;                               // +0x798
};

extern cMemoryBudget* g_pMemoryBudget; // retail 82DE2664
void CreateMemoryBudget();             // retail 8237FD10

} // namespace Fun_Runtime

// Retail 82381650 (1500 callers). Callers pass __FILE__/__LINE__ even in Final; only Release uses them.
void* operator new(size_t nSize, eMemType memType, const char* pFile, int nLine);
// Array form. Retail array news (e.g. LocString.cpp) call 82381650 too: same body, so the linker folded
// the two (assumed; no separate copy exists in retail).
void* operator new[](size_t nSize, eMemType memType, const char* pFile, int nLine);
// Retail 823816E0 / 82381778 / 823817B8: the plain global operators (eMem_Default_New).
void* operator new(size_t nSize);
void operator delete(void* p);
void operator delete[](void* p);

#endif // MEMORY_H
