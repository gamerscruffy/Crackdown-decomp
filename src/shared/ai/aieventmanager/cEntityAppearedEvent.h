// PROVISIONAL class name (c<Name>Event for AIE_ENTITY_APPEARED, CD2 convention; no retail string). Vtable 8207C9EC.
// Only RetScriptTypeRegistration (+0x04, retail 82148F98) is overridden; no members or ctor are modelled.
#ifndef CENTITYAPPEAREDEVENT_H
#define CENTITYAPPEAREDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cEntityAppearedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CENTITYAPPEAREDEVENT_H
