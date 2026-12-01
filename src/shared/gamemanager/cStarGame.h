// z:\rtw\depts\prog\libraries\shared\gamemanager\cStarGame.h (part; the game type itself is not decompiled yet)
#ifndef CSTARGAME_H
#define CSTARGAME_H

#include "cGamePrototype.h"

class cStarGame
{
public:
    // retail 82387B58. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cStarGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cStarGame, 37)

#endif // CSTARGAME_H
