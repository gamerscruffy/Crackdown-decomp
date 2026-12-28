// z:\rtw\depts\prog\libraries\shared\gamemanager\RollIt\cRollIt.h (part; the game type itself is not decompiled yet)
#ifndef CROLLIT_H
#define CROLLIT_H

#include <new>
#include "fundamental/cClass.h"
#include "../cGameManager.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

// PROVISIONAL name. The 0x24-byte timer 8238E9F0 allocates (vtable 820A0C30, own overrides not modelled).
class cRollItTimer : public cGameTimer
{
public:
    virtual void Virtual_04(); // +0x04 retail 8238F510
    virtual void Virtual_08(); // +0x08 retail 8238F4A8
};

class cRollIt : public cGameManager
{
public:
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cRollIt(const RWS::CAttributePacket& attr) : cGameManager(attr)
    {
        iMsgPlayerDied.Register("iMsgPlayerDied", "Int32 *");
        LinkMsg(iMsgPlayerDied, 0x8000);
        m_nUnknown2C0 = 0;
        ms_pInstance = this;
        m_nUnknown2C4 = 0;
        m_nUnknown2C8 = 0;
    }
    virtual void InitGameTimer(); // +0x108 retail 8238E9F0
    virtual void Virtual_118();   // +0x118 retail 8238EC38
    virtual ~cRollIt(); // retail 8238E928 (deleting)
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    // retail 8238E880. Builds the class descriptor on first use: class ID 265, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82388038 (no .pdata)
    // retail 82387FA8. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cRollIt.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    int m_nUnknown2C0; // +0x2C0 PROVISIONAL name
    int m_nUnknown2C4; // +0x2C4 PROVISIONAL name
    int m_nUnknown2C8; // +0x2C8 PROVISIONAL name
    int m_nUnknown2CC; // +0x2CC PROVISIONAL name
};

GAME_PROTOTYPE_FACTORY(cRollIt, 38)

#endif // CROLLIT_H
