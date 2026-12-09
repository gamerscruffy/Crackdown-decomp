---
title: Force retail store order in MakeNew tails by making the tail stores volatile
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 77, tokens: 287842 }
id: l-a64673cc
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - src/shared/rpg/cExplosivesSkillProfile.cpp
  - src/shared/audiologic/Logic/cAudioPortalsProfile.cpp
---

## Decided
When retail's trailing field stores come out in a different order than ours (e.g. stfs before stw), declare the tail as a `volatile` struct/pointer and write the stores in retail order; the scheduler then keeps that order and the function matches.

## Tried and ruled out
- Volatile only on the last store (cTransformingTruck) does not move the `mr r3,r31` and stays 2 words off.
- Volatile on all vtable stores (cWaterProfile, cAudioControlValueProfile) does not help; the lis/addi interleaving is a register-allocation issue, not store order.

## Watch out
Run builds with `python -I work/runbuild.py`; `tools/build.py` run directly fails on a shadowed `dis` module.

In the code: src/shared/rpg/cExplosivesSkillProfile.cpp (volatile sTail*), src/shared/audiologic/Logic/cAudioPortalsProfile.cpp (volatile 0xd8, 0xd0, 0xd4 stores in that order).

Also: when retail loads a float early but stores it last, hold it in a local, then make the tail stores (including the float store) volatile. Matched cSixWheelerProfile and cEightWheelerProfile MakeNew.
