---
title: Enum exposers are cExposeObject subclasses; filler headers for cCharacterEntityIF/cMission
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 1, tokens: 1549 }
id: l-91dd7823
scope: repo
status: active
src: agent
---

## Decided
- The ~38 callers of 82564F98 (ExposeSetTableNumber) are Expose slot 2 of per-enum cExposeObject subclasses (vtable triplets {821EBD70, name getter, enum fn} at 8207C07x/C10x; slot 1 returns the enum script name, e.g. eMovementType). Class names are PROVISIONAL (cExposedEnum_<enum>).
- cCharacterEntityIF.h (0xA90 filler) and cMission.h (0xD0 filler) are a user-approved one-off exception to the no-padding rule; 82159F78 is cCharacterEntityIF::SetMission (+0xA90 bool, +0xA94 mission).
## Tried and ruled out
- Seeding cCharacterEntityIF layout from CD2: CD2 is 0x540, retail 0xAB0.
## Watch out
- SpawnNPCWithScript differs only by stack frame (0xb0 vs 0xa0): retail did not inline SpawnNPC into it.
