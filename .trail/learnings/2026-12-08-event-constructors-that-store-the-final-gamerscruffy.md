---
title: Event constructors that store the final vtable before linking their entity pointer declare that pointer in the concrete class
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 11, tokens: 81123 }
id: l-1b65d1b9
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/aieventmanager/cNPCEvent.h
---

## Decided
Retail out-of-line AI event constructors (AIE_FRIENDLY_FIRE..AIE_ENEMY_DETECTED, and 82140298) store the concrete class's vtable triple right after the cAIEvent call, then construct the cSafeDeletablePointer m_pEntity (+0x40). That order only comes out when m_pEntity (and the position) are members of the concrete class. A common base holding m_pEntity leaves an intermediate vtable triple before the link-in and the final triple after it, because the link-in writes through pEntity and may alias `this`. Shared vtable slots (HasSource 82140458, RetScriptPosition 82149170) are identical bodies folded by the linker.

## Tried and ruled out
- Base default-constructs m_pEntity and the derived body assigns it: one vtable triple, but the null store/reload and unlink check survive (236 vs 192 bytes).

## Watch out
cTeamEntityEvent (the team events) still keeps m_pEntity in the base. It is unverified because none of its posters match yet, and it probably needs the same change.

In the code: src/shared/ai/aieventmanager/cNPCEvent.h, cAIEvent.cpp ctors 82140388/498/568/638.
