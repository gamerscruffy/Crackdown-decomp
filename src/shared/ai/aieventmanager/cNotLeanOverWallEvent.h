// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_NOT_LEAN_OVER_WALL, posted by cAiTargetInfo::UpdateLeanOverWallInfo 821EFC28 with the target info as source when its owner can no longer lean over a wall at the target.
// Size 0x40 (no fields); vtable 82081FD8 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CNOTLEANOVERWALLEVENT_H
#define CNOTLEANOVERWALLEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cNotLeanOverWallEvent : public cAIEvent
{
public:
    __forceinline cNotLeanOverWallEvent(cScriptHost* pSource) : cAIEvent(AIE_NOT_LEAN_OVER_WALL, pSource) {}

    // +0x04 retail 821EC070 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD950 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CNOTLEANOVERWALLEVENT_H
