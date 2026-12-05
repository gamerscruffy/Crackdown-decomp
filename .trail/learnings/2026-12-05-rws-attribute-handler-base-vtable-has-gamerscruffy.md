---
title: "RWS attribute handler base vtable has more slots than our model, so trivial MakeNew classes are blocked"
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 28, tokens: 369776 }
id: l-28a9c641
scope: repo
status: active
src: agent
touches:
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.cpp
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.h
  - src/shared/E3_CollisionBarrier/cDemoSettings.h
  - src/shared/rws/attributes.h
  - src/shared/gameobjectmanager/cGameBase.h
  - src/shared/gameobjectmanager/cObjectPrototype.h
  - src/shared/savegame/cLoadStream.cpp
  - src/shared/gameobjectmanager/cGameBase.cpp
---

## Watch out
Retail's RWS::CAttributeHandler base vtable (82075144) has 13 slots, while rws/attributes.h models only 10. Burn's PDB names the slots up to +0x28: +0x24 HandleDataInNewDesignBuild, +0x28 AllocatedFromFixedPool.
Every RWS entity class we checked (cDemoSettings 82097060, cPersistenceProfile 82074CEC, cAudioLogicRWSScriptObjectInterface 8208824C) overrides:
- +0x24, returning true (82A25DD0, folded); the base returns false (827B76E8).
- +0x2C, a getter returning the class-name string (cDemoSettings 823508E8 -> "cDemoSettings").
That getter is probably a per-class declaration macro.
An empty `class X : public RWS::CAttributeHandler {}` therefore gets the wrong vtable. Don't register such a MakeNew as functional until attributes.h models the extra slots.

## In the code:
src/shared/rws/attributes.h (Virtual_08..Virtual_24 are PROVISIONAL). Burn: orig/pdb_refs/burn/.../attributehandler/cattributehandler.h lines 167-192.
