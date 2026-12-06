// z:\rtw\depts\prog\libraries\shared\ai\cAiManager.h (part)
// cAiManager: the AI singleton entity (class ID 1514, size 0x248, base cNonGameBase). Only what other AI code reads
// is modelled: the constructor 821456C0 stores this in ms_pInstance and builds the random generator at +0x23C.
#ifndef CAIMANAGER_H
#define CAIMANAGER_H

#include "gameobjectmanager/cNonGameBase.h"
#include "fundamental/cRandGen.h"

class cAiManager : public cNonGameBase
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82140AF8
    // retail 82144EA0. Builds the class descriptor on first use: class ID 1514, size 0x248.
    static Fun_Runtime::cClass* StaticCreateClass();

    // Script methods (names from the registration 82144F48; no .pdata).
    int Rand(int nMin, int nMax);       // retail 82140C10: nMin..nMax inclusive
    unsigned int RandMax(unsigned int nMax); // retail 82140C58: 0..nMax-1
    float FRand(float fMin, float fMax); // retail 82140C90
    float FRandMax(float fMax);          // retail 82140CE0

    unsigned char m_Unknown100[0x23C - 0x100];
    cRandGen m_RandGen;            // +0x23C PROVISIONAL name (cTeam::RetRandomTeamMember draws from it)
    unsigned char m_Unknown244[4]; // +0x244

    static cAiManager* ms_pInstance; // retail 82DE2368, PROVISIONAL name
};

#endif // CAIMANAGER_H
