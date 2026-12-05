// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.h (part; the game type itself is not decompiled yet)
#ifndef CTIMETRIALGAME_H
#define CTIMETRIALGAME_H

#include "fundamental/cClass.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cTimeTrialGame
{
public:
    // retail 8238FC20. Builds the class descriptor on first use: class ID 258, size 0x2E0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8238FB10 (no .pdata)
    // retail 8238FA80. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cTimeTrialGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cTimeTrialGame, 31)

#endif // CTIMETRIALGAME_H
