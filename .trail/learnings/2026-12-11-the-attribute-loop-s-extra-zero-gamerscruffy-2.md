---
title: "The attribute loop's extra zero is unexplained, and neither iterator shapes nor an out-of-file zero fixes it"
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 12, tokens: 106391 }
id: l-1d9cffc9
scope: repo
status: active
replaces: l-380f4040
src: agent
touches:
  - src/shared/character/cGameDamageProfile.h
  - src/shared/character/cGameDamageProfile.cpp
  - src/shared/explosionmanager/cExplosionManager.h
  - src/shared/rws/attributes.h
  - src/shared/audiologic/Logic/cAudioPositionProfile.cpp
  - src/shared/vfx/cSkidMarks.cpp
  - src/shared/vfx/cAmbientVFX.h
---

## Decided
Leave attribute handlers `functional` when the only difference is the loop test. Retail keeps a zero in a register (or subtracts an immediate 0) and tests the next offset through it; ours compares directly.

## Tried and ruled out
Nested chunk iterator, reference/template/subtraction forms of IsFinished, a for loop, comparing against an empty packet. Also an external global zero (const or not), which gets loaded from memory, and an external function returning zero, which stays a call.

## Watch out
The shortest case to experiment on is the handler whose loop never advances (an original bug), 4 bytes short.

In the code: RWS::CAttributeCursor::IsFinished in src/shared/rws/attributes.h; cGraphSeedPoint::HandleAttributes (821BFFF8).
