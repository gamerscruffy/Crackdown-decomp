---
title: "The game overrides XMemAlloc and XMemFree, so all XDK library allocations go through the memory manager"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 4, tokens: 117220 }
id: l-0c2cc0d6
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/fundamental/Memory.cpp
  - src/shared/fundamental/Memory.h
---

## Decided
Retail 823818E0/82381960 are the title's XMemAlloc/XMemFree (311/241 callers from D3D, XAudio, XUI, VFX...):
they build a cMemoryBlock from cMemoryAttributes_XTL(size, XALLOC_ATTRIBUTES). The plain global
operator new(size_t) (823816E0) uses eMem_Default_New; operator delete / delete[] (82381778/823817B8) pass
ctor type 1/2. Memory.cpp's code ends at XMemFree; 823819A0 onward is cLocalisedString.cpp.
## Watch out
eMemType_XTL value 18 is Game (ids 0x00-0x7f), not "None": Normal/Contiguous report it. Retail has 20 XTL
entries: Burn's 0..18, then 19 = Other. Allocator-id mapping and the XALLOC bitfield positions are in
cMemoryAttributes_XTL::XTLMemoryType/Alignment. The physical alignment switch has no case for 13 (8K),
kept as an ORIGINAL BUG. The memory budget object (82DE2664, 0x7a0 bytes) has no name in any build or in
Burn; cMemoryBudget/CreateMemoryBudget/Usage are provisional.
In the code: src/shared/fundamental/Memory.cpp (XMemAlloc, cMemoryAttributes_XTL::*, cMemoryBudget).
