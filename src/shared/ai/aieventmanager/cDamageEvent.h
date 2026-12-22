// PROVISIONAL class name (c<Name>Event): posted by cCharacterEntityIF::OnDamageReceived (retail 82154650), size 0x80.
#ifndef CDAMAGEEVENT_H
#define CDAMAGEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDamageEvent : public cAIEvent
{
public:
    // retail 82148D58, PROVISIONAL signature, declared only. The vectors are the report's +0x10 and +0x20, the ints
    // its +0x80, +0x78 and +0x70.
    cDamageEvent(cScriptHost* pSource, int nAttacker, float fDamage, const void* pPosition, const void* pDirection,
                 int nUnknown80, int nUnknown78, int nUnknown70);

    virtual Fun_Runtime::cString RetDebugString(); // retail 821E7D50 (vtable 8207C8CC +0x14)

    unsigned char m_Unknown40[0x80 - 0x40];
};

#endif // CDAMAGEEVENT_H
