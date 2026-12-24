// z:\rtw\depts\prog\libraries\shared\gamemanager\MainGame\cMainGame.h (part; the game type itself is not decompiled yet)
#ifndef CMAINGAME_H
#define CMAINGAME_H

#include <new>
#include "fundamental/cClass.h"
#include "../cGameManager.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cMainGame : public cGameManager
{
public:
    virtual ~cMainGame(); // retail 8238F7C8 (deleting)
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cMainGame(const RWS::CAttributePacket& attr) : cGameManager(attr) {}
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    virtual void* Virtual_16C(char* pPlayer); // +0x16C retail 8238F870
    // retail 8238F720. Builds the class descriptor on first use: class ID 257, size 0x2C0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8238F680 (no .pdata)
    // retail 8238F5F0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cMainGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);
};

GAME_PROTOTYPE_FACTORY(cMainGame, 31)

#endif // CMAINGAME_H
