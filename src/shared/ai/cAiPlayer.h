// z:/rtw/depts/prog/libraries/shared/ai/cAiPlayer.h (partial). Class ID 5, size 0xC80, derives cCharacterEntityIF (0xAB0).
// Only what the cTeam code reads is modelled; the rest of 0xAB0..0xC80 is filler (the class derives a modelled base,
// so the gaps are plain unknown ranges). CD2 keeps who-hurt-me in a 4-entry AIDamageCache; CD1 keeps linked lists
// (PROVISIONAL names) of damage records keyed by the other character's safe pointer.
#ifndef CAIPLAYER_H
#define CAIPLAYER_H

#include "ai/cCharacterEntityIF.h"
#include "ai/cAIMemory.h"

class cGameBase;
extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)

class cAiPlayer : public cCharacterEntityIF
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F968
    // retail 821491A0. Builds the class descriptor on first use: class ID 5, size 0xC80.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213FA58 (no .pdata)
    float RecallDamageCaused(cGameBase* pAttacker);            // retail 8214BE50 PROVISIONAL name
    void RememberDamage(cGameBase* pAttacker, float fDamage); // retail 8214BEB0 PROVISIONAL name

    unsigned char m_UnknownAB0[0xBC8 - 0xAB0];
    cAIMemory<cAIDamageRecord> m_DamageCaused;  // +0xBC8 PROVISIONAL name: damage others did to this one (8216DA28, 8216F278)
    cAIMemory<cAIMemoryRecord> m_MemoryBDC;     // +0xBDC PROVISIONAL name (filled by 8214BF30)
    cAIMemory<cAIMemoryRecord> m_MemoryBF0;     // +0xBF0 PROVISIONAL name (filled by 8214C080)
    unsigned char m_UnknownC04[0xC80 - 0xC04];
};

#endif // CAIPLAYER_H
