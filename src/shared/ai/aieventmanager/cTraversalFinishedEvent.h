// PROVISIONAL class name (c<Name>Event for AIE_TRAVERSAL_FINISHED, CD2 convention; no retail string). Vtable 8207C81C.
// Only RetScriptTypeRegistration (+0x04, retail 821443C8) is overridden; no members or ctor are modelled.
#ifndef CTRAVERSALFINISHEDEVENT_H
#define CTRAVERSALFINISHEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cTraversalFinishedEvent : public cAIEvent
{
public:
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // PROVISIONAL, declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CTRAVERSALFINISHEDEVENT_H
