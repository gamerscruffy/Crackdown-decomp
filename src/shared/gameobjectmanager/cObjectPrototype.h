// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cObjectPrototype.h
// PROVISIONAL stand-in until gameobjectmanager is decompiled. GOM::cObjectPrototype (Burn: size 0x70, bases
// RWS::CAttributeHandler +0x00 and ResourceManager::cStreamingResourceClient +0x18); CD1's is 0x70 too
// (the game prototype's first own member is at +0x70, retail 8238B4F0).
// retail: constructor 82393830 (this, packet, bool), destructor 82393738.
#ifndef GOM_COBJECTPROTOTYPE_H
#define GOM_COBJECTPROTOTYPE_H

#include "rws/attributes.h"
#include "fundamental/cClass.h"
#include "fundamental/cVector.h"
#include "fundamental/Vector.h"

namespace RWS
{
class CResource;
}

namespace RWS
{
class CResource;
}

namespace ResourceManager
{
// Vtable retail 820BF55C: six slots (82393E40, 82393FB0, 823947E8, 82394088, 82394358, 82394530), no destructor, like
// Burn's pure virtuals. Parameters are Burn's (eResourcesType etc. are not defined yet, so the signatures are left open).
// +0x1c and +0x20 of cObjectPrototype start as the float at 82C3E590.
class cStreamingResourceClient
{
public:
    virtual bool RequestResources(int nTypeBits, bool bForce); // +0x00 retail 82393E40
    virtual int CheckResources(int nTypeBits); // +0x04 retail 82393FB0
    virtual bool HasLoadedResources(unsigned char nMask);       // +0x08 retail 823947E8 PROVISIONAL signature: the byte at +0x2D masked by nMask is non-zero
    virtual void NotifyResourceUnload(RWS::CResource* pResource); // +0x0C retail 82394088 (written against the prototype at this - 0x18)
    virtual void NotifyResourceLoaded(RWS::CResource* pResource); // +0x10 retail 82394358
    virtual void ReCalculateResourceState(); // +0x14 retail 82394530

    float m_fStreamingPriority;       // +0x04 Burn's names; both start as the float at 82C3E590
    float m_fRenderStreamingPriority; // +0x08
};
} // namespace ResourceManager

namespace GOM
{

class cObjectPrototype : public RWS::CAttributeHandler, public ResourceManager::cStreamingResourceClient
{
public:
    typedef Fun_Runtime::cVector<RWS::CResource*, Fun_Runtime::cAllocator<RWS::CResource*, eMem_Game> > tResourceVec;

    cObjectPrototype(const RWS::CAttributePacket& attr, bool bUnknown); // retail 82393830
    virtual ~cObjectPrototype();                                       // retail 82393738
    virtual bool RequestResources(int nTypeBits, bool bForce);          // retail 82393E40 (PROVISIONAL parameter names)
    virtual bool HasLoadedResources(unsigned char nMask);               // retail 823947E8 (slot +0x08; PROVISIONAL parameter): any of the masked resource flag bits set
    virtual int CheckResources(int nTypeBits);                          // retail 82393FB0: the highest Virtual_0C value of the streamable resources the bits cover
    virtual void NotifyResourceUnload(RWS::CResource* pResource);       // retail 82394088 (slot +0x0C; retail's body is written against this - 0x18)
    virtual void NotifyResourceLoaded(RWS::CResource* pResource);       // retail 82394358
    virtual void ReCalculateResourceState();                            // retail 82394530 (the slot points straight at it: retail declares it in the streaming client with the resource list at +0xC); recomputes the resource flags
    void GenerateName(const RWS::CAttributePacket& attr);                // retail 82394600 PROVISIONAL name (not written yet): builds the name from the resource names
    void CollectResources(const RWS::CAttributePacket& attr);           // retail 82393BB0 PROVISIONAL name: keeps the resources the packet refers to that report true from slot +0x1C

    tResourceVec m_Resources;               // +0x24 (begin +0x28, end +0x2C); Burn: cResourcesVec, followed there by the local AABB
    const char* m_pName;                    // +0x34 PROVISIONAL name: cNonGameBase::RetProtoTypeName returns it
    const Fun_Runtime::cClass* m_pClass;    // +0x38 PROVISIONAL name: the class of the objects it spawns (cGameObjectManager matches it against the factories)
    const Fun_Runtime::cClass* m_pObjectClass; // +0x3C PROVISIONAL name: the class of the object built from it (its ID keys the spawn function table, retail 823935F8)
    float m_fUnknown40;                     // +0x40 PROVISIONAL name: from a type 1 attribute entry (16-bit fixed point / 65535)
    bool m_bUnknown44;                      // +0x44 the constructor's bool argument
    // PROVISIONAL name. Resource state bits tested by cNonGameBase::EnterPhysicalState (bit 0 = physical
    // resources loaded) and EnterRenderableState (bits 1..3 = renderable resources loaded).
    unsigned char m_nResourceFlags;         // +0x45
    unsigned char m_Unknown46[0x50 - 0x46];
    Fun_Runtime::Vec3 m_vBoundsMin;         // +0x50 PROVISIONAL names: local AABB (default -2..2, or the "INFO" block)
    Fun_Runtime::Vec3 m_vBoundsMax;         // +0x60
};

// retail 82393C90 PROVISIONAL name: the resource-type bit a resource's name stands for: "Phy_" 1, "Ren_LOD1".."Ren_LOD4"
// 2/4/8/0x10, any other "Ren_" name 0x1E, everything else 0x20 (retail compares the characters one by one).
unsigned int RetResourceTypeBit(RWS::CResource* pResource);

// retail 82393D80 PROVISIONAL name: true for 0x3F (every type), for equal bits, and for 0x1E (all LODs) against one of the
// LOD bits 2/4/8/0x10 or 0x1E itself.
bool DoesTypeBitCover(int nBits, int nOther);

// retail 82394490 PROVISIONAL name
void AdvanceToResourceEntry(RWS::CAttributeCursor* pCursor);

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
