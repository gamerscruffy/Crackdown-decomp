---
title: "Spawn-point and inlined-handler MakeNew near-misses: what was tried, and how to see our own asm"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 22, tokens: 125007 }
id: l-620a5fee
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/activitymanager/LongDistanceProps/cLongDistancePropManager.cpp
  - src/shared/activitymanager/SpawnPoint/cGlobalLightSpawnPoint.cpp
  - src/shared/activitymanager/SpawnPoint/cSpawnPoint.cpp
  - src/shared/ai/aieventmanager/cAIAnimEventProfile.cpp
  - src/shared/populationmanager/cParkedSpawnPoint.cpp
  - src/shared/zonemanager/cAITriggerZone.cpp
  - src/shared/zonemanager/cVOATriggerZone.cpp
  - tools/pediff.py
---

## Decided
- To see our own disassembly next to the retail diff, run with PEDIFF_OURS=1. It patches our bytes into a scratch copy of the retail image and disassembles that.
- A dead first vtable store (kept in retail) is preserved with a volatile store, which restored the missing size: cAIAnimEventProfile 204 to 228 bytes, cLongDistancePropManager 244 to 256.

## Tried and ruled out
- cSpawnPoint, cGlobalLightSpawnPoint and cParkedSpawnPoint: reordering raw stores, a local for the counter, and a real inlined stand-in struct ctor all produced the same schedule. Retail copies the old counter (`mr r7,r10`) and stores later; ours stores it early.
- cAITriggerZone and cVOATriggerZone: the attribute-cursor loop compiles to 208 bytes vs 196. Retail uses the register-save helper and keeps a zero in r31 for the list-end test.

## Watch out
- Build output compares by word index, so a one-instruction shift makes every later row look different. Read the OURS listing instead.
In the code: tools/pediff.py (PEDIFF_OURS), src/shared/ai/aieventmanager/cAIAnimEventProfile.cpp.
