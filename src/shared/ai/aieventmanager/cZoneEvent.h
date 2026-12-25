// PROVISIONAL class name: the AIE_ZONE_* events (types 92..97) share one layout. Vtable 820E7F90.
// Only RetScriptTypeRegistration (+0x04) is overridden.
#ifndef CZONEEVENT_H
#define CZONEEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cZoneEvent : public cAIEvent
{
public:
    cZoneEvent(eAIEventType nType, cScriptHost* pSource, cGameBase* pEntity, bool bEntered); // retail 8269EE58

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    static const char* Unknown8269EF00(); // retail 8269EF00 PROVISIONAL name: the exposed enum type name "eZoneEventSubscriptionType"

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40
    bool m_bEntered;                                         // +0x50
};

#endif // CZONEEVENT_H
