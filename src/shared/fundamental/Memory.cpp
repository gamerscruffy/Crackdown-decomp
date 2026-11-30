// z:\rtw\depts\prog\libraries\shared\fundamental\Memory.cpp
#include "Memory.h"
#include <string.h>
#include <new>

using namespace Fun_Runtime;

// --- Not yet decompiled; names are provisional. -------------------------------------------------
// retail 8237F440: Doug Lea heap malloc.
void* DougLea_Malloc(unsigned int nSize);
// retail 82742540: called as (p, size - 1, protect) around the header write of a physical block.
// Probably XPhysicalProtect; confirm against the XDK library before naming it.
void PhysicalProtect(void* p, unsigned int nSize, unsigned long protect);
// retail 8237F740: Doug Lea heap free.
void DougLea_Free(void* p);

unsigned int g_nMemoryFillValue;     // retail 82DE2658 (.bss). Fill byte for blocks that are not zeroed.
unsigned int g_nMemoryFreeFillValue; // retail 82DE265C (.bss). Fill byte for freed blocks.

// --- cAllocationTypeSize -------------------------------------------------------------------------

// Members are constructed in declaration order: the two heap locks, m_Lock, m_LockAverage, then the
// TLS slot. m_nLastDougLeaSample is not initialised (the storage is .bss, so it starts at 0).
cAllocationTypeSize::cAllocationTypeSize()
{
    for (int pool = 0; pool < eMemoryPool_Count; ++pool)
        m_SizeAllocation[pool] = 0;
    for (int type = 0; type < eMem_Max; ++type)
    {
        m_SizeMem[type] = 0;
        m_SizeMaxMem[type] = 0;
        m_SizeAverageMem[type] = 0;
    }
    for (int type = 0; type < eMemType_XTL_Max; ++type)
    {
        m_SizeCurrent_XTL[type] = 0;
        m_SizeMax_XTL[type] = 0;
        m_SizeAverage_XTL[type] = 0;
    }
    m_nLastAverage = 0;
}

// retail 823807D0. Built in static storage (82D81A08) on first use and never destroyed, so no atexit
// entry is registered; the guard bit is 835CBA74 and the pointer 835CBA70.
cAllocationTypeSize& cAllocationTypeSize::Instance()
{
    static unsigned __int64 s_Storage[sizeof(cAllocationTypeSize) / sizeof(unsigned __int64)];
    static cAllocationTypeSize* s_pInstance = new (s_Storage) cAllocationTypeSize;
    return *s_pInstance;
}

// --- cMemoryAttributes ---------------------------------------------------------------------------

eMemType_XTL cMemoryAttributes::XTLMemoryType() const { return eMemType_XTL_None; }

// --- cMemoryAttributes_Normal --------------------------------------------------------------------

eMemoryAttributeType cMemoryAttributes_Normal::AttributeType() const { return eMemoryAttributeType_Normal; }
unsigned int cMemoryAttributes_Normal::Alignment() const { return m_nAlignment; }
unsigned long cMemoryAttributes_Normal::ContiguousAttributes() const { return PAGE_READWRITE; }
bool cMemoryAttributes_Normal::Zero() const { return m_bZero; }
eMemType cMemoryAttributes_Normal::MemoryType() const { return m_MemType; }
eMemType_XTL cMemoryAttributes_Normal::XTLMemoryType() const { return eMemType_XTL_None; }

// retail 823802D0: graphics categories go to physical memory.
eMemoryPool cMemoryAttributes_Normal::MemoryPool() const
{
    switch (m_MemType)
    {
    case 20: case 21: case 22: case 23: case 25: case 27: case 29: case 30:
    case 31: case 32: case 36: case 45: case 56: case 60:
        return eMemoryPool_ContiguousPhysical;
    default:
        return eMemoryPool_DougLea;
    }
}

// retail 82380268
void cMemoryAttributes_Normal::WriteHeader(cMemoryHeader* pHeader) const
{
    cMemoryHeader_Normal* p = (cMemoryHeader_Normal*)pHeader;
    p->m_nAlignment = m_nAlignment;
    p->m_bZero = m_bZero;
    p->m_MemType = m_MemType;
    p->m_AttributeType = AttributeType();
    p->m_nSize = m_nSize;
}

// --- cMemoryAttributes_Contiguous ----------------------------------------------------------------

eMemoryAttributeType cMemoryAttributes_Contiguous::AttributeType() const { return eMemoryAttributeType_Contiguous; }
unsigned int cMemoryAttributes_Contiguous::Alignment() const { return m_nAlignment; }
eMemoryPool cMemoryAttributes_Contiguous::MemoryPool() const { return eMemoryPool_ContiguousPhysical; }
unsigned long cMemoryAttributes_Contiguous::ContiguousAttributes() const { return m_Attributes; }
bool cMemoryAttributes_Contiguous::Zero() const { return false; }
eMemType cMemoryAttributes_Contiguous::MemoryType() const { return m_MemType; }
eMemType_XTL cMemoryAttributes_Contiguous::XTLMemoryType() const { return eMemType_XTL_None; }

// retail 82380768
void cMemoryAttributes_Contiguous::WriteHeader(cMemoryHeader* pHeader) const
{
    cMemoryHeader_Contiguous* p = (cMemoryHeader_Contiguous*)pHeader;
    p->m_nAlignment = m_nAlignment;
    p->m_MemType = m_MemType;
    p->m_Attributes = m_Attributes;
    p->m_AttributeType = AttributeType();
    p->m_nSize = m_nSize;
}

// --- cMemoryAttributes_XTL -----------------------------------------------------------------------

eMemoryAttributeType cMemoryAttributes_XTL::AttributeType() const { return eMemoryAttributeType_XTL; }
eMemType cMemoryAttributes_XTL::MemoryType() const { return eMem_XTL_Category; }

// retail 823805B0: XALLOC_ATTRIBUTES bit 31 (dwMemoryType == physical).
eMemoryPool cMemoryAttributes_XTL::MemoryPool() const
{
    return (m_Attributes >> 31) >= 1 ? eMemoryPool_ContiguousPhysical : eMemoryPool_DougLea;
}

// retail 82380750: XALLOC_ATTRIBUTES bit 30 (dwZeroInitialize).
bool cMemoryAttributes_XTL::Zero() const { return (m_Attributes >> 30) & 1; }

// retail 82380438
void cMemoryAttributes_XTL::WriteHeader(cMemoryHeader* pHeader) const
{
    cMemoryHeader_XTL* p = (cMemoryHeader_XTL*)pHeader;
    p->m_Attributes = m_Attributes;
    p->m_AttributeType = AttributeType();
    p->m_nSize = m_nSize;
}

// TODO: cMemoryAttributes_XTL::Alignment (82380490), ContiguousAttributes (823805D0) and
// XTLMemoryType (82380630) decode XALLOC_ATTRIBUTES fields through jump tables.

// --- cMemoryBlock --------------------------------------------------------------------------------

// Inlined everywhere in retail as the 0x53/0x74/0xC5 compare chain.
const cMemoryAttributes& cMemoryBlock::Attributes() const
{
    switch (m_AttributeType)
    {
    case eMemoryAttributeType_Contiguous: return m_Attributes_Contiguous;
    case eMemoryAttributeType_XTL: return m_Attributes_XTL;
    case eMemoryAttributeType_Normal:
    default: return m_Attributes_Normal;
    }
}

// retail 82380DB0. Worst case: user size + alignment slack + header.
unsigned int cMemoryBlock::SizeActual() const
{
    const cMemoryAttributes& attrs = Attributes();
    return attrs.Size() + attrs.Alignment() + kMemoryHeaderSize;
}

// retail 82380A78
void cMemoryBlock::Allocate()
{
    const cMemoryAttributes& attrs = Attributes();

    cAllocationTypeSize::Instance().m_DLHeapLock.Lock();
    unsigned char* pUnaligned = (unsigned char*)DougLea_Malloc(SizeActual());
    cAllocationTypeSize::Instance().m_DLHeapLock.Unlock();

    if (pUnaligned == 0)
    {
        m_pMemoryAligned = 0;
        return;
    }

    m_pMemoryAligned = pUnaligned;
    if (attrs.Alignment() != 0)
    {
        // Align the user pointer, then step back over the header.
        unsigned int user = (unsigned int)pUnaligned + attrs.Alignment() + (kMemoryHeaderSize - 1);
        m_pMemoryAligned = (unsigned char*)((user & ~(attrs.Alignment() - 1)) - kMemoryHeaderSize);
    }

    memset(MemoryUser(), attrs.Zero() ? 0 : g_nMemoryFillValue, attrs.Size());
    Header().m_nAlignmentIncrement = m_pMemoryAligned - pUnaligned;
    attrs.WriteHeader(&Header());
}

// retail 823808C8
void cMemoryBlock::AllocatePhysical()
{
    const cMemoryAttributes& attrs = Attributes();

    unsigned char* pUnaligned =
        (unsigned char*)XPhysicalAlloc(SizeActual(), MAXULONG_PTR, 0, attrs.ContiguousAttributes());
    if (pUnaligned == 0)
    {
        m_pMemoryAligned = 0;
        return;
    }

    m_pMemoryAligned = pUnaligned;
    if (attrs.Alignment() != 0)
    {
        unsigned int user = (unsigned int)pUnaligned + attrs.Alignment() + (kMemoryHeaderSize - 1);
        m_pMemoryAligned = (unsigned char*)((user & ~(attrs.Alignment() - 1)) - kMemoryHeaderSize);
    }

    // Make the block writable while the header is filled in.
    PhysicalProtect(pUnaligned, SizeActual() - 1, PAGE_READWRITE);
    memset(MemoryUser(), attrs.Zero() ? 0 : g_nMemoryFillValue, attrs.Size());
    Header().m_nAlignmentIncrement = m_pMemoryAligned - pUnaligned;
    attrs.WriteHeader(&Header());

    // Restore the requested protection, minus the top bit and MEM_LARGE_PAGES (0x20000000).
    PhysicalProtect(pUnaligned, SizeActual() - 1, attrs.ContiguousAttributes() & ~0xA0000000);
}

// retail 82380BC0. Rebuilds the block from the header in front of a user pointer. All three attribute
// members get their vtables; only the one the header names is filled in. ctorType is unused.
cMemoryBlock::cMemoryBlock(void* pUser, eMemCtorType ctorType)
{
    m_pMemoryAligned = (unsigned char*)pUser - kMemoryHeaderSize;
    m_AttributeType = (eMemoryAttributeType)Header().m_AttributeType;

    switch (Header().m_AttributeType)
    {
    case eMemoryAttributeType_Normal:
    {
        const cMemoryHeader_Normal& h = (const cMemoryHeader_Normal&)Header();
        m_Attributes_Normal.m_nSize = h.m_nSize;
        m_Attributes_Normal.m_nAlignment = h.m_nAlignment;
        m_Attributes_Normal.m_bZero = h.m_bZero;
        m_Attributes_Normal.m_MemType = (eMemType)h.m_MemType;
        break;
    }
    case eMemoryAttributeType_Contiguous:
    {
        const cMemoryHeader_Contiguous& h = (const cMemoryHeader_Contiguous&)Header();
        m_Attributes_Contiguous.m_nSize = h.m_nSize;
        m_Attributes_Contiguous.m_nAlignment = h.m_nAlignment;
        m_Attributes_Contiguous.m_MemType = (eMemType)h.m_MemType;
        m_Attributes_Contiguous.m_Attributes = h.m_Attributes;
        break;
    }
    case eMemoryAttributeType_XTL:
    {
        const cMemoryHeader_XTL& h = (const cMemoryHeader_XTL&)Header();
        m_Attributes_XTL.m_nSize = h.m_nSize;
        m_Attributes_XTL.m_Attributes = h.m_Attributes;
        break;
    }
    default:
        m_pMemoryAligned = 0; // not one of ours
        break;
    }
}

// retail 82380C78. Fills the whole underlying allocation, then returns it to its pool.
void cMemoryBlock::Deallocate()
{
    if (m_pMemoryAligned == 0)
        return;

    unsigned char* pUnaligned = MemoryUnaligned();

    if (Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        PhysicalProtect(pUnaligned, SizeActual() - 1, PAGE_READWRITE);
    memset(pUnaligned, g_nMemoryFreeFillValue, SizeActual());

    switch (Attributes().MemoryPool())
    {
    case eMemoryPool_DougLea:
        cAllocationTypeSize::Instance().m_DLHeapLock.Lock();
        DougLea_Free(pUnaligned);
        cAllocationTypeSize::Instance().m_DLHeapLock.Unlock();
        break;
    case eMemoryPool_ContiguousPhysical:
        XPhysicalFree(pUnaligned); // retail 82742550
        break;
    default:
        ASSERT(false); // Memory.cpp line 1660 in the Apr 2007 Test build
        break;
    }
}

// --- FunMalloc / FunRealloc / FunFree -----------------------------------------------------------

namespace Fun_Runtime
{

// retail 82380E50 (82 callers). nAlignment 0 means 16.
void* FunMalloc(unsigned int nSize, unsigned int nAlignment, eMemType memType, bool bZero,
                eMemCtorType ctorType, const char* pFile, unsigned int nLine)
{
    if (nAlignment == 0)
        nAlignment = 16;
    return AllocateNormal(nSize, nAlignment, memType, bZero);
}

// retail 82380EE8. nAlignment 0 means a page (0x1000).
void* FunMalloc_Contiguous(unsigned int nSize, unsigned int nAlignment, eMemType memType, unsigned long attributes,
                           eMemCtorType ctorType, const char* pFile, unsigned int nLine)
{
    if (nAlignment == 0)
        nAlignment = 0x1000;
    cMemoryBlock block(cMemoryAttributes_Contiguous(nSize, nAlignment, memType, attributes));
    if (block.Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    return block.MemoryUser();
}

// retail 82380F80. Always moves the block to a new Normal allocation of the old block's category.
// ORIGINAL BUG: p is not checked for 0 and neither is the new allocation; on failure memcpy writes to 0x18.
void* FunRealloc(void* p, unsigned int nSize, unsigned int nAlignment,
                 eMemCtorType ctorType, const char* pFile, unsigned int nLine)
{
    cMemoryBlock oldBlock(p, eMemCtorType_None);
    eMemType memType = oldBlock.Attributes().MemoryType();
    if (nAlignment == 0)
        nAlignment = 16;

    cMemoryBlock newBlock(cMemoryAttributes_Normal(nSize, nAlignment, false, memType));
    if (newBlock.Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        newBlock.AllocatePhysical();
    else
        newBlock.Allocate();

    unsigned int nCopy = oldBlock.Attributes().Size() < newBlock.Attributes().Size()
        ? oldBlock.Attributes().Size()
        : newBlock.Attributes().Size();
    memcpy(newBlock.MemoryUser(), oldBlock.MemoryUser(), nCopy); // retail 82ABDF90
    oldBlock.Deallocate();
    return newBlock.MemoryUser();
}

// retail 82381170 (82 callers, mostly Memory.h templates).
void FunFree(void* p, eMemCtorType ctorType, const char* pFile, unsigned int nLine)
{
    if (p != 0)
    {
        cMemoryBlock block(p, ctorType);
        block.Deallocate();
    }
}

} // namespace Fun_Runtime

// --- operator new --------------------------------------------------------------------------------

// retail 82381650. 16-byte aligned, not zeroed. pFile/nLine are unused in Final.
void* operator new(size_t nSize, eMemType memType, const char* pFile, int nLine)
{
    return AllocateNormal(nSize, 16, memType);
}
