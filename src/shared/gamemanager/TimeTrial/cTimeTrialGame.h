// z:\rtw\depts\prog\libraries\shared\gamemanager\TimeTrial\cTimeTrialGame.h (part; the game type itself is not decompiled yet)
#ifndef CTIMETRIALGAME_H
#define CTIMETRIALGAME_H

#include <new>
#include "fundamental/cClass.h"
#include "../cGameManager.h"
#include "../cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

extern int* g_pUnknown82DE27F4;           // retail 82DE27F4 PROVISIONAL: int table
extern unsigned char* g_pUnknown82D85298; // retail 82D85298 PROVISIONAL type

class cTimeTrialGame : public cGameManager
{
public:
    // Inlined into SpawnFromPrototype; the prototype is passed on as cGameManager's attribute packet.
    __forceinline cTimeTrialGame(const RWS::CAttributePacket& attr) : cGameManager(attr)
    {
        const unsigned char* pGame = reinterpret_cast<const unsigned char*>(g_pUnknown82DE27E4);
        const unsigned char* pObject = *reinterpret_cast<unsigned char* const*>(pGame + 0x4DC);
        int nIndex = *reinterpret_cast<const int*>(pObject + 0x190);
        m_nUnknown2C0 = g_pUnknown82DE27F4[nIndex + 0x34];
        m_nUnknown2C4 = 0;
        m_nUnknown2C8 = 0;
        m_bUnknown2D0 = false;
        if (g_pUnknown82D85298)
            g_pUnknown82D85298[0x48] = 1;
    }
    virtual ~cTimeTrialGame(); // retail 8238FCC8 (deleting)
    virtual const Fun_Runtime::cClass& RetClass() const;            // not decompiled
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;   // not decompiled
    virtual const char* RetName() const;
    virtual void HandleEvents(RWS::CMsg& msg);                      // not decompiled
    virtual void Virtual_124(); // +0x124 retail 8238FE78
    virtual void Virtual_134(); // +0x134 retail 8238FD70
    void Unknown8238FC00(); // retail 8238FC00 PROVISIONAL name (vtable slot not evidenced): lazily caches the timer's +0x20 into m_nUnknown2C4
    // retail 8238FC20. Builds the class descriptor on first use: class ID 258, size 0x2E0.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8238FB10 (no .pdata)
    // retail 8238FA80. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cTimeTrialGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    int m_nUnknown2C0;       // +0x2C0 PROVISIONAL name
    int m_nUnknown2C4;       // +0x2C4 PROVISIONAL name
    __int64 m_nUnknown2C8;   // +0x2C8 PROVISIONAL name
    bool m_bUnknown2D0;      // +0x2D0 PROVISIONAL name
};

GAME_PROTOTYPE_FACTORY(cTimeTrialGame, 31)

#endif // CTIMETRIALGAME_H
