---
title: RetClass/IsA pairs are the productive small-function family; other windows are library code
author: Gamerscruffy
date: 2026-12-24
branch: main
cost: { minutes: 18, tokens: 221252 }
id: l-78da9a0c
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/E3_CollisionBarrier/E3_CollisionBarrier.cpp
  - src/shared/ai/cAIFileIO.cpp
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/equipment/Weapon/cCWSatchelCharge.cpp
  - src/shared/equipment/Weapon/cSmokeGrenade.cpp
---

## Decided
A 12-byte function loading a class global followed by a 108-byte inlined IsA is a class's RetClass/IsA pair; add both to the owner class file next to MakeNew/RetName.
## Tried and ruled out
Scanning 0x82600000-0x82740000 and the first subagent ranges found almost only Xui/std/D3D library code, thunks and unowned classes; a pair with no named class neighbour (callback lists, cHUDPromptProfile) has no evidenced owner.
## Watch out
In the code: work/add_ria.py inserts the pair after a RetName decl, so classes without RetName (cGangManager) need a manual edit. Pairs loading a global belong to the class owning that global, not the neighbouring RetName class (823C7B00 loads g_pClass_cGangManager).
