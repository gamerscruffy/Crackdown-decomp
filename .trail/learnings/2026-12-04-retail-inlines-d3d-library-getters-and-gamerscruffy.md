---
title: "Retail inlines D3D library getters and setters, so device field accesses in retail come from ordinary D3D calls"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 14, tokens: 216019 }
id: l-b8f05039
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Decided
Retail functions that read or write D3DDevice fields directly (texture slot at device+(stage+0xBFA)*4 with an AddRef, fetch-constant bitfields at device+0x400+stage*0x18, dirty bits at device+0x18) are written as normal D3D calls: D3DDevice_GetTexture, D3DDevice_GetSamplerState_*, SetSamplerState_*, SetTexture. Those are not inline in d3d9.h; the link pulls them from the LTCG build of the D3D library, which inlines them. Don't model the device's private fields to reproduce them.

## Watch out
The particle code's sampler save/restore is VFX::SamplerState (Burn renderstateutil.h, 0x18 bytes: Texture, MipFilter, MinFilter, MagFilter, AddressU, AddressV), with inline Save and Restore. Retail keeps out-of-line copies of both, with 13 callers each, so look there before you write sampler code by hand.

In the code: Save 825A72F0, Restore 825A73B8, cParticleEffectResource ms_OldSampler[4] at 82D9D880, SetParameterTexture 825E6B58. Restore calls SetSamplerState_MinFilter 826B1180 and MagFilter 826B1308.
