// z:\rtw\depts\prog\libraries\shared\gamemanager\cDemoGame.h (part; the game type itself is not decompiled yet)
#ifndef CDEMOGAME_H
#define CDEMOGAME_H

#include <new>
#include "fundamental/cClass.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "cGameManager.h"

class cDemoGame : public cGameManager
{
public:
    virtual ~cDemoGame(); // retail 8238C120 (deleting)
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cDemoGame(const RWS::CAttributePacket& attr) : cGameManager(attr), m_nUnknown2C0(100) {}
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    // retail 8238C078. Builds the class descriptor on first use: class ID 260, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387A30 (no .pdata)
    // retail 823879A0. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cDemoGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    virtual void InitGameTimer(); // +0x108 retail 8238C1C8
    virtual void Virtual_10C(); // +0x10C retail 8238C2D0: forwards to cGameManager's
    virtual void Virtual_11C(int nUnknown1, int nUnknown2); // +0x11C retail 8238C2E0
    virtual void Virtual_124(int nUnused); // +0x124 retail 8238C350: cGameManager's, keeping the timer value first
    virtual void Virtual_128(); // +0x128 retail 8238C3D0: clears the game timer's state and +0x20 field
    virtual void Virtual_134(); // +0x134 retail 8238C3E8: empty (overrides cGameManager's 8238B220)

    int m_nUnknown2C0; // +0x2C0 PROVISIONAL name: starts at 100
    int m_nEndTimer; // +0x2C4 PROVISIONAL name: the game timer's +0x20 when the match ended
    unsigned char m_Unknown2C8[0x2D0 - 0x2C8];
};

GAME_PROTOTYPE_FACTORY(cDemoGame, 38)

#endif // CDEMOGAME_H
