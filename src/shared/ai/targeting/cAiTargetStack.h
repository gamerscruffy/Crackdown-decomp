// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.h (part; path from cAiTargetStack.cpp's assert
// strings). The targets one AI character tracks (RuffKing's counterpart is cAiTargetCache). Only the owner is
// modelled: cAiTargetInfo reads it through its m_pTargetStack. The target list (begin/end at +0x28/+0x2C, searched by
// 821F2BB8 through cAiTargetInfo::RetTarget) is not modelled yet.
#ifndef AI_CAITARGETSTACK_H
#define AI_CAITARGETSTACK_H

class cCharacterEntityIF;

class cAiTargetStack
{
public:
    cCharacterEntityIF* m_pOwner; // +0x00 PROVISIONAL name (RuffKing: cAiTargetInfo::RetOwner returns a cCharacterEntityIF)
};

#endif // AI_CAITARGETSTACK_H
