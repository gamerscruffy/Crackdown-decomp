---
title: Script-exposed method names evidence the owner of tiny accessors
author: Gamerscruffy
date: 2026-12-24
branch: main
cost: { minutes: 12, tokens: 193315 }
id: l-1a6bde7a
scope: repo
status: active
src: agent
touches:
  - src/shared/script/ExposedStandIns.h
  - src/shared/script/ScriptMethodExposures.cpp
  - HANDOFF.md
  - src/shared/physics/cVehicle.cpp
  - src/shared/character/cCharacter.cpp
  - src/shared/character/cCharacterInterface.cpp
  - src/shared/character/cCharacterInterface.h
  - src/shared/gameobjectmanager/cGameBase.h
---

## Decided
Tiny todo functions (vslot forwarders, raw-offset getters/setters, 12 B global getters) get their name and owner class from the script exposure tables, not from neighbours.

## Watch out
Folded identical bodies share one address across several script names and classes. Only write a function for a class when its field offsets match that class's ctor and other methods. Static getters take their owner from the table's class (the table holding other methods of that class).

In the code:
- src/shared/script/ExposedStandIns.h: cExposedTarget_ADDR { void Name(); }
- src/shared/script/ScriptMethodExposures.cpp: ExposeMethods_<ADDR> tables; find with grep -o 'Name", MethodPayload(&cExposedTarget_[0-9A-F]*'
- work/exp_todo.py lists todo functions <=100 B named in ExposedStandIns.h
