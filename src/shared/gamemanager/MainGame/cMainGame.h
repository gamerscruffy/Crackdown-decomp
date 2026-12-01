// z:\rtw\depts\prog\libraries\shared\gamemanager\MainGame\cMainGame.h (part; the game type itself is not decompiled yet)
#ifndef CMAINGAME_H
#define CMAINGAME_H

#include "../cGamePrototype.h"

class cMainGame
{
public:
    // retail 8238F5F0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cMainGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cMainGame, 31)

#endif // CMAINGAME_H
