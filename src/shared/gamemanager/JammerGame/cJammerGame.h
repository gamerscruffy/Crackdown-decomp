// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.h (part; the game type itself is not decompiled yet)
#ifndef CJAMMERGAME_H
#define CJAMMERGAME_H

#include "../cGamePrototype.h"

class cJammerGame
{
public:
    // retail 82387DB8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cJammerGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cJammerGame, 41)

#endif // CJAMMERGAME_H
