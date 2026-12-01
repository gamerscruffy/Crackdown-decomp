// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.h (part; the game type itself is not decompiled yet)
#ifndef CJAMMERGAME_H
#define CJAMMERGAME_H

#include "fundamental/cClass.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cJammerGame
{
public:
    // retail 8238D848. Builds the class descriptor on first use: class ID 264, size 0x2D0.
    static Fun_Runtime::cClass* RetClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387E48 (no .pdata)
    // retail 82387DB8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cJammerGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cJammerGame, 41)

#endif // CJAMMERGAME_H
