---
title: A constructor that matches with one caller can stop matching once its second caller is written
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 30, tokens: 327432 }
id: l-02f4cd65
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.cpp
---

## Watch out
Retail's LTCG folds a constant argument shared by every caller into the callee's body. Our build did the same while only one caller existed, so the function reported MATCH. Once the second caller (passing the same constant) was written, our LTCG stopped folding it and the function went back to a diff. build.py --update does not demote rows it marked matched earlier, so the CSV count can then exceed the printed total: compare `grep ^MATCH` from `build.py --all` with the CSV's matched rows and set stale rows back to functional.

In the code: VFX::cParticleEffectResource::cParticleEffectResource (825E6100, owndata=true from both LoadParticles 825E4298 and cParticleEffectResourceHandler::Load 825E5F78; retail ORs 0x80000000 with no branch).
