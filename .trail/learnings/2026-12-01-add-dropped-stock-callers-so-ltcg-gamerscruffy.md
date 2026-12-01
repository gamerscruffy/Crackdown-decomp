---
title: Add dropped stock callers so LTCG stops folding constants into shared helpers
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 10, tokens: 120206 }
id: l-57db22d0
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/dlmalloc.cpp
  - src/shared/fundamental/cThread.cpp
  - src/shared/fundamental/cThread.h
  - src/shared/fundamental/cRandManager.cpp
  - src/shared/fundamental/LocString.cpp
---

## Decided
Retail keeps sys_trim's pad live (addi r11,r4,0x28) even though its only retail caller, dlfree, passes 0. Stock malloc.c's dlmalloc_trim(pad) was compiled too and is a second caller, so LTCG could not fold pad. We add dlmalloc_trim; our /OPT:NOREF build keeps it, and the fold disappears like in retail. release_unused_segments must be __forceinline (it was out of line in ours).

## Watch out
Left out of retail by the linker does not mean never compiled: an unreferenced stock function can still change LTCG constant propagation. init_top is inlined into retail sys_trim but called out of line in ours.

In the code: src/shared/fundamental/dlmalloc.cpp (dlmalloc_trim, release_unused_segments), dlmalloc.h
