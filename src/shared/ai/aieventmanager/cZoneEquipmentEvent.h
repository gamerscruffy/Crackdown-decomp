// PROVISIONAL class name (c<Name>Event for AIE_ZONE_EQUIPMENT, CD2 convention; no retail string). Vtable 820E8034.
// Only RetScriptTypeRegistration (+0x04, retail 8269EF40) is overridden; no members or ctor are modelled.
#ifndef CZONEEQUIPMENTEVENT_H
#define CZONEEQUIPMENTEVENT_H

#include "ai/aieventmanager/cZoneEvent.h"

class cZoneEquipmentEvent : public cZoneEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CZONEEQUIPMENTEVENT_H
