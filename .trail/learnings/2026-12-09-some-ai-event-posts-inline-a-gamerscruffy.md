---
title: "Some AI event posts inline a second pool allocate that falls back to AllocateNormalForced, not the out-of-line Allocate"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 9, tokens: 57915 }
id: l-8fb35daa
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/aieventmanager/cSoundEvent.h
  - src/shared/ai/aieventmanager/cPainVocalEvent.h
  - src/shared/script/cSmallBlockAllocator.h
  - src/shared/ai/Team/cTeam.cpp
---

## Decided
Retail has two pool-allocate shapes for AI events. Most posters call cSmallBlockAllocator::Allocate (82140960) out of line, and its fallback is FunMalloc with the cSmallBlockAllocator.h file/line (line 0x5B). cTeam::RemoveEntity, RemoveEnemy and AddEnemyWithPosition instead inline a free-list pop whose fallback is an inlined AllocateNormalForced(size, 16, memType). The 0x53 in that inlined code is eMemoryAttributeType_Normal, not a line number. We model it as a separate __forceinline cSmallBlockAllocator::AllocateInline (PROVISIONAL name). Allocate stays noinline for every other poster.
The team entity events (member added/removed, enemy added/removed/status changed) now own m_pEntity and HasSource themselves, like the NPC events. With a cTeamEntityEvent base, the inlined ctor stored the base vtables and then the final ones; retail stores only the final ones.

## Watch out
cTeam::RemoveEntity is still functional: 660 bytes vs retail's 676, and retail's frame is 0x110 vs our 0xF0. Retail keeps m_Members' end in a register for the search loop, but ours reloads it every iteration. cTeamEntityEvent.h is now unused.
Out-of-line base ctors such as cSoundEvent (82140718) need __declspec(noinline) or LTCG inlines them into the derived ctor (cPainVocalEvent).

In the code: src/shared/script/cSmallBlockAllocator.h (AllocateInline), src/shared/ai/Team/cTeam.cpp, src/shared/ai/aieventmanager/cTeam*Event.h, cSoundEvent.h, cPainVocalEvent.h.
