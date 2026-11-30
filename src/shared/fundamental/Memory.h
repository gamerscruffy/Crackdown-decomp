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

enum eMemType_XTL
{
    eMemType_XTL_None = 0x12 // what Normal/Contiguous return (retail 825508C0)
};

namespace Fun_Runtime
{

enum eMemoryAttributeType
{
    eMemoryAttributeType_Normal = 0x53,     // 'S'
    eMemoryAttributeType_Contiguous = 0x74, // 't'
    eMemoryAttributeType_XTL = 0xC5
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

    virtual eMemoryAttributeType AttributeType() const;   // retail 82380260
    virtual unsigned int Alignment() const;               // retail 82694D90 (folded)
    virtual eMemoryPool MemoryPool() const;               // retail 823802D0
    virtual unsigned long ContiguousAttributes() const;   // retail 82426528 (folded)
    virtual bool Zero() const;                            // retail 821E0880 (folded)
    virtual eMemType MemoryType() const;                  // retail 82690BC0 (folded)
    virtual eMemType_XTL XTLMemoryType() const;           // retail 825508C0 (folded)
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380268

private:
    unsigned int m_nAlignment; // +0x08
    bool m_bZero;              // +0x0c
    eMemType m_MemType;        // +0x10
};

// Size 0x14.
class cMemoryAttributes_Contiguous : public cMemoryAttributes
{
public:
    virtual eMemoryAttributeType AttributeType() const;   // retail 82380760
    virtual unsigned int Alignment() const;               // retail 82694D90 (folded)
    virtual eMemoryPool MemoryPool() const;               // retail 82A25DD0 (folded)
    virtual unsigned long ContiguousAttributes() const;   // retail 82690BC0 (folded)
    virtual bool Zero() const;                            // retail 827B76E8 (folded)
    virtual eMemType MemoryType() const;                  // retail 82690BB8 (folded)
    virtual eMemType_XTL XTLMemoryType() const;           // retail 825508C0 (folded)
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380768

private:
    unsigned int m_nAlignment;  // +0x08
    eMemType m_MemType;         // +0x0c
    unsigned long m_Attributes; // +0x10 XPhysicalAlloc protect flags
};

// Size 0x0c. Everything is decoded from the XALLOC_ATTRIBUTES dword.
class cMemoryAttributes_XTL : public cMemoryAttributes
{
public:
    virtual eMemoryAttributeType AttributeType() const;   // retail 82380428
    virtual unsigned int Alignment() const;               // retail 82380490 (todo)
    virtual eMemoryPool MemoryPool() const;               // retail 823805B0
    virtual unsigned long ContiguousAttributes() const;   // retail 823805D0 (todo)
    virtual bool Zero() const;                            // retail 82380750
    virtual eMemType MemoryType() const;                  // retail 82380430
    virtual eMemType_XTL XTLMemoryType() const;           // retail 82380630 (todo)
    virtual void WriteHeader(cMemoryHeader* pHeader) const; // retail 82380438

private:
    unsigned long m_Attributes; // +0x08 XALLOC_ATTRIBUTES
};

// Size 0x38. Holds all three attribute kinds side by side; m_AttributeType picks the live one.
class cMemoryBlock
{
public:
    explicit cMemoryBlock(const cMemoryAttributes_Normal& attrs)
        : m_AttributeType(eMemoryAttributeType_Normal), m_Attributes_Normal(attrs) {} // m_pMemoryAligned is left unset

    void Allocate();                       // retail 82380A78
    void AllocatePhysical();               // retail 823808C8
    unsigned char* MemoryUser() const { return m_pMemoryAligned + kMemoryHeaderSize; }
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

} // namespace Fun_Runtime

// Retail 82381650 (1500 callers). Callers pass __FILE__/__LINE__ even in Final; only Release uses them.
void* operator new(size_t nSize, eMemType memType, const char* pFile, int nLine);

#endif // MEMORY_H
