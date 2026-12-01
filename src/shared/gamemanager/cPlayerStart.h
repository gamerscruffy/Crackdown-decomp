// z:\rtw\depts\prog\libraries\shared\gamemanager\cPlayerStart.h (part)
// PROVISIONAL stand-in: an RWS entity marking a player start position. Retail size 0x90; bases
// RWS::CAttributeHandler (+0x00, vtable 8209FE04) and an RWS event handler at +0x18 (vtable 8209FE40, +0x1c
// set to 1); an identity Mtx at +0x30. Constructor retail 8238C498, not decompiled yet.
#ifndef CPLAYERSTART_H
#define CPLAYERSTART_H

#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cPlayerStart : public RWS::CAttributeHandler
{
public:
    cPlayerStart(const RWS::CAttributePacket& attr); // retail 8238C498

    // retail 82387548 (line 27). Inline in the header in retail (address taken by the RWS class factory
    // registration); out of line here until that is decompiled, so only cPlayerStart.cpp includes this.
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr);

    unsigned char m_Unknown18[0x90 - 0x18];
};

RWS::CAttributeHandler* cPlayerStart::MakeNew(const RWS::CAttributePacket& attr)
{
    return new(eMem_RWS_Entity, __FILE__, 27) cPlayerStart(attr);
}

#endif // CPLAYERSTART_H
