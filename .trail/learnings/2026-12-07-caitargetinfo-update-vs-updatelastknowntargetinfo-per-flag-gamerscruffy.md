---
title: cAiTargetInfo Update vs UpdateLastKnownTargetInfo; per-flag updaters post AIE events
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 18, tokens: 203012 }
id: l-a15bc5cc
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/Team/cEnemyInfo.cpp
  - src/shared/ai/Team/cEnemyInfo.h
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/targeting/cAiTargetInfo.cpp
  - src/shared/ai/targeting/cAiTargetInfo.h
  - src/shared/ai/targeting/cAiTargetObjectInfo.cpp
---

## Decided
- 821EDFD0 is cAiTargetInfo::Update (RuffKing shape: clear m_bTargetInfoUpToDate, slot +0x54 UpdateTargetVisibilityInfo when flag count[1], CanUpdateLastKnownTargetInfo gate, slot +0x64, then one Update*Info per flag count). 821EE1A0 is UpdateLastKnownTargetInfo, not Update (S98 name was wrong).
- Each Update*Info: save bool, run Calc*, post "found"/"lost" cAIEvent (0x40 bytes, pool 82BACF90, only vtable +0x04 differs). Event class names are PROVISIONAL from the AIE_* enum.
## Watch out
- Our `new cXxxEvent` doesn't inline operator new like retail, so these stay functional (same gap as cTeam::SetLeader).
- 821EE4A8 and fire/weapon updaters are time-sliced through 82A13D68/82178CA8/82A13468 (profiler-like singleton at 82D1FF10).
