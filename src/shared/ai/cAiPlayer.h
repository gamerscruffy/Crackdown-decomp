// z:/rtw/depts/prog/libraries/shared/ai/cAiPlayer.h (partial). Class ID 5, size 0xC80, derives cCharacterEntityIF (0xAB0).
// Only what the cTeam code reads is modelled; the rest of 0xAB0..0xC80 is filler (the class derives a modelled base,
// so the gaps are plain unknown ranges). CD2 keeps who-hurt-me in a 4-entry AIDamageCache; CD1 keeps linked lists
// (PROVISIONAL names) of damage records keyed by the other character's safe pointer.
#ifndef CAIPLAYER_H
#define CAIPLAYER_H

#include "ai/cCharacterEntityIF.h"

class cGameBase;
extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)

// PROVISIONAL name, 0x14 bytes: a std::list-style container of damage records (+0 proxy, +4 sentinel node, +8 size,
// +0xC capacity). A node is {next, prev, record}; the record is {vptr, safe pointer (key at +0x10), float}.
class cDamageRecordList
{
public:
    // retail 8217AA80 (no row in functions.csv, declared only): linear search by the key pointer (a character's
    // cGameBase + 0x20). Returns the record or 0; the damage float is at record + 0x18.
    void* Find(void* pKey);
    unsigned char m_Unknown00[0x14];
};

class cAiPlayer : public cCharacterEntityIF
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F968
    // retail 821491A0. Builds the class descriptor on first use: class ID 5, size 0xC80.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213FA58 (no .pdata)

    unsigned char m_UnknownAB0[0xBC8 - 0xAB0];
    cDamageRecordList m_DamageCaused;      // +0xBC8 PROVISIONAL name: damage others did to this one (8216DA28, 8216F278)
    unsigned char m_UnknownBDC[0xC80 - 0xBDC];
};

#endif // CAIPLAYER_H
