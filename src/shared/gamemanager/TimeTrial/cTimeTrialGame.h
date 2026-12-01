// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.h (part; the game type itself is not decompiled yet)
#ifndef CTIMETRIALGAME_H
#define CTIMETRIALGAME_H

#include "../cGamePrototype.h"

class cTimeTrialGame
{
public:
    // retail 8238FA80. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cTimeTrialGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cTimeTrialGame, 31)

#endif // CTIMETRIALGAME_H
