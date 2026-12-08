// PROVISIONAL class name and file (AIE_EJECTED_FROM_VEHICLE; CD2 stand-in cEjectedFromVehicleEvent, script getter
// RetEjector). Vtable 8207C164, size 0x50. Keeps cAIEvent's HasSource. Pointee type PROVISIONAL (reached at +0x20).
#ifndef CEJECTEDFROMVEHICLEEVENT_H
#define CEJECTEDFROMVEHICLEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cEjectedFromVehicleEvent : public cAIEvent
{
public:
    cEjectedFromVehicleEvent(cScriptHost* pSource, cGameBase* pEjector); // retail 821401A8

    // +0x04 retail 82140258 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BACC80 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEjector; // +0x40
};

#endif // CEJECTEDFROMVEHICLEEVENT_H
