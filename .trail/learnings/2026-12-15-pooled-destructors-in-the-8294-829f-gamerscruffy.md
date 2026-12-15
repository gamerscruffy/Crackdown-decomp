---
title: "Pooled destructors in the 8294-829F range cannot be matched, and a callee with no .pdata row must be decompiled for its callers to match"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 62, tokens: 266215 }
id: l-e07bcdc9
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/aieventmanager/cAIEvent.cpp
  - src/shared/ai/aieventmanager/cActionFinishedEvents.h
  - src/shared/ai/aieventmanager/cCamAnimEvent.h
  - src/shared/ai/aieventmanager/cFireEvents.h
  - src/shared/ai/aieventmanager/cTargetedEvent.h
  - src/shared/ai/aieventmanager/cZoneEvent.h
---

## Decided
- Leave the 8294-829F pooled deleting/array destructors `functional`: retail uses record-form `clrlwi.`/`clrrwi.` plus a cr0 branch, ours emits `clrlwi` + `cmpwi` (+4 bytes). Same symptom as the 82A0xxxx range.
- When retail keeps volatile registers (r6-r8) live across a call, the callee uses a custom LTCG convention; write that callee's body in the build (with `__declspec(noinline)`) or the caller will not match.

## Tried and ruled out
- Five source rewrites of the destructor flag test (unsigned/int/!= 0/== 0/bitfield): output unchanged.
- Indexed-store operand-order rewrites for the `sthx` diff in the log writer: no effect.

## Watch out
- A static helper shared by several functions is emitted as a call unless `__forceinline`; match needs the inlined copy.
- For `p ? x : 0` after a placement new, keep an explicit if/else assigning a second pointer, or the compiler emits `mr r4,r3` before the null test.

In the code: docs/BLOCKED.md, src/shared/physics/cVehicleController.cpp, src/shared/hud/base/HUD_cTimer.cpp
