---
title: "Retail explosion classes predate Burn's, so take field order from retail's attribute handler"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 11, tokens: 228585 }
id: l-27f80d46
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cLinkedListItem.h
  - src/shared/fundamental/cSafeDeletablePointer.h
  - src/shared/fundamental/cSafeDeletable.h
  - src/shared/fundamental/cPool.h
  - src/shared/explosionmanager/cExplosionLevelInfo.h
  - src/shared/explosionmanager/cExplosionEffect.h
  - src/shared/explosionmanager/cExplosionEffectManager.h
  - src/shared/explosionmanager/cExplosionEffect.cpp
  - src/shared/explosionmanager/cExplosionEffectManager.cpp
---

## Decided
- Retail cExplosionLevelInfo is 0x60 (Burn 0x80). Its HandleAttributes (823733A0) gives the field map: IDs 0..10 keep Burn's CMD_ order, then 11 = DecalRadius, 12 = ExplosionSoundVolume (no UV/acid/freak-death VFX or camera shake yet).
- cExplosionEffect is 0x20E0 like Burn but has no decal position; it copies VFX scale, decal radius, effect level and water VFX ID from the level info. Retail Initialise takes (instigator, attacker, bForCrowd, info, mtx, detType, materialId, bVisible, bApplyDecal), not Burn's (info, tExplosionData).
- 82373288 sums every effect scalar for a desync-style checksum in the manager (caller 82374298); named RetChecksum provisionally.

## Watch out
- ExplosionTime is converted with (int)fTime * 1000 (fctiwz before mulli): kept and marked ORIGINAL BUG.
- cExplosionManager sits at different offsets than Burn: effect manager at +0x170, its pool at +0x180, singleton pointer 82DE2644, size 0x91980.

In the code: src/shared/explosionmanager/*.
