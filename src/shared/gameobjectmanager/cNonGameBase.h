// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cNonGameBase.h
// Base class of every GOM object (Burn: cNonGameBase, header cNonGameBase.h). Size 0x100 (RetClass: class ID
// 1006). Layout from the constructors 823988F0/823989F8, cNonGameBase::ConstructCommon (82398D50), the
// destructor 82398E60 and the vtables 820A14C0 (primary), 820A15C4, 820A15DC, 820A15F4, 820A15FC. CD1's layout
// differs from Burn's (its netrole base is 0x58 bytes and the own members start at +0x98).
// The primary vtable has 65 slots (0x104 bytes): CAttributeHandler's ten, then cNonGameBase's own. Only the
// slots with evidence have real names (Burn's PDB names where the retail code confirms them); the rest are
// PROVISIONAL Virtual_<offset> placeholders.
#ifndef CNONGAMEBASE_H
#define CNONGAMEBASE_H

#include "rws/attributes.h"
#include "rws/eventhandler.h"
#include "fundamental/cSafeDeletable.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "fundamental/cRegisteredClass.h"
#include "network/cNetRoleObject.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Vector.h"

class cNonGameBase;

namespace Activity
{
// Only the one member cNonGameBase::Term touches is known (Burn: Activity::cSpawnPointBase, cSpawnPointBase.h).
class cSpawnPointBase
{
public:
    unsigned char m_Unknown00[0x34];
    cNonGameBase* m_pObject; // +0x34 PROVISIONAL name (the cSpawnInfo.cpp assert string is L"m_pObject"); Term clears it
};
} // namespace Activity

namespace GOM
{
class cSpawner;
}

namespace AI
{
// PROVISIONAL: Burn's AI::Squad. cNonGameBase+0xB4 points at one; Term calls retail 822034C0 (cSpawnInfo.cpp) on it.
class Squad
{
public:
    void ReleaseFromObject(); // retail 822034C0 PROVISIONAL name
};
} // namespace AI

class cNonGameBase;

// PROVISIONAL name and layout: what the pointer at cNonGameBase+0xC4 points to (net/replication state of the
// object). Only the bytes that cNonGameBase's own code touches are known (SetOwner copies +0x24 from the
// owner's, Term clears +0x40 and sets +0x1E).
struct sNetObjectInfo
{
    unsigned char m_Unknown00[0x1E];
    unsigned char m_Unknown1E; // +0x1E set to 1 by Term
    unsigned char m_Unknown1F[0x24 - 0x1F];
    unsigned char m_Unknown24; // +0x24 copied from the owner's info by SetOwner
    unsigned char m_Unknown25[0x30 - 0x25];
    unsigned int m_Unknown30;  // +0x30 low 16 bits are the unique ID AutoAssignUniqueID takes from the net info
    unsigned char m_Unknown34[0x40 - 0x34];
    unsigned int m_Unknown40;  // +0x40 cleared by Term
};

// PROVISIONAL: three floats passed by value (retail Teleport 8239DAF0 receives it in r4/r5 and re-spills it).
struct sFloat3
{
    float x, y, z;
};

// Script-exposed wrappers (retail 8239DA90 and 8239DA28, registered by 82398350 as "RetCentre" and "RetLinearVelocity").
Fun_Runtime::Vec3 ScriptRetCentre(cNonGameBase* pObject);
Fun_Runtime::Vec3 ScriptRetLinearVelocity(cNonGameBase* pObject);

class cNonGameBase : public RWS::CAttributeHandler,
                     public RWS::CEventHandler,
                     public Fun_Runtime::cSafeDeletable,
                     public Fun_Runtime::cRegisteredClass,
                     public Network::cNetRoleObject
{
public:
    cNonGameBase(const RWS::CAttributePacket& attr); // retail 823988F0
    cNonGameBase();                                  // retail 823989F8
    virtual ~cNonGameBase();                         // retail 82398E60 (deleting 82398888)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8239DB88 
    // retail 823982A8. Builds the class descriptor on first use: class ID 1006, size 0x100.
    static Fun_Runtime::cClass* RetClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8239DB68 (no .pdata)

    virtual Fun_Runtime::RetVal Term(); // +0x18, overrides CAttributeHandler's; retail 823993C8
    virtual bool EnterPhysicalState(); // +0x1C, overrides CAttributeHandler's; retail 82399948

    void Teleport(sFloat3 vPosition); // retail 8239DAF0 (script name "Teleport")
    const char* RetProtoTypeName(); // retail 8239DB40 (script name "RetProtoTypeName")
    void ConstructCommon(); // retail 82398D50 (no .pdata)
    void AutoAssignUniqueID(); // inlined in retail's Init variants (Burn 82983940)
    void SetOwner(cNonGameBase* pOwner); // retail 82399B58

private:
    void AddChild(cNonGameBase* pChildToAdd);       // inlined into SetOwner in retail
    void RemoveChild(cNonGameBase* pChildToRemove); // retail 82399CE8 (no .pdata)

public:

    // Primary vtable, slots 0x28.. (CAttributeHandler's own ten end at +0x24).
    virtual void Virtual_28(); // +0x28
    virtual const char* RetName(); // retail vtable stub 8213AC38 returns "cNonGameBase" // +0x2C (RetProtoTypeName 8239DB40 falls back to it)
    virtual void Virtual_30(); // +0x30
    virtual void Virtual_34(); // +0x34
    virtual bool HandlePhysicalResources(GOM::cObjectPrototype* pPrototype); // +0x38
    virtual bool HandleRenderableResources(GOM::cObjectPrototype* pPrototype); // +0x3C
    virtual Fun_Runtime::RetVal Init(); // retail 82399280 // +0x40
    virtual Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 82398F38 // +0x44
    virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr); // +0x14, overrides CAttributeHandler's; retail 82399128. Declared after the new overloads: MSVC lays out one name's virtuals as a group
    virtual void Virtual_48(); // +0x48
    virtual void SetSpawner(Activity::cSpawnPointBase* pSpawner); // Term calls it with 0 // +0x4C
    virtual void Virtual_50(); // +0x50 PROVISIONAL name
    virtual void Virtual_54(); // +0x54 PROVISIONAL name
    virtual void Virtual_58(); // +0x58 PROVISIONAL name
    virtual void Virtual_5C(); // +0x5C PROVISIONAL name
    virtual void Virtual_60(); // +0x60 PROVISIONAL name
    virtual void Virtual_64(); // +0x64 PROVISIONAL name
    virtual void Virtual_68(); // +0x68 PROVISIONAL name
    virtual void Virtual_6C(); // +0x6C PROVISIONAL name
    virtual void Virtual_70(); // +0x70 PROVISIONAL name
    virtual void Virtual_74(); // +0x74 PROVISIONAL name
    virtual bool EnterRenderableState(); // retail 82399A10 // +0x78
    virtual void Virtual_7C(); // +0x7C PROVISIONAL name
    virtual void Virtual_80(); // +0x80 PROVISIONAL name
    virtual bool RetResourceState(); // +0x84 retail 82399B00 MATCH; PROVISIONAL name (slot position fits Burn RetResourceState; retail returns bool)
    virtual void Virtual_88(); // +0x88 PROVISIONAL name
    virtual void Virtual_8C(); // +0x8C PROVISIONAL name
    virtual void Virtual_90(); // +0x90 PROVISIONAL name
    virtual Fun_Runtime::RetVal Virtual_94(const GOM::cSpawner* pSpawnArgs); // +0x94 PROVISIONAL name (Burn's Init(cSpawner const*) is the likely owner); retail 823995C0
    virtual Fun_Runtime::RetVal TermForReuse(); // +0x98; name from Ruffking's PDB, retail 82399580 just calls Term and returns Ret_OK
    virtual void Virtual_9C(); // +0x9C PROVISIONAL name
    virtual void Virtual_A0(); // +0xA0 PROVISIONAL name
    virtual void ForcePosition(); // +0xA4 name from the script registration at 82398350 (thunk 8239DAE0 tail-jumps here); parameters unknown
    virtual void Virtual_A8(const sFloat3& vPosition); // +0xA8 PROVISIONAL name; Teleport 8239DAF0 forwards its position here
    virtual void Virtual_AC(const GOM::cSpawner* pSpawnArgs); // +0xAC PROVISIONAL name (called by Virtual_94 with its argument)
    virtual void Virtual_B0(); // +0xB0 PROVISIONAL name
    virtual void Virtual_B4(); // +0xB4 PROVISIONAL name
    virtual Fun_Runtime::Vec3 Virtual_B8(); // +0xB8 PROVISIONAL name; the script wrapper RetCentre (8239DA90) returns its result
    virtual const Fun_Runtime::Vec3& Virtual_BC(); // +0xBC PROVISIONAL name; the script wrapper RetLinearVelocity (8239DA28) copies it
    virtual void Virtual_C0(); // +0xC0 PROVISIONAL name
    virtual bool IsAlive(); // +0xC4 name from the script registration at 82398350 (thunk 8239D6A0)
    virtual void Virtual_C8(); // +0xC8 PROVISIONAL name
    virtual void SetGameImportance(); // +0xCC name from the script registration at 82398350 (thunk 8239D6D8); parameters unknown
    virtual void RetGameImportance(); // +0xD0 name from the script registration at 82398350 (thunk 8239D738); return type unknown
    virtual void Virtual_D4(); // +0xD4 PROVISIONAL name
    virtual Fun_Runtime::RetVal Virtual_D8(int nUniqueID); // +0xD8 PROVISIONAL name; retail 82399728, called by Init with m_nUniqueID
    virtual void Virtual_DC(); // +0xDC PROVISIONAL name
    virtual void Virtual_E0(); // +0xE0 PROVISIONAL name
    virtual void Virtual_E4(); // +0xE4 PROVISIONAL name
    virtual void Virtual_E8(); // +0xE8 PROVISIONAL name
    virtual void Virtual_EC(); // +0xEC PROVISIONAL name
    virtual bool Virtual_F0(); // +0xF0 PROVISIONAL name (RetResourceState tests its result)
    virtual void Virtual_F4(); // +0xF4 PROVISIONAL name
    virtual void Virtual_F8(); // +0xF8 PROVISIONAL name
    virtual void Virtual_FC(); // +0xFC PROVISIONAL name
    virtual void Virtual_100(); // +0x100 PROVISIONAL name

    // Own members (retail offsets). Burn's list: m_pPrototype, m_pSpawner, m_nUniqueID, m_fPriority, flags,
    // m_pOwner, m_pFirstChild, m_pNextSibling, m_pSquad; CD1 orders them differently.
    GOM::cObjectPrototype* m_pPrototype;      // +0x98
    unsigned int m_Unknown9C;                 // +0x9C
    cNonGameBase* m_pOwner;                   // +0xA0
    cNonGameBase* m_pFirstChild;              // +0xA4
    cNonGameBase* m_pNextSibling;             // +0xA8
    unsigned char m_UnknownAC;                // +0xAC
    unsigned char m_PadAD[3];                 // +0xAD
    Activity::cSpawnPointBase* m_pSpawner;    // +0xB0 (Term nulls the spawner's +0x34 and calls SetSpawner(0))
    AI::Squad* m_pSquad;                         // +0xB4 (Term releases it through 822034C0, then nulls it)
    unsigned char m_UnknownB8[3];             // +0xB8
    unsigned char m_nNGBFlags;                // +0xBB bit 0: physical state entered, bit 1: renderable state entered
    const Fun_Runtime::cClass* m_pSpawnableClass; // +0xBC PROVISIONAL name: class used to find the object's factory (null = the null class); cleared by the constructors
    int m_nUniqueID;                          // +0xC0
    sNetObjectInfo* m_pNetInfo;               // +0xC4
    unsigned int m_UnknownC8;                 // +0xC8
    Fun_Runtime::cSafeDeletablePointer<cNonGameBase> m_SafeDeletablePointerCC; // +0xCC (its pointer is at +0xD8)
    int m_UnknownDC;                          // +0xDC starts as -1
    int m_UnknownE0;                          // +0xE0 starts as 2
    float m_fUnknownE4;                       // +0xE4
    float m_fUnknownE8;                       // +0xE8
    unsigned char m_UnknownEC;                // +0xEC
    unsigned char m_UnknownED[3];             // +0xED
    unsigned int m_UnknownF0;                 // +0xF0 cleared by Term
    unsigned int m_nPersistenceFlags;         // +0xF4 PROVISIONAL name: bit i = held by Activity persistence controller i; Term releases and clears
    unsigned char m_UnknownF8;                // +0xF8 cleared by Term
    unsigned char m_UnknownF9[0x100 - 0xF9];  // +0xF9
};

#endif // CNONGAMEBASE_H
