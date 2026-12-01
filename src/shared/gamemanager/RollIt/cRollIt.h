// z:\rtw\depts\prog\libraries\shared\gamemanager\RollIt\cRollIt.h (part; the game type itself is not decompiled yet)
#ifndef CROLLIT_H
#define CROLLIT_H

#include "../cGamePrototype.h"

class cRollIt
{
public:
    // retail 82387FA8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cRollIt.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cRollIt, 38)

#endif // CROLLIT_H
