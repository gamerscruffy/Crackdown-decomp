// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_DANGEROUS_OBJECT_CAN_BE_USED, posted by cAiTargetInfo::UpdateDangerousObjectInfo 821EFB00 with the target info as source when a new item was found.
// Size 0x40 (no fields); vtable 82082068 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CDANGEROUSOBJECTCANBEUSEDEVENT_H
#define CDANGEROUSOBJECTCANBEUSEDEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cDangerousObjectCanBeUsedEvent : public cAIEvent
{
public:
    __forceinline cDangerousObjectCanBeUsedEvent(cScriptHost* pSource) : cAIEvent(AIE_DANGEROUS_OBJECT_CAN_BE_USED, pSource) {}

    // +0x04 retail 821EC0B0 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD9E0 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CDANGEROUSOBJECTCANBEUSEDEVENT_H
