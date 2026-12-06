// z:\rtw\depts\prog\libraries\shared\ai\cCharacterEntityIF.h (partial)
#ifndef CCHARACTERENTITYIF_H
#define CCHARACTERENTITYIF_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cMission;

class cCharacterEntityIF
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F2E0
    // retail 82151088. Builds the class descriptor on first use: class ID 1521, size 0xAB0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213F358 (no .pdata)

    void SetMission(cMission* pMission); // retail 82159F78 PROVISIONAL name

    // FILLER EXCEPTION (user-approved, session 93): the base chain cCharacterInterface (0x150) up to 0xAB0 is not
    // modelled and CD2's layout (0x540) differs, so everything before the first known field is filler.
    unsigned char m_Unknown00[0xA90];
    bool m_bMissionIsCMission;  // +0xA90 PROVISIONAL name: the mission is a cMission (IsA)
    cMission* m_pMission;       // +0xA94 PROVISIONAL name
};

#endif // CCHARACTERENTITYIF_H
