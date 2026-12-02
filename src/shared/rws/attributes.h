// PROVISIONAL: the part of RenderWare Studio's attribute framework (RWS::CAttributeHandler) that the
// decompiled code needs so far. Layout from retail 82393830 (cObjectPrototype's constructor clears
// +0x04..+0x14 after the vptr); Burn's CAttributeHandler is 0x18 bytes as well. Virtual order unknown
// beyond the destructor.
#ifndef RWS_ATTRIBUTES_H
#define RWS_ATTRIBUTES_H

#include "fundamental/result.h"

namespace RWS
{

// Burn: RWS::RWSGUID (16 bytes).
struct RWSGUID
{
    unsigned int m_Data[4];
};

class CAttributePacket
{
public:
    RWSGUID GetInstanceId() const; // retail 8213BC38 (no .pdata; Burn 0x8248B868), hidden return pointer in r3
};

class CAttributeHandler
{
public:
    // Retail's base constructor stores the vtable 82075144 and clears words 1..5 (cNonGameBase ctor 823988F0).
    CAttributeHandler() : m_Unknown04(0)
    {
        m_InstanceId.m_Data[0] = m_InstanceId.m_Data[1] = m_InstanceId.m_Data[2] = m_InstanceId.m_Data[3] = 0;
    }
    virtual ~CAttributeHandler();
    // Vtable layout from retail 82075144 (the base vtable) and the vtables of its derived classes: ten slots
    // (offsets 0x00..0x24); the derived classes' own virtuals start at +0x28.
    virtual void Virtual_04(); // PROVISIONAL name: purpose not yet identified (Burn: HandleAttributes(attr)?)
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

#endif // RWS_ATTRIBUTES_H
