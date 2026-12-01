// z:\rtw\depts\prog\libraries\shared\gamemanager\cSphereGame.h (part; the game type itself is not decompiled yet)
#ifndef CSPHEREGAME_H
#define CSPHEREGAME_H

#include "cGamePrototype.h"

class cSphereGame
{
public:
    // retail 82387C88. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cSphereGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cSphereGame, 49)

#endif // CSPHEREGAME_H
