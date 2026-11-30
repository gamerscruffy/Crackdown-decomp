---
title: Recognise inlined safe-deletable pointer code by its two vtables and the +0x20 upcast
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 11, tokens: 228585 }
id: l-663fb37d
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
- Assigning a raw pointer to a cSafeDeletablePointer member is fully inlined: a stack temporary gets vtable 8207B734 (every cSafeDeletablePointer<T> folds to it), links itself after target+0x20+4, the member unlinks/relinks, then the temporary unlinks and gets vtable 820E5958 (cLinkedListItem, the last destructor level). Model it as `m_p = pRaw;` with the headers in fundamental, not as hand-written list code.
- Retail cGameBase (and cCharacter, derived at +0) has its cSafeDeletable base at +0x20, not Burn's +0x1c. cExplosionEffect.cpp carries a PROVISIONAL cGameBase stand-in that models only that offset; replace it with the real header once gameobjectmanager is decompiled.

## Watch out
- Each TU has its own copy of a header constant block (int 0,1,2,100 then float 0,1,2,100,pi,1e-6,0.25,...). explosionmanager's copy is at 82C3E364/82C3E374, cClass's at 82C3E3F0. Retail reloads them after every store, so the code reads a variable (declared extern g_nZero / g_fZero, provisional names), not a literal.

In the code: src/shared/fundamental/cSafeDeletablePointer.h, cLinkedListItem.h, src/shared/explosionmanager/cExplosionEffect.cpp; retail 82371DE0, 82372070.
