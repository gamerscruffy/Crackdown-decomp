---
title: "Calls through unmodelled vtable slots need real virtuals, not a function pointer cast"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 9, tokens: 22949 }
id: l-db4fb8d8
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/character/cCharacterMotion.cpp
  - src/shared/equipment/cEquipment.cpp
  - src/shared/physics/cDynamicBody.cpp
  - src/shared/physics/cDynamicBody.h
  - src/shared/physics/cVehicle.cpp
---

## Decided
Declare real virtuals behind filler slots when retail calls a high slot on a class whose virtuals are not modelled.

## Tried and ruled out
Casting the vtable entry to a function pointer: same size, but ours loads the slot after copying the vector arguments, retail loads it before.

## Watch out
When a non-virtual overload shares the virtual's name, the compiler places that virtual where the name is first declared. A filler declared between the two lands after the virtual and shifts it by one slot, so declare fillers before the first use of the name.

In the code: cUnmodelledVirtuals in physics/cDynamicBody.h; the cDynamicBody target queries.
