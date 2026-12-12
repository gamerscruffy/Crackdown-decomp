---
title: Derived prototypes start their members at 0xD0 because the game base prototype is padded to that size
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 8, tokens: 101106 }
id: l-96a8ce39
scope: repo
status: active
src: agent
touches:
  - src/shared/props/Constrained/cSupplyEntryPoint.h
  - src/shared/props/Constrained/cSupplyEntryPoint.cpp
  - src/shared/phantombody/cCharacterPickup.h
  - src/shared/phantombody/cCharacterPickup.cpp
  - HANDOFF.md
  - src/shared/phantombody/cPhantomBody.h
  - src/shared/phantombody/cPhantomBody.cpp
  - src/shared/gameobjectmanager/cGameBase.h
  - src/shared/vfx/cAmbientVFX.cpp
  - src/shared/vfx/cAmbientVFX.h
---

## Watch out
sizeof(cGameBasePrototype) is 0xD0, not 0xC8 (members end at 0xC8 but alignment pads it). A derived prototype must start its own members at 0xD0; a filler array up to 0xD0 pushes every field 8 bytes late. Showed up as lbz 0xE8 vs 0xE0 in a diff.

In the code: src/shared/gameobjectmanager/cGameBase.h (cGameBasePrototype); check with template Show<sizeof(X)>::x error trick.
