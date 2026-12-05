// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.h (part; the game type itself is not decompiled yet)
#ifndef CJAMMERGAME_H
#define CJAMMERGAME_H

#include "fundamental/cClass.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "../cGameManager.h"

class cJammerGame : public cGameManager
{
public:
    // retail 8238D848. Builds the class descriptor on first use: class ID 264, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387E48 (no .pdata)
    // retail 82387DB8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cJammerGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    virtual Fun_Runtime::RetVal Term(); // +0x18 retail 8238D9B8

    // Two objects the game owns: Term terms and deletes them. Typed cNonGameBase (PROVISIONAL): the code only
    // shows Term at vtable +0x18 and a virtual destructor; what creates them is not decompiled yet.
    cNonGameBase* m_pObject2C0; // +0x2C0 PROVISIONAL name
    cNonGameBase* m_pObject2C4; // +0x2C4 PROVISIONAL name
    unsigned char m_Unknown2C8[0x2D0 - 0x2C8];
};

GAME_PROTOTYPE_FACTORY(cJammerGame, 41)

#endif // CJAMMERGAME_H
