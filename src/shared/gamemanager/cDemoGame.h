// z:\rtw\depts\prog\libraries\shared\gamemanager\cDemoGame.h (part; the game type itself is not decompiled yet)
#ifndef CDEMOGAME_H
#define CDEMOGAME_H

#include "fundamental/cClass.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cDemoGame
{
public:
    // retail 8238C078. Builds the class descriptor on first use: class ID 260, size 0x2D0.
    static Fun_Runtime::cClass* RetClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387A30 (no .pdata)
    // retail 823879A0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDemoGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cDemoGame, 38)

#endif // CDEMOGAME_H
