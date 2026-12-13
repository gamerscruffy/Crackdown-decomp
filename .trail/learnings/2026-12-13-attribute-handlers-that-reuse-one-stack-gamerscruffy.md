---
title: Attribute handlers that reuse one stack word for every float need a function-scope union
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 14, tokens: 138765 }
id: l-cacc8bd9
scope: repo
status: active
src: agent
touches:
  - src/shared/vfx/cGlobalLightManager.cpp
  - src/shared/ai/missionmanager/cMission.cpp
  - src/shared/physics/cTransformingCar.cpp
  - HANDOFF.md
  - tools/pediff.py
  - src/shared/fundamental/cThread.cpp
  - src/shared/physics/cTransformingTruck.cpp
  - src/shared/fundamental/cParser.cpp
  - src/shared/fundamental/cVectorip.h
  - src/shared/gameobjectmanager/cObjectPrototype.cpp
---

## Decided
When retail swaps every float case through the same stack word, declare one float/integer union at the top of the handler and pass it to the inline swap, because this gives the retail frame size.

## Tried and ruled out
Calling the shared float swap helper in each case, because every inline copy then gets its own stack slot and the frame grows by 16 bytes.

## Watch out
The remaining loop-test difference is a separate compiler quirk, so the handler still will not match because of it.

In the code: SwapFloatInto in src/shared/physics/cTransformingCar.cpp.
