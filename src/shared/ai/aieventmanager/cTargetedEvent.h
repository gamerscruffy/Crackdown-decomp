// PROVISIONAL class name (c<Name>Event for AIE_<NAME>, CD2 convention). Posted by cCharacterEntityIF::OnKilled (retail 82154A00).
// Only RetScriptTypeRegistration (+0x04) is overridden. Vtable 8207C188, size 0x50.
#ifndef CTARGETEDEVENT_H
#define CTARGETEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cTargetedEvent : public cAIEvent
{
public:
    __forceinline cTargetedEvent(cScriptHost* pSource, cGameBase* pEntity) : cAIEvent(AIE_TARGETED, pSource), m_pEntity(pEntity) {} // retail inline in 82154A00

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40
};

#endif // CTARGETEDEVENT_H
