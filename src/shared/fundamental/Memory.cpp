// z:\rtw\depts\prog\libraries\shared\fundamental\Memory.cpp
#include "Memory.h"
#include "physics/vehiclepartnames.h"
#include "cString.h"
#include "Fundamental.h"
#include "dlmalloc.h"
#include <stdio.h>
#include <string.h>
#include <new>

using namespace Fun_Runtime;

// --- Not yet decompiled; names are provisional. -------------------------------------------------
// retail 82742540: called as (p, size - 1, protect) around the header write of a physical block.
// Probably XPhysicalProtect; confirm against the XDK library before naming it.
void PhysicalProtect(void* p, unsigned int nSize, unsigned long protect);

unsigned int g_nMemoryFillValue;     // retail 82DE2658 (.bss). Fill byte for blocks that are not zeroed.
unsigned int g_nMemoryFreeFillValue; // retail 82DE265C (.bss). Fill byte for freed blocks.

// --- cAllocationTypeSize -------------------------------------------------------------------------

// Members are constructed in declaration order: the two heap locks, m_Lock, m_LockAverage, then the
// TLS slot. m_nLastDougLeaSample is not initialised (the storage is .bss, so it starts at 0).
__forceinline cAllocationTypeSize::cAllocationTypeSize() // no out-of-line copy in retail
{
    for (int pool = 0; pool < eMemoryPool_Count; ++pool)
        m_SizeAllocation[pool] = 0;
    for (unsigned int type = 0; type < eMem_Max; ++type) // unsigned: retail counts down (int walks pointers)
    {
        m_SizeMem[type] = 0;
        m_SizeMaxMem[type] = 0;
        m_SizeAverageMem[type] = 0;
    }
    for (unsigned int type = 0; type < eMemType_XTL_Max; ++type)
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

eMemType_XTL cMemoryAttributes::XTLMemoryType() const { return eMemType_XTL_Game; }

// --- cMemoryAttributes_Normal --------------------------------------------------------------------

eMemoryAttributeType cMemoryAttributes_Normal::AttributeType() const { return eMemoryAttributeType_Normal; }
unsigned int cMemoryAttributes_Normal::Alignment() const { return m_nAlignment; }
unsigned long cMemoryAttributes_Normal::ContiguousAttributes() const { return PAGE_READWRITE; }
bool cMemoryAttributes_Normal::Zero() const { return m_bZero; }
eMemType cMemoryAttributes_Normal::MemoryType() const { return m_MemType; }
eMemType_XTL cMemoryAttributes_Normal::XTLMemoryType() const { return eMemType_XTL_Game; }

// retail 823802D0: graphics categories go to physical memory.
eMemoryPool cMemoryAttributes_Normal::MemoryPool() const
{
    switch (m_MemType)
    {
    case eMem_Env_Shared_Textures: case eMem_Env_LOD1: case eMem_Env_LOD3: case eMem_Env_LOD4:
    case eMem_Agency_Vehicle_GFX: case eMem_Regular_Vehicle_GFX: case eMem_Player_Character_GFX:
    case eMem_Star_Character_GFX: case eMem_Varying_Character_GFX: case eMem_Prop_GFX:
    case eMem_Equipment_GFX: case eMem_Morph_Buffers: case eMem_Arena_Misc: case eMem_Audio_Physical:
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
eMemType_XTL cMemoryAttributes_Contiguous::XTLMemoryType() const { return eMemType_XTL_Game; }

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
eMemType cMemoryAttributes_XTL::MemoryType() const { return eMem_XTL; }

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

// XALLOC_ATTRIBUTES as retail reads it: bit 31 dwMemoryType, bit 30 dwZeroInitialize, bits 29-28
// dwMemoryProtect, bits 27-24 dwAlignment, bits 23-16 dwAllocatorId.
#define XTL_ALIGNMENT(a)   (((a) >> 24) & 0xF)
#define XTL_PROTECT(a)     (((a) >> 28) & 0x3)
#define XTL_ALLOCATORID(a) (((a) >> 16) & 0xFF)

// retail 82380490 (leaf). Physical blocks decode XALLOC_PHYSICAL_ALIGNMENT_*, heap blocks XALLOC_ALIGNMENT_*.
unsigned int cMemoryAttributes_XTL::Alignment() const
{
    switch (m_Attributes >> 31) // dwMemoryType
    {
    case XALLOC_MEMTYPE_PHYSICAL:
        switch (XTL_ALIGNMENT(m_Attributes))
        {
        case XALLOC_PHYSICAL_ALIGNMENT_DEFAULT: return 0x1000;
        case XALLOC_PHYSICAL_ALIGNMENT_4:    return 4;
        case XALLOC_PHYSICAL_ALIGNMENT_8:    return 8;
        case XALLOC_PHYSICAL_ALIGNMENT_16:   return 16;
        case XALLOC_PHYSICAL_ALIGNMENT_32:   return 0x20;
        case XALLOC_PHYSICAL_ALIGNMENT_64:   return 0x40;
        case XALLOC_PHYSICAL_ALIGNMENT_128:  return 0x80;
        case XALLOC_PHYSICAL_ALIGNMENT_256:  return 0x100;
        case XALLOC_PHYSICAL_ALIGNMENT_512:  return 0x200;
        case XALLOC_PHYSICAL_ALIGNMENT_1K:   return 0x400;
        case XALLOC_PHYSICAL_ALIGNMENT_2K:   return 0x800;
        case XALLOC_PHYSICAL_ALIGNMENT_4K:   return 0x1000;
        // ORIGINAL BUG: XALLOC_PHYSICAL_ALIGNMENT_8K has no case and gets the 4K default.
        case XALLOC_PHYSICAL_ALIGNMENT_16K:  return 0x4000;
        case XALLOC_PHYSICAL_ALIGNMENT_32K:  return 0x8000;
        default: return 0x1000;
        }
    case XALLOC_MEMTYPE_HEAP:
        switch (XTL_ALIGNMENT(m_Attributes))
        {
        case XALLOC_ALIGNMENT_DEFAULT: return 16;
        case XALLOC_ALIGNMENT_4:  return 4;
        case XALLOC_ALIGNMENT_8:  return 8;
        case XALLOC_ALIGNMENT_16: return 16;
        default: return 16;
        }
    default:
        return 16;
    }
}

// retail 823805D0 (leaf). dwMemoryProtect -> XPhysicalAlloc protect flags.
unsigned long cMemoryAttributes_XTL::ContiguousAttributes() const
{
    switch (XTL_PROTECT(m_Attributes))
    {
    case 0: return MEM_LARGE_PAGES | PAGE_WRITECOMBINE | PAGE_READWRITE; // XALLOC_MEMPROTECT_WRITECOMBINE_LARGE_PAGES
    case 3: return PAGE_WRITECOMBINE | PAGE_READWRITE;       // XALLOC_MEMPROTECT_WRITECOMBINE
    case 1: return PAGE_NOCACHE | PAGE_READWRITE;           // XALLOC_MEMPROTECT_NOCACHE
    case 2: return PAGE_READWRITE;                          // XALLOC_MEMPROTECT_READWRITE
    default: return PAGE_READWRITE;
    }
}

// retail 82380630 (leaf). Maps dwAllocatorId to a counter. Ids 0x00-0x7f belong to the game,
// 0xc0-0xff to middleware; unmapped Microsoft ids (0x91-0xbf) count as Other.
eMemType_XTL cMemoryAttributes_XTL::XTLMemoryType() const
{
    unsigned int id = XTL_ALLOCATORID(m_Attributes);
    switch (id)
    {
    case 0x80: return eMemType_XTL_D3D;              // eXALLOCAllocatorId_D3D
    case 0x81: return eMemType_XTL_D3DX;             // eXALLOCAllocatorId_D3DX
    case 0x8D: return eMemType_XTL_D3DShaderCompiler; // eXALLOCAllocatorId_SHADERCOMPILER
    case 0x87: return eMemType_XTL_XGraphics;        // eXALLOCAllocatorId_XGRAPHICS
    case 0x8C: return eMemType_XTL_XMV;              // eXALLOCAllocatorId_XMV
    case 0x8E: return eMemType_XTL_XUI;              // eXALLOCAllocatorId_XUI
    case 0x82: return eMemType_XTL_XAudio;           // eXALLOCAllocatorId_XAUDIO
    case 0x84: return eMemType_XTL_XACT;             // eXALLOCAllocatorId_XACT
    case 0x8A: return eMemType_XTL_Voice_HighLevel;  // eXALLOCAllocatorId_XHV
    case 0x89: return eMemType_XTL_Voice_LowLevel;   // eXALLOCAllocatorId_XVOICE
    case 0x88: return eMemType_XTL_XOnline;          // eXALLOCAllocatorId_XONLINE
    case 0x90: return eMemType_XTL_Camera;           // eXALLOCAllocatorId_XCAM
    case 0x8B: return eMemType_XTL_USB;              // eXALLOCAllocatorId_USB
    case 0x8F: return eMemType_XTL_Async;            // eXALLOCAllocatorId_XASYNC
    case 0x86: return eMemType_XTL_Debug;            // eXALLOCAllocatorId_XBDM
    case 0x85: return eMemType_XTL_Kernel;           // eXALLOCAllocatorId_XBOXKERNEL
    case 0x83: return eMemType_XTL_System;           // eXALLOCAllocatorId_XAPI
    default:
        if (XTL_ALLOCATORID(m_Attributes) >= eXALLOCAllocatorId_MiddlewareReservedMin && XTL_ALLOCATORID(m_Attributes) <= eXALLOCAllocatorId_MiddlewareReservedMax)
            return eMemType_XTL_Middleware;
        if (id <= eXALLOCAllocatorId_GameMax)
            return eMemType_XTL_Game;
        return eMemType_XTL_Other;
    }
}

// --- cMemoryBlock --------------------------------------------------------------------------------

// retail 82380DB0. Worst case: user size + alignment slack + header.
unsigned int cMemoryBlock::SizeActual() const
{
    return Attributes().Alignment() + Attributes().Size() + kMemoryHeaderSize;
}

// retail 82380A78. Functional: only differs by retail keeping pUnaligned in r28 and the aligned temp in r29
// (ours swaps them). Tried: decl order, void*/uint typing, multi-statement align, store-first null test,
// if/else body, header local, inline locked-dlmalloc helper.
void cMemoryBlock::Allocate()
{
    const cMemoryAttributes& attrs = Attributes();

    cAllocationTypeSize::Instance().m_DLHeapLock.Lock();
    unsigned char* pUnaligned = (unsigned char*)dlmalloc(SizeActual());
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

    bool bZero = attrs.Zero();
    unsigned int nSize = attrs.Size();
    memset(MemoryUser(), bZero ? 0 : g_nMemoryFillValue, nSize);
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
    bool bZero = attrs.Zero();
    unsigned int nSize = attrs.Size();
    memset(MemoryUser(), bZero ? 0 : g_nMemoryFillValue, nSize);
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

    switch ((int)Header().m_AttributeType) // retail compares signed (cmpwi)
    {
    case eMemoryAttributeType_Normal:
    {
        // Built as a temporary and copied with operator= (vptr untouched): every field is loaded first.
        const cMemoryHeader_Normal& h = (const cMemoryHeader_Normal&)Header();
        m_Attributes_Normal = cMemoryAttributes_Normal(h.m_nSize, h.m_nAlignment, h.m_bZero, (eMemType)h.m_MemType);
        break;
    }
    case eMemoryAttributeType_Contiguous:
    {
        const cMemoryHeader_Contiguous& h = (const cMemoryHeader_Contiguous&)Header();
        m_Attributes_Contiguous =
            cMemoryAttributes_Contiguous(h.m_nSize, h.m_nAlignment, (eMemType)h.m_MemType, h.m_Attributes);
        break;
    }
    case eMemoryAttributeType_XTL:
    {
        const cMemoryHeader_XTL& h = (const cMemoryHeader_XTL&)Header();
        m_Attributes_XTL = cMemoryAttributes_XTL(h.m_nSize, h.m_Attributes);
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
        dlfree(pUnaligned);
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
    return AllocateNormalForced(nSize, nAlignment != 0 ? nAlignment : 16, memType, bZero);
}

// retail 82380EE8. nAlignment 0 means a page (0x1000).
void* FunMalloc_Contiguous(unsigned int nSize, unsigned int nAlignment, eMemType memType, unsigned long attributes,
                           eMemCtorType ctorType, const char* pFile, unsigned int nLine)
{
    cMemoryBlock block(cMemoryAttributes_Contiguous(nSize, nAlignment != 0 ? nAlignment : 0x1000, memType, attributes));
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

// retail 823811B0 (leaf, no .pdata). Jump table for 0..eMem_Critical. The cases are in the order their
// return blocks appear in retail (the categories added late, such as Default_New, the RWS ones,
// Environment_Instance and Octree, sit at the end), which is the order the compiler emits them in.
wchar_t* GetMemTypeName(eMemType memType)
{
    switch (memType)
    {
    case eMem_Default: return L"Unspecified";
    case eMem_Default_STL: return L"Unspecified (STL)";
    case eMem_Game: return L"Game State";
    case eMem_PhysicsInternal: return L"Physics Internal HK";
    case eMem_Physics: return L"Physics";
    case eMem_Vehicle_Instance: return L"Vehicle Instance";
    case eMem_Character_Instance: return L"Character Instance";
    case eMem_Prop_Instance: return L"Prop Instance";
    case eMem_Equipment_Instance: return L"Equipment Instance";
    case eMem_Player_Instance: return L"Player Instance";
    case eMem_AiPlayer_Instance: return L"AIPlayer Instance";
    case eMem_VehicleController_Instance: return L"Vehicle Cont Inst";
    case eMem_PosMarker_Instance: return L"Pos Marker Inst";
    case eMem_Misc_Instance: return L"Misc Instance";
    case eMem_Env_Shared_Textures: return L"Env Shared Textures";
    case eMem_Env_LOD1: return L"Env LOD1";
    case eMem_Env_LOD3: return L"Env LOD3";
    case eMem_Env_LOD4: return L"Env LOD4";
    case eMem_Env_Col: return L"Env Col";
    case eMem_Agency_Vehicle_GFX: return L"Agency Vehicle GFX";
    case eMem_Agency_Vehicle_Col: return L"Agency vehicle Col";
    case eMem_Regular_Vehicle_GFX: return L"Regular Vehicle GFX";
    case eMem_Regular_Vehicle_Col: return L"Regular Vehicle Col";
    case eMem_Player_Character_GFX: return L"Player Character GFX";
    case eMem_Star_Character_GFX: return L"Star Character GFX";
    case eMem_Varying_Character_GFX: return L"Varying Char GFX";
    case eMem_Prop_GFX: return L"Prop GFX";
    case eMem_Prop_Col: return L"Prop Col";
    case eMem_Trigger: return L"Trigger";
    case eMem_System: return L"System";
    case eMem_Equipment_GFX: return L"Equipment GFX";
    case eMem_Equipment_Col: return L"Equipment Col";
    case eMem_AI: return L"AI";
    case eMem_AI_Character_Graphs: return L"AI Character Graphs";
    case eMem_AI_Vehicle_Graphs: return L"AI Vehicle Graphs";
    case eMem_AI_Mission_Graphs: return L"AI Mission Graphs";
    case eMem_AI_Global_Graph: return L"AI Global Graph";
    case eMem_Scene_Graph: return L"Scene Graph";
    case eMem_Effects: return L"Effects";
    case eMem_Morph_Buffers: return L"Morph Buffers";
    case eMem_Outlines: return L"Outlines";
    case eMem_Crowd: return L"Crowd";
    case eMem_Anim: return L"Anim";
    case eMem_Anim_Profiles: return L"Anim Profiles";
    case eMem_Character_Anims: return L"Character Anims";
    case eMem_HUD: return L"HUD";
    case eMem_UI: return L"UI";
    case eMem_Bink_Decoder_Buffer: return L"Bink Decoder Buffer";
    case eMem_Bink_Frame_Buffer: return L"Bink Frame Buffer";
    case eMem_Script: return L"Script";
    case eMem_Arena_Misc: return L"Arena Misc";
    case eMem_ResourceManager: return L"Resource Manager";
    case eMem_Network: return L"Network";
    case eMem_Audio: return L"Audio";
    case eMem_Audio_Physical: return L"Audio Physical";
    case eMem_SpeedTree: return L"SpeedTree";
    case eMem_SpeedTree_GFX: return L"SpeedTree Graphics";
    case eMem_XboxLive: return L"Xbox Live";
    case eMem_XboxLive_Stats: return L"Xbox Live Stats";
    case eMem_Init: return L"Init";
    case eMem_XTL: return L"XDK Libraries";
    case eMem_Fragmented_Heap: return L"Fragmented Heap";
    case eMem_Debugger: return L"Debug";
    case eMem_Critical: return L"Critical";
    case eMem_Default_New: return L"Unspecified (new)";
    case eMem_RWS_Entity: return L"RWS Entities";
    case eMem_RWS_Mission_Entity: return L"RWS Mission Entities";
    case eMem_Explosion_Manager: return L"Explosion Manager";
    case eMem_Prototype: return L"Prototypes";
    case eMem_Environment_Instance: return L"Environment Instance";
    case eMem_Octree: return L"Octree";
    default: return L"UNKNOWN";
    }
}

} // namespace Fun_Runtime

// --- Memory limits ------------------------------------------------------------------------------

namespace Fun_Runtime
{

cMemoryLimit* cMemoryLimit::m_pInstance; // retail 82DE2664
static unsigned char* s_pMemoryLimitMarker; // retail 82D7B3FC. 1-byte block, freed by MemoryLimitTerm.

__forceinline cMemoryLimit::cMemoryLimit() // no out-of-line copy in retail
{
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now); // retail 827438A0 (into a local, then copied)
    m_LastReport = now;
    for (int limit = 0; limit < Limit_End; ++limit)
    {
        for (int type = 0; type != eMem_Max; ++type)
        {
            m_nLimit[limit][type] = 0;
            m_bReported[limit][type] = false;
        }
    }
}

// retail 8237FD10. The marker allocation carries an earlier line number (2443), so it most likely
// comes from an inline helper defined above this function in the original file.
void MemoryLimitInit()
{
    cMemoryLimit::m_pInstance = new (eMem_System, __FILE__, 2670) cMemoryLimit;
    s_pMemoryLimitMarker = new (eMem_System, __FILE__, 2443) unsigned char;
}

unsigned __int64 RetMemTypeAllocated(eMemType memType)
{
    if (memType < eMem_Max)
        return cAllocationTypeSize::Instance().Get(memType);
    return 0;
}

unsigned __int64 RetAverageMemTypeAllocated(eMemType memType)
{
    if (memType < eMem_Max)
        return cAllocationTypeSize::Instance().GetAverage(memType);
    return 0;
}

unsigned __int64 RetMaxMemTypeAllocated(eMemType memType)
{
    if (memType < eMem_Max)
        return cAllocationTypeSize::Instance().GetMax(memType);
    return 0;
}

// retail 823817F8
unsigned __int64 cMemoryLimit::CurrentUsage(eMemType memType, eLimit limit)
{
    switch (limit)
    {
    case Limit_Current: return RetMemTypeAllocated(memType);
    case Limit_Average: return RetAverageMemTypeAllocated(memType);
    case Limit_Maximum: return RetMaxMemTypeAllocated(memType);
    }
    return 0;
}

// Retail reads the limit, then takes the usage (under its lock) whether or not a limit is set.
bool cMemoryLimit::LimitExceeded(eMemType memType, eLimit limit)
{
    unsigned __int64 nLimit = m_nLimit[limit][memType];
    unsigned __int64 nUsage = CurrentUsage(memType, limit);
    return nLimit != 0 && nUsage > nLimit;
}

__forceinline bool MemoryLimitExceeded(eMemType memType) // inlined into MemoryLimitTerm; no out-of-line copy
{
    for (int limit = 0; limit < cMemoryLimit::Limit_End; ++limit)
    {
        if (cMemoryLimit::m_pInstance->LimitExceeded(memType, (cMemoryLimit::eLimit)limit))
            return true;
    }
    return false;
}

// retail 8237FDE8 (1 caller: shutdown 823238A8). Writes each category's peak usage to
// <root>LogFiles\MemoryUsage.txt, then frees the limits and the marker.
// ORIGINAL BUG: the file handle is not checked; if _wfopen fails, fwprintf and fclose get 0.
// The label already ends in ':' (padded to 24 columns) before "%s: %s" adds another.
struct cStringStorage { __declspec(align(8)) unsigned int m_Words[(sizeof(cString) + 3) / 4]; };
#define MEM_LOOP_STRING(name) cStringStorage name##Storage; \
    cString& name = *(cString*)&name##Storage
void MemoryLimitTerm()
{
    MEM_LOOP_STRING(fileName); // destructor inlined too (TidyInLoop at the end)
    fileName.CopyConstructInPlace(RetOutputDir() + L"LogFiles\\" + L"MemoryUsage.txt");
    FILE* pFile = _wfopen(fileName.c_str(), L"w"); // retail 82ABA028
    fwprintf(pFile, L"Maximum Memory Usage\n");    // retail 82ABADB0
    fwprintf(pFile, L"====================\n\n");

    // Modelling: retail's LTCG inlined the construction and destruction of every loop-body string, so each
    // lives in raw storage and is ended by hand (cString::InitInLoop/TidyInLoop, as in cFile::DelTree). The
    // plain source is:
    //     cString name(GetMemTypeName((eMemType)type));
    //     name = cString(name + L":").PadWith(24, L' ');
    //     fwprintf(pFile, L"%s: %s", name.c_str(),
    //              FormatByteSize(RetMaxMemTypeAllocated((eMemType)type), 12, 0, 1).c_str());
    for (unsigned int type = 0; type < eMem_Max; ++type) // unsigned: retail counts down (int walks pointers)
    {
        MEM_LOOP_STRING(name);
        const wchar_t* pName = GetMemTypeName((eMemType)type);
        name.InitInLoop();
        name.assign(pName);
        {
            MEM_LOOP_STRING(label);
            MEM_LOOP_STRING(padded);
            cString::MyBase& labelRef = *new (&labelStorage) cString::MyBase(name + L":");
            padded.InitInLoop();
            padded.assign(labelRef);
            unsigned int nSize = padded.size();
            if (nSize < 24) // PadWith(24, L' ')
            {
                MEM_LOOP_STRING(pad);
                pad.InitInLoop();
                pad.assign(24 - nSize, L' ');
                padded.append(pad);
                pad.TidyInLoop();
            }
            name.assign(padded);
            padded.TidyInLoop();
            label.TidyInLoop();
        }
        {
            MEM_LOOP_STRING(size);
            new (&sizeStorage) cString(FormatByteSize(RetMaxMemTypeAllocated((eMemType)type), 12, 0, 1));
            fwprintf(pFile, L"%s: %s", name.c_str(), size.c_str());
            size.TidyInLoop();
        }
        if (MemoryLimitExceeded((eMemType)type))
            fwprintf(pFile, L"       BUDGET EXCEEDED");
        fwprintf(pFile, L"\n");
        name.TidyInLoop();
    }

    fclose(pFile); // retail 82AB7048

    if (s_pMemoryLimitMarker != 0)
    {
        delete s_pMemoryLimitMarker; // global operator delete, inlined
        s_pMemoryLimitMarker = 0;
    }
    delete cMemoryLimit::m_pInstance;
    cMemoryLimit::m_pInstance = 0;
    fileName.TidyInLoop();
}

} // namespace Fun_Runtime

// --- operator new --------------------------------------------------------------------------------

// retail 82381650. 16-byte aligned, not zeroed. pFile/nLine are unused in Final.
void* operator new(size_t nSize, eMemType memType, const char* pFile, int nLine)
{
    return AllocateNormalForced(nSize, 16, memType);
}

// Folded into 82381650 by the linker (identical body); no separate copy exists in retail.
void* operator new[](size_t nSize, eMemType memType, const char* pFile, int nLine)
{
    return AllocateNormalForced(nSize, 16, memType);
}

// retail 823816E0 (97 callers, mostly STL). 16-byte aligned, not zeroed.
void* operator new(size_t nSize)
{
    return AllocateNormalForced(nSize, 16, eMem_Default_New);
}

// retail 82381778
void operator delete(void* p)
{
    if (p != 0)
    {
        cMemoryBlock block(p, eMemCtorType_New);
        block.Deallocate();
    }
}

// retail 823817B8
void operator delete[](void* p)
{
    if (p != 0)
    {
        cMemoryBlock block(p, eMemCtorType_ArrayNew);
        block.Deallocate();
    }
}

// --- XTL allocator overrides ---------------------------------------------------------------------
// The title supplies XMemAlloc/XMemFree, so every XDK library (D3D, XAudio, XUI, ...) allocates through
// the memory manager. 311 callers / 241 callers.

// retail 823818E0
LPVOID WINAPI XMemAlloc(SIZE_T dwSize, DWORD dwAllocAttributes)
{
    cMemoryBlock block(cMemoryAttributes_XTL(dwSize, dwAllocAttributes));
    if (block.Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    return block.MemoryUser();
}

// retail 82381960. dwAllocAttributes is ignored; the header knows how the block was made.
VOID WINAPI XMemFree(PVOID pAddress, DWORD dwAllocAttributes)
{
    if (pAddress != 0)
    {
        cMemoryBlock block(pAddress, eMemCtorType_None);
        block.Deallocate();
    }
}

// Inlined into the XUI library's XuiRealloc (retail 826E8EA0), which shows the ctor type and the size read.
SIZE_T WINAPI XMemSize(PVOID pAddress, DWORD dwAllocAttributes)
{
    cMemoryBlock block(pAddress, eMemCtorType_Unknown);
    return block.Attributes().Size();
}
