// PROVISIONAL class name (c<Name>Event for AIE_EQUIPMENT_LOST, CD2 convention; no retail string). Vtable 8207C914, posted from cAiPlayer.cpp.
// Only RetScriptTypeRegistration (+0x04, retail 82148F30) is overridden; no members are modelled.
#ifndef CEQUIPMENTLOSTEVENT_H
#define CEQUIPMENTLOSTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cEquipmentLostEvent : public cAIEvent
{
public:
    __forceinline cEquipmentLostEvent(cScriptHost* pSource) : cAIEvent(AIE_EQUIPMENT_LOST, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CEQUIPMENTLOSTEVENT_H
