// z:\rtw\depts\prog\libraries\shared\gamemanager\cPlayerStart.h (part)
// An RWS entity marking a player start position. Retail size 0x90; bases RWS::CAttributeHandler (+0x00,
// vtable 8209FE04) and RWS::CEventHandler (+0x18, vtable 8209FE40). Members are PROVISIONAL names.
#ifndef CPLAYERSTART_H
#define CPLAYERSTART_H

#include "fundamental/cClass.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"
#include "fundamental/Matrix.h"
#include "fundamental/cString.h"
#include "rws/eventhandler.h"

// Toggled by the NewStartPoints console command; defined with the other console globals in
// cDebugConsoleCommands.cpp (retail 82BAA3CB). Picks which start points a single-team game uses.
extern bool g_bNewStartPoints;

class cPlayerStart : public RWS::CAttributeHandler, public RWS::CEventHandler
{
public:
    // retail 8238C3F0. Builds the class descriptor on first use: class ID 1593, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass(); // PROVISIONAL name
    cPlayerStart(const RWS::CAttributePacket& attr); // retail 8238C498
    // retail 8238C598 (deleting). Not decompiled: it inlines CAttributeHandler's destructor, which calls the
    // unnamed 8270E458 on m_InstanceId.
    virtual ~cPlayerStart();
    virtual const Fun_Runtime::cClass& RetClass() const;
    virtual bool IsA(const Fun_Runtime::cClass& testClass) const;
    virtual const char* RetName() const;
    // retail 8238C638 (CEventHandler +0x14): on BeginPlay, registers with the game manager if it suits the game.
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8238C728
    virtual void HandleEvents(RWS::CMsg& msg);

    // retail 82387548 (line 27). Inline in the header in retail (address taken by the RWS class factory
    // registration); out of line here until that is decompiled, so only cPlayerStart.cpp includes this.
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    unsigned char m_Unknown20[0x24 - 0x20];
    float m_fUnknown24;             // +0x24 cleared by the constructor
    unsigned int m_nUnknown28;      // +0x28 cleared by the constructor
    Fun_Runtime::Mtx m_Transform;   // +0x30 identity until the attributes set it
    Fun_Runtime::cString m_sString; // +0x70 (contents unknown yet)
    bool m_bUnknown8C;              // +0x8C
    // +0x8D Which games use this start: 0/1 single-team games with g_bNewStartPoints off/on, 2 team games.
    char m_nStartType;
    bool m_bUnknown8E;              // +0x8E
    char m_nTeam;                   // +0x8F compared with the game manager's Virtual_170 (team) in team games
};

RWS::CAttributeHandler* cPlayerStart::MakeNew(const RWS::CAttributePacket& attr)
{
    return new(eMem_RWS_Entity, __FILE__, 27) cPlayerStart(attr);
}

#endif // CPLAYERSTART_H
