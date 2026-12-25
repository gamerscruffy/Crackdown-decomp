// PROVISIONAL class name (c<Name>Event for AIE_ZONE_PROJECTILE, CD2 convention; no retail string). Vtable 820E8080.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF60) is overridden; no members or ctor are modelled.
#ifndef CZONEPROJECTILEEVENT_H
#define CZONEPROJECTILEEVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZoneProjectileEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEPROJECTILEEVENT_H
