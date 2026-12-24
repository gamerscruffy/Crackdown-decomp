// z:\rtw\depts\prog\libraries\shared\gamemanager\cSphereGame.h (part; the game type itself is not decompiled yet)
#ifndef CSPHEREGAME_H
#define CSPHEREGAME_H

#include "fundamental/cClass.h"
#include "cGameManager.h"
#include "cGamePrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

// PROVISIONAL name. The 0x24-byte timer 8238D220 allocates (vtable 820A0808, own overrides not modelled).
class cSphereGameTimer : public cGameTimer
{
};

// retail 830710DC, registered by cSphereGame's constructor as "iMsgSpherePicked" (format "Int32 *").
extern RWS::CEventId iMsgSpherePicked;

// PROVISIONAL name. The 12-byte entries at cSphereGame +0x2F4 (11 of them); the constructor clears the first two words.
struct cSphereGameEntry
{
    int m_nUnknown0; // +0x00
    int m_nUnknown4; // +0x04
    int m_nUnknown8; // +0x08
};

class cSphereGame : public cGameManager
{
public:
    cSphereGame(const RWS::CAttributePacket& attr); // retail 8238CF70
    virtual ~cSphereGame(); // retail 8238D100 (deleting)
    virtual const Fun_Runtime::cClass& RetClass() const; // before HandleEvents in the vtable
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;
    virtual const char* RetName() const;
    virtual void InitGameTimer(); // +0x108 retail 8238D220
    virtual void Virtual_118(); // +0x118 retail 8238D338
    virtual void Virtual_138(cNonGameBase* pObject); // +0x138 (same body as cStarGame's 8238CD98)
    virtual void HandleEvents(RWS::CMsg& msg); // CEventHandler slot +0x14 (secondary vtable 820A099C), retail 8238D1C8
    // retail 8238CEC8. Builds the class descriptor on first use: class ID 263, size 0x380.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387D18 (no .pdata)
    // retail 82387C88. Retail defines it inline here (its address goes to the class registration); defined
    // out of line until that is decompiled, so only cSphereGame.cpp may include this header for now.
    static GOM::cObjectPrototype* MakePrototype(const RWS::CAttributePacket& attr);

    // Members PROVISIONAL (set by the constructor; the gaps are not written by it).
    float m_fUnknown2C0; // +0x2C0
    float m_fUnknown2C4; // +0x2C4
    float m_fUnknown2C8; // +0x2C8
    unsigned char m_Unknown2CC[0x2D0 - 0x2CC];
    float m_fUnknown2D0; // +0x2D0
    unsigned char m_Unknown2D4[0x2E0 - 0x2D4];
    float m_fUnknown2E0; // +0x2E0
    float m_fUnknown2E4; // +0x2E4
    float m_fUnknown2E8; // +0x2E8
    unsigned char m_Unknown2EC[0x2F0 - 0x2EC];
    float m_fUnknown2F0; // +0x2F0
    cSphereGameEntry m_Entries[11]; // +0x2F4
    unsigned char m_Unknown378[0x380 - 0x378];
};

GAME_PROTOTYPE_FACTORY(cSphereGame, 49)

#endif // CSPHEREGAME_H
