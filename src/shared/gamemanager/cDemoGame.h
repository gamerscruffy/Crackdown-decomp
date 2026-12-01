// z:\rtw\depts\prog\libraries\shared\gamemanager\cDemoGame.h (part; the game type itself is not decompiled yet)
#ifndef CDEMOGAME_H
#define CDEMOGAME_H

#include "cGamePrototype.h"

class cDemoGame
{
public:
    // retail 823879A0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDemoGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cDemoGame, 38)

#endif // CDEMOGAME_H
