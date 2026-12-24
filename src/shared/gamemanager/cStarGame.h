// z:\rtw\depts\prog\libraries\shared\gamemanager\cStarGame.h (part; the game type itself is not decompiled yet)
#ifndef CSTARGAME_H
#define CSTARGAME_H

#include "fundamental/cClass.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "cGameManager.h"

// retail 830710C4, registered by cStarGame's constructor as "iMsgStarPicked".
extern RWS::CEventId iMsgStarPicked;

class cStarGame : public cGameManager
{
public:
    cStarGame(const RWS::CAttributePacket& attr); // retail 8238CB78
    virtual ~cStarGame(); // retail 8238CC68 (deleting)
    virtual const Fun_Runtime::cClass& RetClass() const; // before HandleEvents in the vtable
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg); // CEventHandler slot +0x14, retail 8238CD30
    virtual void Virtual_138(cNonGameBase* pObject); // +0x138 retail 8238CD98
    // retail 8238CAD0. Builds the class descriptor on first use: class ID 262, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387BE8 (no .pdata)
    // retail 82387B58. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cStarGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cStarGame, 37)

#endif // CSTARGAME_H
