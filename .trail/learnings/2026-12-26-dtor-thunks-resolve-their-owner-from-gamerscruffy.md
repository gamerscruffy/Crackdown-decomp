---
title: "Dtor thunks resolve their owner from the dtor body's first class-specific vtable store, not from address neighbours"
author: Gamerscruffy
date: 2026-12-26
branch: main
cost: { minutes: 47, tokens: 337858 }
id: l-5e464d14
scope: repo
status: active
src: agent
touches:
  - "-h"
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/activitymanager/LongDistanceProps/cLongDistancePropManager.cpp
  - src/shared/activitymanager/cActivityManager.cpp
  - src/shared/ai/agents/vehicleagents/cGenericVehicleAgent.cpp
  - src/shared/ai/aieventmanager/cDamageEvent.cpp
  - src/shared/ai/aieventmanager/cDamageEvent.h
---

## Decided
A this-adjusting deleting-dtor thunk is written into a class file only when the dtor body's vtable stores at the thunk's offsets include a Vtbl_ already extern'd in that file.

## Tried and ruled out
- Guessing the class from the shared DeletingDtor's address neighbours: folded dtors serve several classes, so nine thunks had to be reverted.
- Shared base vtables (82074DC4, 820ACE24, 820E5958) as owner evidence: they appear in many classes.
- Small todos between two event-class neighbours: scan exhausted, remaining ones are logged in BLOCKED.md.

## Watch out
In the code: work/vres.py, work/dtgen.py. cTransformingCar needed `extern DeletingDtor_824B7548` before dtgen could compile it.
