// z:\rtw\depts\prog\libraries\shared\gamemanager\cSpectatorGame.h (part; the game type itself is not decompiled yet)
#ifndef CSPECTATORGAME_H
#define CSPECTATORGAME_H

#include "cGamePrototype.h"

class cSpectatorGame
{
public:
    // retail 823877F0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cSpectatorGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cSpectatorGame, 30)

#endif // CSPECTATORGAME_H
