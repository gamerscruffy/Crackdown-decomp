---
title: "cAiTargetInfo::RetTarget returns cScriptHost*; cCharacterEntityIF starts at its cGameBase"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 8, tokens: 178700 }
id: l-532dae16
scope: repo
status: active
src: agent
---

## Decided
- Slot +0x4C RetTarget returns the target's cScriptHost sub-object (cGameBase +0x20): cAiTargetPositionInfo::RetTarget 821F6DC0 does T* (raw-0x20) then +0x20, and cMemberInfo::OnEnemyRemoved 8216BF20 passes enemy cGameBase converted +0x20 to FindTargetInfo. RetCharacterTarget (+0x50) returns the cGameBase.
- cMemberInfo's m_pEntity cGameBase IS the cCharacterEntityIF (stack at cGameBase+0x994 = cCharacterEntityIF::m_TargetStack). cAiTargetStack: +0x04 cSafeDeletablePointer<cGameBase> m_pTarget, +0x14 m_TargetInfoStack (active = back()), +0x24 m_TargetInfos.
- cAiTargetObjectInfo's target pointer stores a cScriptHost* with no adjustment (ctor 821F5A40); RuffKing's object-info virtuals (SetLastKnownPosition +0x7C, RetTargetFocusPoint +0x78) map to CD1 slots, members shifted +0x30 (position +0x100 .. target +0x150).
## Watch out
cTeam.cpp IsVisible / RetNumberOfMembersWhoCanSeeEntity cast m_pEntity - 0x20 to cCharacterEntityIF; that now looks 0x20 off. Recheck against 8216D9A8 before relying on it.
