// z:\rtw\depts\prog\libraries\shared\gamemanager\RollIt\cRollIt.h (part; the game type itself is not decompiled yet)
#ifndef CROLLIT_H
#define CROLLIT_H

#include "fundamental/cClass.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cRollIt
{
public:
    // retail 8238E880. Builds the class descriptor on first use: class ID 265, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82388038 (no .pdata)
    // retail 82387FA8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cRollIt.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cRollIt, 38)

#endif // CROLLIT_H
