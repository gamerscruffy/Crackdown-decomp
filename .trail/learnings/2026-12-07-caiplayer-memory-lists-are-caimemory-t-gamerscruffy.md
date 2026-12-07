---
title: "cAiPlayer memory lists are cAIMemory<T> std::lists; AI events from the pool"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 14, tokens: 223452 }
id: l-645de8ae
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cAIMemory.h
  - HANDOFF.md
  - README.md
  - src/shared/ai/Team/cTeam.cpp
---

## Decided
cAiPlayer +0xBA0..+0xBF0 are five 0x14-byte cAIMemory<T> (src/shared/ai/cAIMemory.h, path ai/cAIMemory.h from 2007 Release assert): std::list<T, cAllocator<T, eMem_AI>> + max entries (+0xC) + max age (+0x10). Records: cAIMemoryRecord (vtable 8207C0C8: IsCurrent/IsSameEntity/Refresh, no virtual dtor), cAIDamageRecord (8207C0D4, adds Refresh(const cAIDamageRecord&) slot 3). Event subclasses named by CD2's c<Name>Event convention (PROVISIONAL), e.g. cTeamLeaderChangedEvent; cAIEvent::operator new allocates from g_AIEventPool (82BACF90).
## Watch out
Remember 8217A688 and 8217AAE0 are two instantiations over 0x18-byte records whose vtables ICF-fold to 8207C0C8: +0xBDC/+0xBF0 hold a second, unnamed record class. 821F39E8 (enemy score) has no prologue: reads r1/r10 of its caller, not a normal function.
