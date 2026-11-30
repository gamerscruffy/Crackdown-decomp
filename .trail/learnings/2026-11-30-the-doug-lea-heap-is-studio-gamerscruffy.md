---
title: "The Doug Lea heap is studio-edited dlmalloc 2.8.x; transcribe the binary, not stock malloc.c"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 11, tokens: 217059 }
id: l-939b1b88
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/dlmalloc.h
  - src/shared/fundamental/dlmalloc.cpp
---

## Decided
The retail heap at 8237DB48..8237F740 is fundamental\dlmalloc.cpp (the file name comes from Burn's PDB), built with USE_DL_PREFIX and extern "C" names dlmalloc/dlfree. The old provisional names DougLea_Malloc/DougLea_Free are gone. Config: WIN32, USE_LOCKS 0 (callers hold cAllocationTypeSize::m_DLHeapLock), INSECURE 1, FOOTERS 0, no MORECORE. Only the functions malloc and free reach are reproduced; the linker discarded the rest of malloc.c.

## Watch out
It is not stock 2.8.3, even though the struct layout matches 2.8.3 exactly (granularity_align without "- 1", malloc_state 0x1c8):
- init_mparams hardcodes 64K page and granularity, sets magic unconditionally, and never sets gm->mflags. sys_alloc sets m->mflags on first init instead.
- The mmap calls add MEM_LARGE_PAGES.
- There are no EXTERN_BIT/is_extern_segment tests.
- sys_trim has no "pad < MAX_REQUEST" guard. The asm still adds 0x28 to the live pad register, so it was not folded by LTCG.
- release_unused_segments is rewritten. It runs only when USE_NONCONTIGUOUS_BIT is set, pred starts at 0, it skips top, and it requires the pred record inside sp, then moves that record into sp's slot.
Check every edit against the asm before "fixing" it back to stock.

In the code: src/shared/fundamental/dlmalloc.cpp, _gm_ 82D82348, mparams 82D82510.
