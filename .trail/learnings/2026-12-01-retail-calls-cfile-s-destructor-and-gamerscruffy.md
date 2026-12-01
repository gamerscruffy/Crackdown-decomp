---
title: "Retail calls cFile's destructor and reads out of line except in tiny destructors, so the .str loader gets per-file /Ob1 and pinned cFile reads"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 20, tokens: 185089 }
id: l-589928e4
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/LocString.cpp
  - src/shared/fundamental/cString.h
  - tools/tuflags.txt
  - src/shared/fundamental/cFile.cpp
  - src/shared/fundamental/Memory.cpp
  - src/shared/fundamental/cLocalisedString.cpp
---

## Decided
- cFile::ReadUInt32 / ReadUInt16 and FunMalloc are pinned noinline (retail never inlines them in the
  .str loader). Retail inlines ReadUInt16 only in the index and data readers; those sites call the
  modelling-only cFile::ReadUInt16_Inlined (same pattern as IsEOF_Inlined). SwapBytes moved to cFile.h for it.
- ReadLocStringData matches only as an indexed loop (`pData[i] = ReadLocStringChar(File)`) with the
  wide ReadChar shape in a forceinline helper; a pointer/count-down loop gives a register swap.
- cLocalisedString::Term: `delete pString` is written out (TidyInLoop + cMemoryBlock(p, New) + Deallocate);
  calling operator delete lets our build share one stack slot for both cMemoryBlocks, retail uses two.
  Its loop condition is `size() != 0`, not `!empty()`.
## Tried and ruled out
- noinline on ~cFile: retail calls it out of line from 14 functions (LoadLocStringBlob included) but
  inlines it into the deleting dtor, ~cFileASync and ~cLexer, which then regress. /Ob1 on LocString.cpp
  does not stop it (cross-module inlining follows the callee's module), nor does #pragma inline_depth(1).
- noinline on the basic_string copy ctor (retail 82620FC0, called out of line by cLocalisedString::Load):
  regresses the matched cLocalisedString::GetLocalisedPath and cString::GetParentDir, which inline it.
## Watch out
- LoadLocStringBlob (25 words, only ~cFile inlined) and cLocalisedString::Load (copy ctor) are left at
  DIFF for that reason. In the code: tools/tuflags.txt has LocString.cpp -Ob1 (81 -> 25 words).
