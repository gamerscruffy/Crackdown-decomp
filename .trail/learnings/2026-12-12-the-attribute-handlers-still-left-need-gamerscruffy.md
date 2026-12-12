---
title: "The attribute handlers still left need missing types modelled first, not more generated code"
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 30, tokens: 415806 }
id: l-835e160f
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/E3_CollisionBarrier/E3_CollisionBarrier.cpp
  - src/shared/animation/cAnimationProfile.cpp
  - src/shared/animation/cAnimationProfile.h
  - src/shared/animation/cCommonAnimProfile.cpp
  - src/shared/animation/cCommonAnimProfile.h
  - src/shared/audiologic/Logic/cAudioEngineProfile.cpp
---

## Decided
Handlers that only store members (scaled floats, bitfields, lookup tables, vectors, globals) were decompiled in bulk. The ones left over are deferred until the things they depend on are modelled.

In the code: 8270FD48 message lookup (824B98D0, 8236A388, 8235A9F8); cGenCharProfile 822C3560 (stateful array index, strlen/RetEffectId calls); 8258E368 (u16 structs, 825896E0); 824428A0 (indexed float stores, 82445008); 8229DA68 (822202D8); cRagdollProfile 822D16F0.

## Tried and ruled out
Running the member-store generator on cRagdollProfile: its large block of default initialisation before the loop defeats the detection of the attribute cursor. Write that one by hand.

## Watch out
821E3508 and 82614A60 look like handlers but are factory-shaped, and 82711D98 is FindAttributeBlock.
