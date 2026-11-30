// z:\rtw\depts\prog\libraries\shared\fundamental\Memory.cpp
#include "Memory.h"
#include <string.h>

using namespace Fun_Runtime;

// --- Not yet decompiled; names are provisional. -------------------------------------------------
// retail 823807D0: lazily initialises the memory manager's critical sections (guard bit in 835CBA74,
// sections at 82D81A08 +0x00/+0x1c/+0x900...) and returns the one guarding the Doug Lea heap.
CRITICAL_SECTION* MemoryManager_HeapLock();
// retail 8237F440: Doug Lea heap malloc.
void* DougLea_Malloc(unsigned int nSize);
// retail 82742540: called as (p, size - 1, protect) around the header write of a physical block.
// Probably XPhysicalProtect; confirm against the XDK library before naming it.
void PhysicalProtect(void* p, unsigned int nSize, unsigned long protect);
// retail 8237F740: Doug Lea heap free.
void DougLea_Free(void* p);

unsigned int g_nMemoryFillValue;     // retail 82DE2658 (.bss). Fill byte for blocks that are not zeroed.
unsigned int g_nMemoryFreeFillValue; // retail 82DE265C (.bss). Fill byte for freed blocks.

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

    EnterCriticalSection(MemoryManager_HeapLock());
    unsigned char* pUnaligned = (unsigned char*)DougLea_Malloc(SizeActual());
    LeaveCriticalSection(MemoryManager_HeapLock());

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
        EnterCriticalSection(MemoryManager_HeapLock());
        DougLea_Free(pUnaligned);
        LeaveCriticalSection(MemoryManager_HeapLock());
        break;
    case eMemoryPool_ContiguousPhysical:
        XPhysicalFree(pUnaligned); // retail 82742550
        break;
    default:
        ASSERT(false); // Memory.cpp line 1660 in the Apr 2007 Test build
        break;
    }
}

// --- operator new --------------------------------------------------------------------------------

// retail 82381650. 16-byte aligned, not zeroed. pFile/nLine are unused in Final.
void* operator new(size_t nSize, eMemType memType, const char* pFile, int nLine)
{
    return AllocateNormal(nSize, 16, memType);
}
