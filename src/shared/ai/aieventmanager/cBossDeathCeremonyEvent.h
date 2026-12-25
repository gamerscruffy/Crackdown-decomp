// PROVISIONAL class name (c<Name>Event for AIE_BOSS_DEATH_CEREMONY, CD2 convention; no retail string). Vtable 820A51D4, posted by cBossInfo::StartDeathCeremony, size 0x40.
// Only RetScriptTypeRegistration (+0x04, retail 823C7F68) is overridden; no members are modelled.
#ifndef CBOSSDEATHCEREMONYEVENT_H
#define CBOSSDEATHCEREMONYEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cBossDeathCeremonyEvent : public cAIEvent
{
public:
    __forceinline cBossDeathCeremonyEvent(cScriptHost* pSource) : cAIEvent(AIE_BOSS_DEATH_CEREMONY, pSource) {}

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CBOSSDEATHCEREMONYEVENT_H
