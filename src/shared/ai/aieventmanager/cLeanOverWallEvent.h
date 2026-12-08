// PROVISIONAL class name and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for it).
// AIE_LEAN_OVER_WALL, posted by cAiTargetInfo::UpdateLeanOverWallInfo 821EFC28 with the target info as source when its owner became able to lean over a wall at the target.
// Size 0x40 (no fields); vtable 82081FB4 overrides only RetScriptTypeRegistration (+0x04).
#ifndef CLEANOVERWALLEVENT_H
#define CLEANOVERWALLEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cLeanOverWallEvent : public cAIEvent
{
public:
    __forceinline cLeanOverWallEvent(cScriptHost* pSource) : cAIEvent(AIE_LEAN_OVER_WALL, pSource) {}

    // +0x04 retail 821EC060 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAD92C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CLEANOVERWALLEVENT_H
