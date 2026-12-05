// z:\rtw\depts\prog\libraries\shared\gamemanager\cSphereGame.h (part; the game type itself is not decompiled yet)
#ifndef CSPHEREGAME_H
#define CSPHEREGAME_H

#include "fundamental/cClass.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cSphereGame
{
public:
    // retail 8238CEC8. Builds the class descriptor on first use: class ID 263, size 0x380.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387D18 (no .pdata)
    // retail 82387C88. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cSphereGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cSphereGame, 49)

#endif // CSPHEREGAME_H
