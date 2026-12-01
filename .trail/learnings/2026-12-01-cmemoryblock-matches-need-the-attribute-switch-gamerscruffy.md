---
title: "cMemoryBlock matches need the attribute switch with an explicit Normal case, out-of-line Instance and SizeActual, and Zero read before Size"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 13, tokens: 125539 }
id: l-c2d2a9b3
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/Memory.cpp
  - functions.csv
  - README.md
---

## Decided
- cMemoryBlock::Attributes() must list `case Normal:` explicitly and fall back to Normal after the switch; retail's inlined chain tests 0x53 first. Merging Normal with default drops that compare.
- SizeActual is `Attributes().Alignment() + Attributes().Size() + 0x18` (two separate Attributes() calls).
- cAllocationTypeSize::Instance and cMemoryBlock::SizeActual are pinned __declspec(noinline): retail Allocate/Deallocate call both out of line. This also matched Deallocate and cMemoryLimit::CurrentUsage.
- Allocate/AllocatePhysical: `bool bZero = attrs.Zero(); unsigned int nSize = attrs.Size(); memset(MemoryUser(), bZero ? 0 : fill, nSize);` puts the size load before the branch like retail.
- cMemoryBlock(void*) matches with a signed switch on the header type and `m_Attributes_X = cMemoryAttributes_X(...)` (operator= skips the vptr).

## Tried and ruled out
Allocate (82380A78) is left at 7 words: retail holds pUnaligned in r28 and the aligned temp in r29, ours swaps them. No effect: declaration order, void*/uint typing, multi-statement or pointer-arithmetic alignment, inline align expression, header reference local. Worse: store-before-null test, if/else body, inline locked-dlmalloc helper.

## Watch out
cMutex::TryToLock (82378E70) is marked matched in functions.csv but build.py reports DIFF (16/52 bytes) already before this session's edits.

In the code: src/shared/fundamental/Memory.h (Attributes, Instance, SizeActual), Memory.cpp (cMemoryBlock methods)
