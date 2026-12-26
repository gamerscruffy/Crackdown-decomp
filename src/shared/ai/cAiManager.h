// z:\rtw\depts\prog\libraries\shared\ai\cAiManager.h (part)
// cAiManager: the AI singleton entity (class ID 1514, size 0x248, base cNonGameBase). Only what other AI code reads
// is modelled: the constructor 821456C0 stores this in ms_pInstance and builds the random generator at +0x23C.
#ifndef CAIMANAGER_H
#define CAIMANAGER_H

#include <vector>
#include "gameobjectmanager/cNonGameBase.h"
#include "fundamental/cRandGen.h"
#include "fundamental/Vector.h"
#include "fundamental/cLinkedListItem.h"

class cAiPlayer;

// PROVISIONAL name: a node of the AI manager's NPC list.
struct cAiManagerNPCNode : public Fun_Runtime::cLinkedListItem
{
    cAiManagerNPCNode() : m_pNPC(0) { m_pNext = this; m_pPrev = this; }

    cAiPlayer* m_pNPC; // +0x0C
};

// PROVISIONAL name: the Kynapse object the manager holds at +0x140; declared only.
class cAiKynapseHandle
{
public:
    __declspec(noinline) bool TryAdd();    // retail 82A6F2A8 PROVISIONAL name
    __declspec(noinline) bool TryRemove(); // retail 82A6F2D8 PROVISIONAL name
    unsigned char Add();    // retail 82A1A428 PROVISIONAL name; declared only (Kynapse)
    unsigned char Add(void* pObject); // retail 82A1A428; this caller passes its object through r4
    unsigned char Remove(void* pObject); // retail 82A1A3B0; the obstacle holder passes its object through r4
    unsigned char Remove(); // retail 82A1A3B0 PROVISIONAL name; declared only (Kynapse)
};

// PROVISIONAL names: an object the pool below hands out, and its pool slot.
class cAiPoolObject
{
public:
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Reset();                       // +0x0C
    unsigned char m_Unknown04[0x20 - 0x04];
    void* m_pOwner;                             // +0x20
};
struct sAiPoolSlot
{
    cAiPoolObject* m_pObject; // +0x00
    bool m_bUsed;             // +0x04
};

// PROVISIONAL name: pool at cAiManager+0x1B8 that owns the AI-side objects (type 3 = door/obstacle link).
class cAiObjectPool
{
public:
    void* Create(int nType, void* pOwner);   // retail 8215A378 PROVISIONAL name
    void Release(int nType, void* pObject);  // retail 8215A430 PROVISIONAL name
    // PROVISIONAL name: reads the pool sizes' object names from the AI config node and creates the objects (retail 8215A080).
    void InitFromConfig(void* pConfigNode);
    unsigned char m_Unknown00[0x5C];
    unsigned int m_nBots;                    // +0x5C PROVISIONAL names for the five counts (type 0 = agents/bots)
    unsigned int m_nPlayers;                 // +0x60
    unsigned int m_nObstacles;               // +0x64
    unsigned int m_nPathObjects;             // +0x68
    unsigned int m_nThreats;                 // +0x6C
    std::vector<sAiPoolSlot> m_aSlots[5];    // +0x70 one per type; 0 bots, 1 players, 2 obstacles, 3 path objects, 4 threat objects
};

class cScriptTypeRegistration;
class cAiManager : public cNonGameBase
{
public:
    const char* RetName() const; // retail 82140B60 (non-virtual here: the base chain is unmodelled)
    cAiManager(const RWS::CAttributePacket& attr); // retail 821456C0
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82146E10
    virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr); // retail 821459B8 (creates the AI sub-managers)
    virtual Fun_Runtime::RetVal Term(); // retail 82146728

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82140AF8
    // retail 82144EA0. Builds the class descriptor on first use: class ID 1514, size 0x248.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82140B70 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82140B80 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82140BF0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAAEF0 PROVISIONAL name. Declared only.

    // Script methods (names from the registration 82144F48; no .pdata).
    void* RetCurrentEvent() const; // retail 82140C00: script "RetCurrentEvent"; reads field +0x21F8 of the object at +0x1CC (unmodelled)
    int Rand(int nMin, int nMax);       // retail 82140C10: nMin..nMax inclusive
    unsigned int RandMax(unsigned int nMax); // retail 82140C58: 0..nMax-1
    float FRand(float fMin, float fMax); // retail 82140C90
    float FRandMax(float fMax);          // retail 82140CE0

    cAiPlayer* RetAiPlayerByName(const char* pName) const; // retail 82147850
    bool AddToKynapse();                                   // retail 82147760 PROVISIONAL name
    bool RemoveFromKynapse();                              // retail 821477D8 PROVISIONAL name
    // retail 821478E0 PROVISIONAL name: spawns a vehicle and a driver for it, then runs pScriptName on the driver.
    cNonGameBase* SpawnVehicleWithDriver(const void* pLocation, const char* pVehicleName, const char* pDriverName,
                                         const char* pScriptName, int nUnknownA, void* pMission, bool bUnknownB);
    // retail 82147E00, script "SpawnAiVehicleAtPos".
    cNonGameBase* SpawnAiVehicleAtPos(const char* pVehicleName, const char* pScriptName,
                                      const Fun_Runtime::Vec3* pPosition, const Fun_Runtime::Vec3* pDirection,
                                      bool bUnknown);
    // retail 82147EB8, script "SpawnAiVehicleAtPositionAndDirection".
    cNonGameBase* SpawnAiVehicleAtPositionAndDirection(const char* pVehicleName, const char* pScriptName,
                                                       Fun_Runtime::Vec3 vecPosition, void* pMission, float fSpeed,
                                                       Fun_Runtime::Vec3 vecDirection, const char* pDriverName,
                                                       bool bUnknown);
    // retail 821485F8, script "SummonAIVehicleAtPos": summons on a road node near vecPosition.
    bool SummonAIVehicleAtPos(Fun_Runtime::Vec3 vecPosition);
    // retail 821484D0 PROVISIONAL name: spawns the generic street vehicle and driver at a road node.
    bool SummonAiVehicleAtNode(int nNode, void* pMission, float fSpeed);
    int RetNumLivingNPCs() const;                          // retail 821476D0
    void SetMaxActiveAIGrenades(int nMax);                  // retail 82148C60 (script)
    void SetMinTimeBetweenAIGrenadeThrows(float fTime);     // retail 82148C68 (script)
    int RetNumNPCs() const;                                // retail 82147730 (script "RetNumNPCs")
    bool IsCoop();                                         // retail 82146A80 (script)
    static cAiManager* RetAiManager();                      // retail 82133F48 (script)
    void SetMaxPersistentEnforcerPeacekeeperCars(int nMax); // retail 82148C70 (script)

    int m_Unknown100;              // +0x100
    cAiManagerNPCNode m_Unknown104; // +0x104 a second list head
    cAiManagerNPCNode m_NPCs;       // +0x114 PROVISIONAL name: list head
    int m_nNumAdded;               // +0x124 PROVISIONAL name: counts what Add/Remove let through
    int m_nNumObstacles;           // +0x128 PROVISIONAL name: counts obstacle links added through the handle
    unsigned char m_Unknown12C[0x140 - 0x12C];
    cAiKynapseHandle* m_pHandle;   // +0x140 PROVISIONAL name
    unsigned char m_Unknown144[0x155 - 0x144];
    bool m_bUnknown155;            // +0x155
    unsigned char m_Unknown156[0x1B8 - 0x156];
    cAiObjectPool* m_pObjects;     // +0x1B8 PROVISIONAL name: creates/destroys the AI-side object a prop registers
    unsigned char m_Unknown1BC[0x23C - 0x1BC];
    cRandGen m_RandGen;            // +0x23C PROVISIONAL name (cTeam::RetRandomTeamMember draws from it)
    unsigned char m_Unknown244[4]; // +0x244

    static cAiManager* ms_pInstance; // retail 82DE2368, PROVISIONAL name
};

#endif // CAIMANAGER_H
