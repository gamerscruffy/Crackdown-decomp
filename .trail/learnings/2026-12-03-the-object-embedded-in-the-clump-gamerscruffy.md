---
title: "The object embedded in the clump at +0x40 is the damage morph manager, and list nodes must not be constructed by the pool"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 16, tokens: 215602 }
id: l-e16a04e2
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/damage/cDamageMorphManager.cpp
  - src/shared/damage/cDamageMorphManager.h
  - src/shared/fundamental/cPool.h
  - src/shared/fundamental/cQList.h
  - src/shared/fundamental/cQPool.h
  - src/shared/gamerenderer/cClump.cpp
  - src/shared/gamerenderer/cClump.h
---

## Decided
The 0x94-byte object at cClump+0x40 is Damage::cDamageMorphManager (30 source slots, a node list of morph sections, a dirty flag, a float). Its reset body is shared with the pool-exhausted failure path of the DMG_ section set-up. Pool headers were merged: cQPool.h only includes cPool.h.

## Tried and ruled out
Including cQPool.h and cPool.h together: both define Fun_Runtime::cPool and cannot coexist. Using cPoolBase::GetOne for list nodes: its placement new needs a default constructor, which hash-table nodes lack, so lists use GetOneRaw.

## Watch out
tools/fn.py maps an address without .pdata (a leaf such as 8236AE88 or 8246DEF8) onto the enclosing function; read those with ppcdis directly. Vtable slots can be found by scanning default.pe for the big-endian function address. The two manager functions differ from retail by one prologue word because retail reads the 0.0 constant (82BAE024) from memory.

In the code: src/shared/damage/cDamageMorphManager.cpp, src/shared/fundamental/cQList.h (AddTail, Clear), src/shared/fundamental/cPool.h (GetOneRaw, ReturnOneInline).
