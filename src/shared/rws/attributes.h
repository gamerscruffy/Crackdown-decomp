// PROVISIONAL: the part of RenderWare Studio's attribute framework (RWS::CAttributeHandler) that the
// decompiled code needs so far. Layout from retail 82393830 (cObjectPrototype's constructor clears
// +0x04..+0x14 after the vptr); Burn's CAttributeHandler is 0x18 bytes as well. Virtual order unknown
// beyond the destructor.
#ifndef RWS_ATTRIBUTES_H
#define RWS_ATTRIBUTES_H

#include "fundamental/result.h"
#include <functional>

namespace Fun_Runtime { class Vec3; }

namespace RWS
{

// Burn: RWS::RWSGUID (16 bytes).
struct RWSGUID
{
    unsigned int m_Data[4];

    void Clear() { m_Data[0] = 0; m_Data[1] = 0; m_Data[2] = 0; m_Data[3] = 0; } // CD2's inline

    bool operator==(const RWSGUID& other) const
    {
        return m_Data[0] == other.m_Data[0] && m_Data[1] == other.m_Data[1] && m_Data[2] == other.m_Data[2] &&
               m_Data[3] == other.m_Data[3];
    }
};

// Burn's hash functor for GUID-keyed Fun_Runtime::cHashTables: the last word of the GUID (retail 8239B628 reads +0x0c).
struct RWSGUIDhash
{
    unsigned int operator()(const RWSGUID& guid) const { return guid.m_Data[3]; }
};

// PROVISIONAL layout from the walkers in retail 82393BB0 / 82394600 / 82397C80: a packet is its first entry, and an entry
// points to the next one by a relative offset (0 ends the list). Type 0 entries refer to a resource by GUID (+0x08,
// little-endian in the stream), type 1 entries carry a 16-bit fixed point value.
class CAttributePacket
{
public:
    RWSGUID GetInstanceId() const; // retail 8213BC38 (no .pdata; Burn 0x8248B868), hidden return pointer in r3

    int m_nNextOffset;             // +0x00 bytes to the next entry; 0 at the end of the list
    int m_nType;                   // +0x04
    unsigned int m_Data[1];        // +0x08 the entry's payload
};

// PROVISIONAL name: the cursor the packet walkers use (retail keeps {entry, owner tag string} in a local and calls
// 8270E378(&cursor, 0) to start and 8270E378(&cursor, 1) after stepping to the next entry; the tag is "CSystemCommands"
// in the prototype code).
struct CAttributeCursor
{
    const CAttributePacket* m_pEntry;
    const char* m_pTag;
    void Step(unsigned int nStep); // retail 8270E378
    // RWS CAttributeCommandIterator::IsFinished (inline in CD2): the walk ends at the zero-size terminator chunk.
    bool IsFinished() const { return m_pEntry->m_nNextOffset == 0; }
};

// PROVISIONAL name for retail 82711D98: the payload of the attribute block called pName ("INFO" for a prototype's bounds), or 0.
const void* FindAttributeBlock(const CAttributePacket& attr, const char* pName);

// PROVISIONAL name for retail 8239DD08 (+ the stream set-up 8239BE78/8239BF58): the text form of a GUID, at most 0x31 characters.
void FormatGuid(char* pBuffer, const RWSGUID& guid);

class CResource;
// PROVISIONAL name for retail 822834D0: the entry's payload as a vector.
Fun_Runtime::Vec3 ReadEntryVector(const CAttributePacket& entry);
// PROVISIONAL names for retail 821EBAB8 (reads the entry's GUID, byte-swapping each word) and 82712858 (looks a resource
// up in the global GUID hash table; 0 if it is not loaded).
RWSGUID ReadEntryGuid(const CAttributePacket& entry);
CResource* FindResourceByGuid(const RWSGUID& guid);

class CAttributeHandler
{
public:
    // Retail's base constructor stores the vtable 82075144 and clears words 1..5 (cNonGameBase ctor 823988F0).
    CAttributeHandler() : m_Unknown04(0)
    {
        m_InstanceId.Clear();
    }
    virtual ~CAttributeHandler();
    // Vtable layout from retail 82075144 (the base vtable) and the vtables of its derived classes: ten slots
    // (offsets 0x00..0x24); the derived classes' own virtuals start at +0x28.
    virtual void HandleAttributes(const CAttributePacket& attr); // +0x04 Burn's name (cSkidMarks overrides it with its attribute parser 825B0FA8)
    virtual void Virtual_08(); // PROVISIONAL name
    virtual void Virtual_0C(); // PROVISIONAL name
    virtual void Virtual_10(); // PROVISIONAL name
    virtual Fun_Runtime::RetVal Init(const CAttributePacket& attr); // +0x14
    virtual Fun_Runtime::RetVal Term();                              // +0x18
    virtual bool EnterPhysicalState();                               // +0x1C
    virtual void Virtual_20(); // PROVISIONAL name
    virtual void Virtual_24(); // PROVISIONAL name

    unsigned int m_Unknown04;    // +0x04
    RWSGUID m_InstanceId;        // +0x08 (the GUID GOM's cNonGameBase prototype copies from the packet)
};

} // namespace RWS

// Reads a little-endian integer attribute.
inline unsigned int SwapU32(const void* pData)
{
    unsigned int n = *static_cast<const unsigned int*>(pData);
    return (n << 24) | ((n << 8) & 0x00FF0000) | ((n >> 8) & 0x0000FF00) | (n >> 24);
}

// Reads a little-endian float attribute through an integer swap.
inline float SwapFloat(const void* pData)
{
    union { float f; unsigned int n; } u;
    u.f = *static_cast<const float*>(pData);
    u.n = (u.n << 24) | ((u.n << 8) & 0x00FF0000) | ((u.n >> 8) & 0x0000FF00) | (u.n >> 24);
    return u.f;
}

#endif // RWS_ATTRIBUTES_H
