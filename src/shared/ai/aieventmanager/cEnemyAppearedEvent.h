// PROVISIONAL class name (c<Name>Event for AIE_ENEMY_APPEARED, CD2 convention; no retail string). Vtable 8207CA18.
// Only RetScriptTypeRegistration (+0x04, retail 82148FA8) is overridden; no members or ctor are modelled.
#ifndef CENEMYAPPEAREDEVENT_H
#define CENEMYAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cEnemyAppearedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CENEMYAPPEAREDEVENT_H
