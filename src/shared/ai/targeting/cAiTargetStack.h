// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.h (part; path from cAiTargetStack.cpp's assert
// strings). The targets one AI character tracks (RuffKing's counterpart is cAiTargetCache). Modelled so far: the owner
// (cAiTargetInfo reads it through its m_pTargetStack) and the target info list at +0x24 (std::vector: begin/end at
// +0x28/+0x2C; push_back 821EB298, erase inlined in the tick 821F29E0).
#ifndef AI_CAITARGETSTACK_H
#define AI_CAITARGETSTACK_H

#include "fundamental/Memory.h"
#include <vector>

class cCharacterEntityIF;
class cGameBase;
class cAiTargetInfo;

class cAiTargetStack
{
public:
    // retail 821F2BB8, PROVISIONAL name: the info whose RetTarget (slot +0x4C) is pTarget, or 0.
    cAiTargetInfo* FindTargetInfo(cGameBase* pTarget);

    // PROVISIONAL: the allocator's memory type is not checked (push_back 821EB298 not decompiled).
    typedef std::vector<cAiTargetInfo*, Fun_Runtime::cAllocator<cAiTargetInfo*, eMem_Default_STL> > cTargetInfoVector;

    cCharacterEntityIF* m_pOwner; // +0x00 PROVISIONAL name (RuffKing: cAiTargetInfo::RetOwner returns a cCharacterEntityIF)
    unsigned char m_Unknown04[0x24 - 0x04];
    cTargetInfoVector m_TargetInfos; // +0x24 PROVISIONAL name
};

#endif // AI_CAITARGETSTACK_H
