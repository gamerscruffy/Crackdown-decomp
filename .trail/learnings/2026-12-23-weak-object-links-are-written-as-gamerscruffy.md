---
title: Weak object links are written as a node pair with a temporary handle record
author: Gamerscruffy
date: 2026-12-23
branch: main
cost: { minutes: 30, tokens: 289321 }
id: l-4b717d71
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/physics/cVehicle.cpp
  - src/shared/physics/cLandVehicle.cpp
  - src/shared/vfx/cGlobalLightManager.cpp
  - src/shared/physics/cDynamicBody.cpp
  - src/shared/vfx/cGlobalLightManager.h
  - src/shared/physics/cTrajectory.cpp
  - src/shared/rws/eventhandler.h
  - src/shared/gamerenderer/cClump.cpp
---

## Decided
Retail's weak object link is a circular list node at obj+0x20 (+4 prev/+8 next). Re-seating a link first builds a stack handle (vtable 82459DA8) on the object's node, unlinks the old target, links the new one, then unlinks the handle. Written as raw offsets with a local struct {vtbl, node, next}.

## Watch out
Ghidra shows the handle as local_30/local_20 with PTR_sub_82459DA8; it is not a real second reference. Constants like DAT_82baddc8 (zero) are table loads, not literals.

In the code: AudioPlatform / cActivityManager.cpp sub_82134E10, cCharacterInterface.cpp sub_822B6E60.
