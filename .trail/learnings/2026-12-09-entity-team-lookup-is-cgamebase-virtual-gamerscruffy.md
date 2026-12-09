---
title: "Entity team lookup is cGameBase virtual RetTeam at slot 0x1C8, and IsA on game objects must cast straight to cRegisteredClass"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 24, tokens: 187392 }
id: l-e30896fa
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/Team/cEnemyInfo.h
  - src/shared/ai/Team/cTeamManager.h
  - src/shared/ai/Team/cTeamManager.cpp
  - src/shared/gameobjectmanager/cGameBase.h
  - src/shared/ai/Team/cTeam.cpp
  - HANDOFF.md
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/cAiPlayer.h
  - src/shared/ai/Team/cTeam.h
---

## Decided
cGameBase vtable slot +0x1C8 is RetTeam (script thunk 821848D8 registers "RetTeam"; default in cGameBase's own vtable 8207F908 is a bare blr). Slots +0x10C..+0x1C4 are unnamed placeholders so later slots land correctly.

## Watch out
Calling IsA on a cGameBase via static_cast<cScriptHost*> emits an extra addi (+0x20 then +0x14); retail does a single addi +0x34. Use static_cast<Fun_Runtime::cRegisteredClass*>(pEntity)->IsA(...) to match (cTeam::IsEntityMemberOfTeam went DIFF -> MATCH).
LTCG inlines small cTeam helpers retail never inlined (IsInEnemyList) - use __declspec(noinline).
In cTeamManager::Update, writing `if (*it) { delete *it; *it = 0; }` (re-reading through the iterator) keeps retail's null check; using the cached local lets the compiler drop it.

In the code: src/shared/gameobjectmanager/cGameBase.h, src/shared/ai/Team/cTeam.cpp, src/shared/ai/Team/cTeamManager.cpp
