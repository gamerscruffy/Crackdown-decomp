---
title: "Particle node Update overrides are blocked because retail's node attribute block differs from Burn's"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 30, tokens: 452214 }
id: l-90f840d5
scope: repo
status: active
src: agent
touches:
  - src/shared/vfx/renderstateutil.h
  - src/shared/vfx/VFXTexture.cpp
  - HANDOFF.md
---

## Decided
Retail's per-node Attributes block is not Burn's 0x80-byte struct (Burn has LocalTime at +0x50). Retail's Update overrides read time at +0x70 and fields at +0x7C/+0x80/+0x88/+0x90, so the Burn layout can't be reused. The overrides stay todo until the retail layout and the keyframe evaluator functions they call are identified. Those evaluators are not in the function list.

## Watch out
Node factories are template instantiations that share one shape: operator new with eMem_Effects (0x2c), header cParticleEffectNode.h, line 0x171. Their destructors clear ms_pFactoryMap[id]. The mapping from factory id to node class is still unknown, so don't guess class names.
VFX texture lookups go through a lazily loaded d:\vfx_textures.tpk (VFX::cTexturePack, retail vfx/texfile.cpp). A miss falls back to D3DX loading the loose file.

In the code:
- Node Update overrides: 825E88E0, 825E9138, 825EA6C8, 825EB818, 825EDAC8
- Node factories: from 825F6270
- Factory map: 82D9D678
- Texture pack: src/shared/vfx/texfile.h/.cpp and VFXTexture.h/.cpp
