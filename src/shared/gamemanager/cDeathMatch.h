// z:\rtw\depts\prog\libraries\shared\gamemanager\cDeathMatch.h (part; the game type itself is not decompiled yet)
#ifndef CDEATHMATCH_H
#define CDEATHMATCH_H

#include "cGamePrototype.h"

class cDeathMatch
{
public:
    // retail 82387640. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDeathMatch.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cDeathMatch, 34)

#endif // CDEATHMATCH_H
