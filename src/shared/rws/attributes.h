// PROVISIONAL: the part of RenderWare Studio's attribute framework (RWS::CAttributeHandler) that the
// decompiled code needs so far. Layout from retail 82393830 (cObjectPrototype's constructor clears
// +0x04..+0x14 after the vptr); Burn's CAttributeHandler is 0x18 bytes as well. Virtual order unknown
// beyond the destructor.
#ifndef RWS_ATTRIBUTES_H
#define RWS_ATTRIBUTES_H

namespace RWS
{

class CAttributePacket;

class CAttributeHandler
{
public:
    virtual ~CAttributeHandler();

    unsigned int m_Unknown04;    // +0x04
    unsigned int m_InstanceId[4]; // +0x08 (the GUID GOM's cNonGameBase prototype copies from the packet)
};

} // namespace RWS

#endif // RWS_ATTRIBUTES_H
