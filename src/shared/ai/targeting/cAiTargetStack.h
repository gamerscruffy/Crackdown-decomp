// z:\rtw\depts\prog\libraries\shared\ai\targeting\cAiTargetStack.h (part; path from cAiTargetStack.cpp's assert
// strings). The targets one AI character tracks (RuffKing's counterpart is cAiTargetCache). Modelled so far: the owner
// (cAiTargetInfo reads it through its m_pTargetStack) and the target info list at +0x24 (std::vector: begin/end at
// +0x28/+0x2C; push_back 821EB298, erase inlined in the tick 821F29E0).
#ifndef AI_CAITARGETSTACK_H
#define AI_CAITARGETSTACK_H

#include "fundamental/Memory.h"
#include "fundamental/Vector.h"
#include "fundamental/cSafeDeletablePointer.h"
#include <vector>

extern unsigned int g_nTargetTick_82DE23AC; // retail 82DE23AC PROVISIONAL name: round-robin counter (0..3)
extern unsigned int g_nUnknown8307107C;     // retail 8307107C: time slot (low 2 bits)

namespace Fun_Runtime { class cClass; }
extern Fun_Runtime::cClass* g_pClass_cTargetMarker; // retail 82DFB484 (defined in cTargetMarker.cpp)
class cCharacterEntityIF;
class cGameBase;
class cAiTargetInfo;
class cScriptHost;

class cAiTargetStack
{
public:
    // retail 821F2728, PROVISIONAL: clears the owner and target, reserves 4 slots in the active stack and 12 in the info list.
    cAiTargetStack();
    // retail 821F2838: destroys the two info vectors, then unlinks the safe target pointer.
    ~cAiTargetStack();

    // retail 821F28B0, PROVISIONAL name: stores the owner, spawns a TargetMarker and links the target pointer to it.
    void SpawnTargetMarker(cCharacterEntityIF* pOwner);
    // retail 821F2AD8, PROVISIONAL name: deactivates the current target info, drops its reference, pops it and
    // re-activates the one below.
    void PopTargetInfo();
    // retail 821F2BB8, PROVISIONAL name: the info whose RetTarget (slot +0x4C) is pTarget, or 0.
    cAiTargetInfo* FindTargetInfo(cScriptHost* pTarget);
    // retail 821F2C40, PROVISIONAL name (RuffKing's CreateObjectTargetInfo counterpart): a new cAiTargetPositionInfo at
    // vPosition with nFlags, added to the info list with one reference. The owner's SetTarget(Vec3) runs it.
    cAiTargetInfo* CreatePositionTargetInfo(const Fun_Runtime::Vec3& vPosition, unsigned int nFlags);
    // retail 821F30E0 (RuffKing name): deactivates the current target info, pushes pTargetInfo with one reference
    // and activates it.
    void SetTargetInfo(cAiTargetInfo* pTargetInfo);
    // retail 821F2EE8, PROVISIONAL name, declared only (500 bytes; needs the cAiTargetObjectInfo/CharacterInfo
    // constructors 821F5A40/821F4FE8): the existing info for pTarget gets a reference, nFlags and the position
    // (slot +0x20); otherwise a new object (or, for characters, character) info is listed.
    cAiTargetInfo* AddTarget(cScriptHost* pTarget, const Fun_Runtime::Vec3& vPosition, unsigned int nFlags);

    // retail 821F2D50, PROVISIONAL name: as AddTarget without a position.
    cAiTargetInfo* AddTargetObject_821F2D50(cScriptHost* pTarget, unsigned int nFlags);

    // retail 821F29E0, PROVISIONAL name: the per-frame tick. On every call of its loop the shared round-robin counter
    // advances; when it equals the global time slot, an info with references is updated, an unreferenced one is
    // deleted and erased from the list.
    void Update();

    // PROVISIONAL: the allocator's memory type is not checked (push_back 821EB298 not decompiled).
    typedef std::vector<cAiTargetInfo*, Fun_Runtime::cAllocator<cAiTargetInfo*, eMem_Default_STL> > cTargetInfoVector;

    cCharacterEntityIF* m_pOwner; // +0x00 PROVISIONAL name (RuffKing: cAiTargetInfo::RetOwner returns a cCharacterEntityIF)
    // +0x04 PROVISIONAL name: the object cAiTargetPositionInfo reports as its target (RetTarget/RetCharacterTarget
    // 821F6DC0/821F6DF8) and moves in OnActive 821F6C00.
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pTarget;
    cTargetInfoVector m_TargetInfoStack; // +0x14 PROVISIONAL name: active info is back() (SetTargetInfo)
    cTargetInfoVector m_TargetInfos; // +0x24 PROVISIONAL name

    // PROVISIONAL name: the active info, or 0.
    cAiTargetInfo* RetTargetInfo() const { return m_TargetInfoStack.size() != 0 ? m_TargetInfoStack.back() : 0; }
};

#endif // AI_CAITARGETSTACK_H
