// PROVISIONAL class names (c<Name>Event for AIE_<NAME>, CD2 convention). Posted by cCharacterEntityIF::OnSetOnFire / OnEndFire.
// Only RetScriptTypeRegistration (+0x04) is overridden.
#ifndef CFIREEVENTS_H
#define CFIREEVENTS_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

// AIE_SET_ON_FIRE, vtable 8207C95C. Size 0x50.
class cSetOnFireEvent : public cAIEvent
{
public:
    __forceinline cSetOnFireEvent(cScriptHost* pSource, cGameBase* pEntity) : cAIEvent(AIE_SET_ON_FIRE, pSource), m_pEntity(pEntity) {} // retail inline in 82154888

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x40
};

// AIE_END_FIRE, vtable 8207C980. Size 0x40.
class cEndFireEvent : public cAIEvent
{
public:
    __forceinline cEndFireEvent(cScriptHost* pSource) : cAIEvent(AIE_END_FIRE, pSource) {} // retail inline in 82154968

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CFIREEVENTS_H
