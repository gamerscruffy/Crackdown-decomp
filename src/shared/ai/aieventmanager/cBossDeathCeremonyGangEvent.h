// PROVISIONAL class name (c<Name>Event for AIE_BOSS_DEATH_CEREMONY_GANG, CD2 convention; no retail string). Vtable 820A51F8, posted by cBossInfo::StartDeathCeremony, size 0x40.
// Only RetScriptTypeRegistration (+0x04, retail 823C7F78) is overridden; no members are modelled.
#ifndef CBOSSDEATHCEREMONYGANGEVENT_H
#define CBOSSDEATHCEREMONYGANGEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cBossDeathCeremonyGangEvent : public cAIEvent
{
public:
    __forceinline cBossDeathCeremonyGangEvent(cScriptHost* pSource) : cAIEvent(AIE_BOSS_DEATH_CEREMONY_GANG, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CBOSSDEATHCEREMONYGANGEVENT_H
