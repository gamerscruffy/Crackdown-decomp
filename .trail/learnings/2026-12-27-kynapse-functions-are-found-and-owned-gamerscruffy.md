---
title: Kynapse functions are found and owned through the class-key vtables
author: Gamerscruffy
date: 2026-12-27
branch: main
cost: { minutes: 61, tokens: 293127 }
id: l-526a8449
scope: repo
status: active
src: agent
touches:
  - work/add_weap4.py
  - work/add_ns14.py
  - work/add_dtors.py
  - HANDOFF.md
  - src/shared/equipment/Weapon/cWeapon.cpp
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.h
  - src/shared/physics/cShapeCast.cpp
  - src/shared/character/cCharacter.cpp
  - src/shared/props/Constrained/cTeleporterDoor.cpp
---

## Decided
Owner of a Kynapse function = the class whose GetClassKey sits in the same vtable; tables with no class key stay todo.
In the code: work/kyvt.py lists todo slots; names are CClass_SlotN_ADDR (SlotN = vtable index), PROVISIONAL.

## Tried and ruled out
Wider vtable scans run into the next table and attribute slots to the wrong class.

## Watch out
Folded XML getters are inlined into _stricmp badly: bind the node name to a local first, or the string load is hoisted and the function diffs heavily.
