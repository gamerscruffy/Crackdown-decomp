// z:\rtw\depts\prog\libraries\shared\gamemanager\JammerGame\cJammerGame.h (part; the game type itself is not decompiled yet)
#ifndef CJAMMERGAME_H
#define CJAMMERGAME_H

#include <new>
#include "fundamental/cClass.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "../cGameManager.h"

// PROVISIONAL name. The 0x24-byte timer 8238DA90 allocates (vtable 820A09F8, own overrides not modelled).
class cJammerGameTimer : public cGameTimer
{
};

class cJammerGame : public cGameManager
{
public:
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cJammerGame(const RWS::CAttributePacket& attr) : cGameManager(attr)
    {
        iMsgPlayerDied.Register("iMsgPlayerDied", "Int32 *");
        LinkMsg(iMsgPlayerDied, 0x8000);
        m_pObject2C0 = 0;
        ms_pInstance = this;
        m_pObject2C4 = 0;
    }
    virtual ~cJammerGame(); // retail 8238D8F0 (deleting)
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    // retail 8238D848. Builds the class descriptor on first use: class ID 264, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387E48 (no .pdata)
    // retail 82387DB8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cJammerGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    virtual void InitGameTimer(); // +0x108 retail 8238DA90
    virtual Fun_Runtime::RetVal Term(); // +0x18 retail 8238D9B8
    virtual void Virtual_10C(); // +0x10C retail 8238DCE8: sets the byte at +0x1DB, then runs the cGameManager version
    virtual void Virtual_118(); // +0x118 retail 8238DBA8

    // Two objects the game owns: Term terms and deletes them. Typed cNonGameBase (PROVISIONAL): the code only
    // shows Term at vtable +0x18 and a virtual destructor; what creates them is not decompiled yet.
    cNonGameBase* m_pObject2C0; // +0x2C0 PROVISIONAL name
    cNonGameBase* m_pObject2C4; // +0x2C4 PROVISIONAL name
    unsigned char m_Unknown2C8[0x2D0 - 0x2C8];
};

GAME_PROTOTYPE_FACTORY(cJammerGame, 41)

#endif // CJAMMERGAME_H
