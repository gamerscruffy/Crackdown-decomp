// z:\rtw\depts\prog\libraries\shared\ai\cAiManager.h (part)
// cAiManager: the AI singleton entity (class ID 1514, size 0x248, base cNonGameBase). Only what other AI code reads
// is modelled: the constructor 821456C0 stores this in ms_pInstance and builds the random generator at +0x23C.
#ifndef CAIMANAGER_H
#define CAIMANAGER_H

#include "gameobjectmanager/cNonGameBase.h"
#include "fundamental/cRandGen.h"
#include "fundamental/cLinkedListItem.h"

class cAiPlayer;

// PROVISIONAL name: a node of the AI manager's NPC list.
struct cAiManagerNPCNode : public Fun_Runtime::cLinkedListItem
{
    cAiManagerNPCNode() : m_pNPC(0) { m_pNext = this; m_pPrev = this; }

    cAiPlayer* m_pNPC; // +0x0C
};

class cAiManager : public cNonGameBase
{
public:
    cAiManager(const RWS::CAttributePacket& attr); // retail 821456C0
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82146E10

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82140AF8
    // retail 82144EA0. Builds the class descriptor on first use: class ID 1514, size 0x248.
    static Fun_Runtime::cClass* StaticCreateClass();

    // Script methods (names from the registration 82144F48; no .pdata).
    int Rand(int nMin, int nMax);       // retail 82140C10: nMin..nMax inclusive
    unsigned int RandMax(unsigned int nMax); // retail 82140C58: 0..nMax-1
    float FRand(float fMin, float fMax); // retail 82140C90
    float FRandMax(float fMax);          // retail 82140CE0

    cAiPlayer* RetAiPlayerByName(const char* pName) const; // retail 82147850
    int RetNumLivingNPCs() const;                          // retail 821476D0

    int m_Unknown100;              // +0x100
    cAiManagerNPCNode m_Unknown104; // +0x104 a second list head
    cAiManagerNPCNode m_NPCs;       // +0x114 PROVISIONAL name: list head
    unsigned char m_Unknown124[0x23C - 0x124];
    cRandGen m_RandGen;            // +0x23C PROVISIONAL name (cTeam::RetRandomTeamMember draws from it)
    unsigned char m_Unknown244[4]; // +0x244

    static cAiManager* ms_pInstance; // retail 82DE2368, PROVISIONAL name
};

#endif // CAIMANAGER_H
