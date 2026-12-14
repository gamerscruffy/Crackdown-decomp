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
#include "script/cScriptHost.h"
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
struct cMemoryBlock;
}

namespace Fun_Runtime
{
class Mtx;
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

// PROVISIONAL: the game manager singleton and its session, as far as the game object code reads them (cGameBase::SetHealth
// compares the session's +0x50 byte with the net info's +0x23; finished spawns copy it to the net info's +0x26).
struct sGameSessionPlaceholder
{
    unsigned char m_Unknown00[0x50];
    unsigned char m_nUnknown50;    // +0x50
};
struct sGameManagerPlaceholder
{
    unsigned char m_Unknown00[0x321];
    bool m_bUnknown321; // +0x321 cGameManager::Virtual_D8 tests it
    unsigned char m_Unknown322[0x328 - 0x322];
    sGameSessionPlaceholder* m_pSession; // +0x328
};
extern sGameManagerPlaceholder* g_pGameManager82DE3EA0; // retail 82DE3EA0 PROVISIONAL name
extern void* g_pHelicamBlocker;                         // retail 82DE3EA8 (defined with the debug console variables, cDebugConsoleCommands4.cpp)

// PROVISIONAL name and layout: what the pointer at cNonGameBase+0xC4 points to (net/replication state of the
// object). Only the bytes that cNonGameBase's own code touches are known (SetOwner copies +0x24 from the
// owner's, Term clears +0x40 and sets +0x1E).
struct sNetObjectInfo
{
    unsigned char m_Unknown00[0x1E];
    unsigned char m_Unknown1E; // +0x1E set to 1 by Term
    unsigned char m_Unknown1F[0x23 - 0x1F];
    unsigned char m_nUnknown23; // +0x23 PROVISIONAL name: compared with a byte of the game session (cGameBase::SetHealth)
    unsigned char m_Unknown24; // +0x24 copied from the owner's info by SetOwner
    unsigned char m_Unknown25;  // +0x25
    unsigned char m_nUnknown26; // +0x26 PROVISIONAL name: set from the game session's +0x50 byte when a spawn finishes (cManagerBase::Virtual_38)
    unsigned char m_Unknown27[0x30 - 0x27];
    unsigned int m_Unknown30;  // +0x30 low 16 bits are the unique ID AutoAssignUniqueID takes from the net info
    unsigned char m_Unknown34[0x40 - 0x34];
    unsigned int m_Unknown40;  // +0x40 cleared by Term
    unsigned char m_Unknown44[0x4C - 0x44];
    float m_fUnknown4C;        // +0x4C PROVISIONAL name: cManagerBase::TickUpdate adds the time step to it
};

// PROVISIONAL: three floats passed by value (retail Teleport 8239DAF0 receives it in r4/r5 and re-spills it).
struct sFloat3
{
    float x, y, z;
};

// Script-exposed wrappers (retail 8239DA90 and 8239DA28, registered by 82398350 as "RetCentre" and "RetLinearVelocity").
Fun_Runtime::Vec3 ScriptRetCentre(cNonGameBase* pObject);
Fun_Runtime::Vec3 ScriptRetLinearVelocity(cNonGameBase* pObject);

// The base at +0x20 is cScriptHost (its vtables 820A15DC/820A15F4 follow cScriptHost's 820C90B4 layout, the
// destructor calls ~cScriptHost 8255CF80, and the registrar 82B21798 records the inheritance); cNetRoleObject's
// 8-byte alignment puts it at +0x40.
extern Fun_Runtime::cClass* g_pClass_cNonGameBase; // retail 830747C8, defined in cNonGameBase.cpp

// Values from retail's script enum exposure "eGameImportance" (823987F8).
enum eGameImportance { nCritical, nHigh, nDefault, nLow };

class cNonGameBase : public RWS::CAttributeHandler,
                     public RWS::CEventHandler,
                     public cScriptHost,
                     public Network::cNetRoleObject
{
public:
    cNonGameBase(const RWS::CAttributePacket& attr); // retail 823988F0
    cNonGameBase();                                  // retail 823989F8
    virtual ~cNonGameBase();                         // retail 82398E60 (deleting 82398888)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8239DB88 
    // retail 823982A8. Builds the class descriptor on first use: class ID 1006, size 0x100.
    static Fun_Runtime::cClass* StaticCreateClass();
    virtual const Fun_Runtime::cClass& RetClass() const { return *g_pClass_cNonGameBase; } // retail 8213AC28 (no .pdata)
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const // retail 8213ABB8 (no .pdata)
    {
        return g_pClass_cNonGameBase->IsA(TestClass);
    }
    virtual unsigned int RetUniqueID() { return m_nUniqueID; } // CEventHandler slot +0x04 (vtable 820A15C4); retail 8213ACE8 (no .pdata)
    // cScriptHost slots (vtable 820A15DC).
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; } // +0x04 retail 8213ACD8 (no .pdata)
    virtual const char* RetName() const { return "Unnamed Non-Game Object"; } // +0x10 retail 8213ACC8 (no .pdata)
    // retail 82C3E620 PROVISIONAL name: filled by the static initialiser 82B218A8 (expose tables). Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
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
    virtual void Virtual_34(GOM::cObjectPrototype* pPrototype); // +0x34 (the last call of retail's spawn code 823926E0, with the prototype)
    virtual bool HandlePhysicalResources(GOM::cObjectPrototype* pPrototype); // +0x38
    virtual bool HandleRenderableResources(GOM::cObjectPrototype* pPrototype); // +0x3C
    virtual Fun_Runtime::RetVal Init(); // retail 82399280 // +0x40
    virtual Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 82398F38 // +0x44
    virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr); // +0x14, overrides CAttributeHandler's; retail 82399128. Declared after the new overloads: MSVC lays out one name's virtuals as a group
    virtual void Virtual_48(); // +0x48
    virtual void SetSpawner(Activity::cSpawnPointBase* pSpawner); // Term calls it with 0 // +0x4C
    virtual void Virtual_50(); // +0x50 PROVISIONAL name
    virtual void PreTickUpdate(float fTime); // +0x54 PROVISIONAL name (Burn's order; cManagerBase::PreTickUpdate calls it)
    virtual void TickUpdate(float fTime); // +0x58 PROVISIONAL name (cManagerBase::TickUpdate calls it)
    virtual void PostTickUpdate(float fTime); // +0x5C PROVISIONAL name (Burn's order, not seen called yet)
    virtual void PreRenderTickUpdate(float fTime); // +0x60 PROVISIONAL name (cManagerBase's iMsgPreRenderTick handler 8239A648 calls it; Burn has UpdateRenderMatrix here)
    virtual void Virtual_64(); // +0x64 PROVISIONAL name
    virtual void Virtual_68(); // +0x68 PROVISIONAL name
    virtual void Virtual_6C(); // +0x6C PROVISIONAL name
    virtual void Virtual_70(); // +0x70 PROVISIONAL name
    virtual void Virtual_74(); // +0x74 PROVISIONAL name
    virtual bool EnterRenderableState(); // retail 82399A10 // +0x78
    virtual void LeaveRenderableState(); // +0x7C Burn name (the slot after EnterRenderableState; cGameBase's 823963D8 clears the renderable flag)
    virtual void Virtual_80(cNonGameBase* pObject); // +0x80 PROVISIONAL name; retail 82399AE0 (no .pdata row) passes it up the owner chain
    virtual bool RetResourceState(); // +0x84 retail 82399B00 MATCH; PROVISIONAL name (slot position fits Burn RetResourceState; retail returns bool)
    virtual void Virtual_88(); // +0x88 PROVISIONAL name
    virtual unsigned int Virtual_8C(); // +0x8C PROVISIONAL name; returns a mask (cLODClump::RefreshGraphics tests bits 2/4/8: which LOD meshes the object uses)
    virtual Fun_Runtime::RetVal Virtual_90(const Fun_Runtime::Mtx* pLocation, GOM::cObjectPrototype* pPrototype); // +0x90 PROVISIONAL name; retail limbo manager 8239B0B0/8239B118 call it with the spawner's location and prototype
    virtual Fun_Runtime::RetVal Virtual_94(const Fun_Runtime::Mtx* pLocation); // +0x94 PROVISIONAL name; retail 823995C0. Passes its argument to Virtual_AC, which retail's spawn code (823926E0) feeds with the spawner's location matrix, so it is a Mtx*, not Burn's cSpawner
    virtual Fun_Runtime::RetVal TermForReuse(); // +0x98; name from Ruffking's PDB, retail 82399580 just calls Term and returns Ret_OK
    virtual void Virtual_9C(const Fun_Runtime::Mtx* pLocation); // +0x9C PROVISIONAL name; retail 823926E0 calls it with the spawner's location when it is not null (argument evidence: r4 still holds it)
    virtual void Virtual_A0(); // +0xA0 PROVISIONAL name
    virtual void ForcePosition(); // +0xA4 name from the script registration at 82398350 (thunk 8239DAE0 tail-jumps here); parameters unknown
    virtual void Virtual_A8(const sFloat3& vPosition); // +0xA8 PROVISIONAL name; Teleport 8239DAF0 forwards its position here
    virtual void Virtual_AC(const Fun_Runtime::Mtx* pLocation); // +0xAC PROVISIONAL name (called by Virtual_94 with its argument; the spawn code 823926E0 passes the location matrix or the identity)
    virtual void Virtual_B0(); // +0xB0 PROVISIONAL name
    virtual void Virtual_B4(); // +0xB4 PROVISIONAL name
    virtual Fun_Runtime::Vec3 Virtual_B8(); // +0xB8 PROVISIONAL name; the script wrapper RetCentre (8239DA90) returns its result
    virtual const Fun_Runtime::Vec3& Virtual_BC(); // +0xBC PROVISIONAL name; the script wrapper RetLinearVelocity (8239DA28) copies it
    virtual float RetSpeedSquared() const; // +0xC0 name from the script registration at 82398350 (thunk 8239D728; const no-arg overload, line 0x70)
    void Unknown82392140(); // retail 82392140, declared only
    virtual bool IsAlive(); // +0xC4 name from the script registration at 82398350 (thunk 8239D6A0)
    bool IsInsideAnyActivityVolume(); // retail 82399E88 (script name)
    virtual void Virtual_C8(); // +0xC8 PROVISIONAL name
    virtual void SetGameImportance(eGameImportance eImportance); // +0xCC name from the script registration at 82398350 (thunk 8239D6D8; one-arg overload)
    virtual eGameImportance RetGameImportance(); // +0xD0 name from the script registration at 82398350 (thunk 8239D738)
    virtual void Virtual_D4(); // +0xD4 PROVISIONAL name
    virtual Fun_Runtime::RetVal Virtual_D8(int nUniqueID); // +0xD8 PROVISIONAL name; retail 82399728, called by Init with m_nUniqueID
    virtual void Virtual_DC(); // +0xDC PROVISIONAL name
    virtual void Virtual_E0(); // +0xE0 PROVISIONAL name
    virtual void Virtual_E4(); // +0xE4 PROVISIONAL name
    virtual Fun_Runtime::RetVal Virtual_E8(); // +0xE8 PROVISIONAL name; returns through a hidden pointer (retail 82392058 calls it right after Term)
    virtual void Virtual_EC(); // +0xEC PROVISIONAL name
    virtual bool Virtual_F0(); // +0xF0 PROVISIONAL name (RetResourceState tests its result)
    virtual void Virtual_F4(); // +0xF4 PROVISIONAL name
    virtual void Virtual_F8(); // +0xF8 PROVISIONAL name
    virtual void Virtual_FC(); // +0xFC PROVISIONAL name
    virtual void Virtual_100(); // +0x100 PROVISIONAL name

    // Own members (retail offsets). Burn's list: m_pPrototype, m_pSpawner, m_nUniqueID, m_fPriority, flags,
    // m_pOwner, m_pFirstChild, m_pNextSibling, m_pSquad; CD1 orders them differently.
    GOM::cObjectPrototype* m_pPrototype;      // +0x98
    GOM::cMemoryBlock* m_pMemoryBlock;        // +0x9C PROVISIONAL name: the factory's block the object was built in (retail 823926E0 stores it; 82392058 sets its flag byte)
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
