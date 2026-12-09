---
title: Functions taking Vec3 by value mismatch because retail passes it in registers
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 19, tokens: 49443 }
id: l-7e822b12
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/audiologic/Logic/cAudioControlValueProfile.cpp
  - src/shared/audiologic/Logic/cAudioHornProfile.cpp
  - src/shared/audiologic/Logic/cAudioPortalsProfile.cpp
  - src/shared/audiologic/Logic/cAudioPropProfile.cpp
  - src/shared/explosionmanager/cExplosionLevelInfo.cpp
  - src/shared/fundamental/cThread.cpp
  - src/shared/gamesessionmanager/cGameSessionManager.cpp
---

## Decided
Leave the by-value Vec3 family (Spawn, SpawnNPC, SpawnNPCWithScript, VecToYaw) alone until Vec3's calling convention is understood.

## Tried and ruled out
Changing the parameter to const Vec3& only moved SpawnNPC from 57 to 49 differing words and matched nothing.

## Watch out
Retail homes r5/r6 to the stack and the next argument arrives in r8; ours passes a pointer, so our frame is 16 bytes larger (0xb0 vs 0xa0). cSpinningProp loads its second float from the 82C62BB8 array (index 5), not a separate global.

In the code: src/shared/ai/AIUtil.cpp, src/shared/fundamental/Vector.h, src/shared/props/Constrained/cSpinningProp.cpp
