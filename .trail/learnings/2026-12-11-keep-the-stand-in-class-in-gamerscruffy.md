---
title: Keep the stand-in class in script method exposure unless the real class uses multiple inheritance
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 35, tokens: 483058 }
id: l-cdb0d286
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/missionmanager/cBaseMission.cpp
  - src/shared/ai/missionmanager/cBaseMission.h
  - src/shared/ai/missionmanager/cCheckPointMission.cpp
  - src/shared/ai/missionmanager/cCheckPointMission.h
---

## Decided
Exposure stand-in classes (cExposedTarget_*) are swapped for the real class only when the real class uses multiple inheritance. Otherwise the stand-in stays, even after the real methods are written.

## Tried and ruled out
Replacing the time of day stand-ins with the real class broke a matching exposure function: the member function pointer size differs between the two, which changes the generated code.

## Watch out
Re-check the exposure function's MATCH after any such swap; it still compiles and links when wrong.

In the code: src/shared/script/ScriptMethodExposures.cpp (ExposeMethods_825656C8), src/shared/sim/cTimeOfDay.h
