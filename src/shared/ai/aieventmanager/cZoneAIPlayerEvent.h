// PROVISIONAL class name (c<Name>Event for AIE_ZONE_AIPLAYER, CD2 convention; no retail string). Vtable 820E7FEC.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF20) is overridden; no members or ctor are modelled.
#ifndef CZONEAIPLAYEREVENT_H
#define CZONEAIPLAYEREVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZoneAIPlayerEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEAIPLAYEREVENT_H
