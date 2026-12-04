---
title: "A byte match does not prove which virtual slot an override fills: check the vtable before naming it"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 16, tokens: 244788 }
id: l-a059204e
scope: repo
status: active
src: agent
touches:
  - src/shared/gameobjectmanager/cGameBase.cpp
---

## Watch out
- An override body like "clear a member, call the base's X" matches bytes under any virtual name, because the compiled body doesn't encode the slot. cGameBase's 82395EC8 matched as "Term" but sits in vtable slot +0x98 (TermForReuse); the real Term override is 82395E20 at +0x18.
- Always locate the class's vtable (search the big-endian address in .rdata, file offset = VA - 0x82000000, keep hits below 0x200000) and count from the deleting destructor at +0x00 before naming an override.

## Decided
- cGameBase's vtable is 820A1618. Slots: +0x7C LeaveRenderableState (Burn name: it follows EnterRenderableState), +0x104 InitClump, +0x108 TermClump (Burn's order, minus InitUIClump).
- cLODClump::InitLOD gained Burn's bAddToWorld bool: cGameBase::InitClump passes true in r8, but retail's body never reads it.

In the code: src/shared/gameobjectmanager/cGameBase.cpp, cNonGameBase.h (Virtual_80 takes the object and forwards it up the owner chain, retail 82399AE0).
