---
title: How destructors get compared and which ones will not match
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 21, tokens: 245948 }
id: l-bf65efc1
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - HANDOFF.md
  - src/shared/ai/streaming/cStreamingDataHolder.cpp
  - src/shared/audioengine/cAudioSurfaceProfile.cpp
  - src/shared/physics/cSurfaceProfile.cpp
  - src/shared/vfx/cVFXSurfaceProfile.cpp
  - src/shared/core/LinearFuncs.cpp
  - src/shared/rws/message.h
  - src/shared/gameobjectmanager/cGameBase.h
  - src/shared/physics/cPickup.cpp
---

## Decided
A deleting destructor is only compared by the build once its mangled symbol is added to the object map; retail inlines only small destructor bodies into it, larger ones stay DIFF but behaviourally right.
In the code: tools/objdiff_map.txt line '??_GClass@@UAAPAXI@Z 0xADDR'.
## Tried and ruled out
Forcing inline or defining the destructor in the class: no effect (no vtable is emitted for an in-class one).
## Watch out
An unnamed vtable's class can be identified by its RetClass virtual, which loads that class's descriptor global.
