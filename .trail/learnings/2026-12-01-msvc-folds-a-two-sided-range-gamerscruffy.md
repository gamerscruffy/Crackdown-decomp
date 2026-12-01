---
title: "MSVC folds a two-sided range check on one variable; re-read the expression per compare to keep retail's two compares"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 13, tokens: 128624 }
id: l-f2e4a780
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.cpp
---

## Decided
Retail cMemoryAttributes_XTL::XTLMemoryType does `cmplwi 0xC0 / blt / cmplwi 0xFF / bgt`. Writing
`id >= 0xC0 && id <= 0xFF` on a local (or nested ifs, or XDK enum constants, or inside `default:`) always
folds to `subi; cmplwi 0x3F`. Re-extracting the bitfield for each side of the && keeps both compares.

## Watch out
Switch case ORDER in source decides the order of the return blocks; when retail's blocks look scrambled,
reorder cases to match. Allocator IDs must follow the real XDK eXALLOCAllocatorId_* enum (xbox.h), not a
guessed sequence. A dense switch only becomes a jump table when every small value has a case (add the
explicit `case 2:` even if it equals the default).

## Tried and ruled out
FunMalloc_Contiguous / FunRealloc r10-r11 swap: if-vs-ternary alignment, named attrs local, type in the
cMemoryBlock ctor init list, and one generic cMemoryBlock(const cMemoryAttributes&) ctor (that one breaks
four matched functions).

In the code: src/shared/fundamental/Memory.cpp (XTL_ALLOCATORID used twice in the middleware check).
