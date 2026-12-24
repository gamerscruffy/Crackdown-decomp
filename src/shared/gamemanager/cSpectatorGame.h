// z:\rtw\depts\prog\libraries\shared\gamemanager\cSpectatorGame.h (part; the game type itself is not decompiled yet)
#ifndef CSPECTATORGAME_H
#define CSPECTATORGAME_H

#include <new>
#include "fundamental/cClass.h"
#include "cGameManager.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cSpectatorGame : public cGameManager
{
public:
    virtual ~cSpectatorGame(); // retail 8238CA28 (deleting)
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cSpectatorGame(const RWS::CAttributePacket& attr) : cGameManager(attr) {}
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    // retail 8238C980. Builds the class descriptor on first use: class ID 261, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387880 (no .pdata)
    // retail 823877F0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cSpectatorGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cSpectatorGame, 30)

#endif // CSPECTATORGAME_H
