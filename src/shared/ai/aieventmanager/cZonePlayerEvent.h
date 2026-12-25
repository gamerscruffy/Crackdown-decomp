// PROVISIONAL class name (c<Name>Event for AIE_ZONE_PLAYER, CD2 convention; no retail string). Vtable 820E7FC8.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF10) is overridden; no members or ctor are modelled.
#ifndef CZONEPLAYEREVENT_H
#define CZONEPLAYEREVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZonePlayerEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEPLAYEREVENT_H
