---
title: "Script-registered method names reveal virtual slot names, but the registrar is a template framework that must be built first"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 46, tokens: 212328 }
id: l-115b43bb
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/gameobjectmanager/cNonGameBase.cpp
  - src/shared/gameobjectmanager/cNonGameBase.h
  - src/shared/gameobjectmanager/cObjectPrototype.h
  - src/shared/networkcore/cNetBaseManager.cpp
  - src/shared/networkcore/cNetBaseManager.h
---

## Decided
The script registrar for cNonGameBase pairs each exposed name with a pointer-to-member. Thunks that tail-jump through a vtable slot show which virtual slot each name owns, so pair by order in the registrar and name the slot from it.

## Tried and ruled out
- Defining the registrar with the existing sExposed_* / ScriptGlue_* placeholder structs: those are legacy grab-bag code; a real member-pointer functor template framework is needed first.
- Naming a slot from Burn's vtable order plus a constant shift: only holds for a few slots (RetResourceState at +0x84 is provisional).

## Watch out
- Functions without .pdata (RetProtoTypeName 8239DB40, vcall thunks, SpawnFromPrototype) have no tracker row, so build.py cannot verify them.
- reg.py takes the address WITHOUT 0x (e.g. 82399B00=Name); with 0x it silently registers nothing.
- Virtual_D8 and Teleport are 4 and 24 bytes off.

In the code: src/shared/gameobjectmanager/cNonGameBase.{h,cpp}, registrar retail 82398350, work/reg.py.
