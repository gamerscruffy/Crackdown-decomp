---
title: "Attribute readers are found through each class's vtable and are quick to write from a decoded switch table"
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 83, tokens: 1063555 }
id: l-7cd86dd7
scope: repo
status: active
src: agent
touches:
  - work/cases.py
  - HANDOFF.md
  - docs/BLOCKED.md
  - src/shared/fundamental/Matrix.h
  - src/shared/equipment/Weapon/ccWWeapon.cpp
---

## Decided
- Find a class's attribute handler from its constructor: the vtable stored by the constructor holds it in the slot at +4. Handlers built this way compile and link with the same calls and member offsets, so they count as functional even when size differs.
- Large switch handlers are mostly one-line stores. Decode the jump table into one line per case block, classify the regular ones by script, and hand-read only the rest. Source case order is retail code layout order.

## Tried and ruled out
- Chasing byte matches on the large handlers: retail stops inlining the float byte-swap partway through and uses separate vector temporaries per case; neither is reproduced by writing the obvious source.

## Watch out
- Some handlers need types that are not modelled yet (vehicle wheels and engine); those are logged in docs/BLOCKED.md.

In the code: work/pn/handlers.py, work/cases.py, work/pn/classify.py, work/pn/fire.py (generator example).
