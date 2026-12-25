// PROVISIONAL class name (c<Name>Event for AIE_ZONE_PROP, CD2 convention; no retail string). Vtable 820E8010.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF30) is overridden; no members or ctor are modelled.
#ifndef CZONEPROPEVENT_H
#define CZONEPROPEVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZonePropEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEPROPEVENT_H
