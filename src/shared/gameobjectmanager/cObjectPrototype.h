// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cObjectPrototype.h
// PROVISIONAL stand-in until gameobjectmanager is decompiled. GOM::cObjectPrototype (Burn: size 0x70, bases
// RWS::CAttributeHandler +0x00 and ResourceManager::cStreamingResourceClient +0x18); CD1's is 0x70 too
// (the game prototype's first own member is at +0x70, retail 8238B4F0).
// retail: constructor 82393830 (this, packet, bool), destructor 82393738.
#ifndef GOM_COBJECTPROTOTYPE_H
#define GOM_COBJECTPROTOTYPE_H

#include "rws/attributes.h"
#include "fundamental/cClass.h"

namespace ResourceManager
{
// Vtable retail 820BF55C (first slot 82393E40). +0x1c and +0x20 start as the float at 82C3E590.
class cStreamingResourceClient
{
public:
    virtual ~cStreamingResourceClient();

    unsigned int m_Unknown04; // +0x04
    unsigned int m_Unknown08; // +0x08
};
} // namespace ResourceManager

namespace GOM
{

class cObjectPrototype : public RWS::CAttributeHandler, public ResourceManager::cStreamingResourceClient
{
public:
    cObjectPrototype(const RWS::CAttributePacket& attr, bool bUnknown); // retail 82393830
    virtual ~cObjectPrototype();                                       // retail 82393738

    unsigned char m_Unknown24[0x34 - 0x24]; // Burn: resources, local AABB
    const char* m_pName;                    // +0x34 PROVISIONAL name: cNonGameBase::RetProtoTypeName returns it
    const Fun_Runtime::cClass* m_pClass;    // +0x38 PROVISIONAL name: the class of the objects it spawns (cGameObjectManager matches it against the factories)
    unsigned char m_Unknown3C[0x45 - 0x3C]; // Burn: flags
    // PROVISIONAL name. Resource state bits tested by cNonGameBase::EnterPhysicalState (bit 0 = physical
    // resources loaded) and EnterRenderableState (bits 1..3 = renderable resources loaded).
    unsigned char m_nResourceFlags;         // +0x45
    unsigned char m_Unknown46[0x70 - 0x46];
};

// PROVISIONAL name: the prototype class of cNonGameBase.cpp (vtable retail 820A1860). Retail 82399FC8
// constructs it (cObjectPrototype with a global flag, copies the packet's GUID to +0x08, registers itself
// at 82DE267C through 823918F0); its destructor is inline (vptr reset, then 82393738). No own members.
class cNonGameBasePrototype : public cObjectPrototype
{
public:
    cNonGameBasePrototype(const RWS::CAttributePacket& attr); // retail 82399FC8 (not decompiled yet)
    virtual ~cNonGameBasePrototype() {}                       // inline: retail resets the vptrs first
};

} // namespace GOM

#endif // GOM_COBJECTPROTOTYPE_H
