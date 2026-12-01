---
title: "The memory usage dump needs every string ctor and dtor inlined by hand, and then stalls on stack slot layout like the recursive delete"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 10, tokens: 142927 }
id: l-4310f5a8
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.cpp
  - src/shared/fundamental/cString.h
---

## Decided
- Retail MemoryLimitTerm (8237FDE8) inlines construction and destruction of every string in the loop body and the outer fileName's destructor, but keeps operator+(str, ptr) (82211E38), _Tidy (8213BFF8) and assign(str,0,npos) (8213C1C0) out of line. Modelled with raw storage (MEM_LOOP_STRING, struct-typed) + InitInLoop/TidyInLoop, a noinline specialisation of std::operator+(wstring, const wchar_t*), cString::CopyConstructInPlace for fileName, and MemoryLimitExceeded forced inline. 261 -> 195 differing words, prologue and string setup match.
## Tried and ruled out
- Placement new into the storage for fileName: adds a stray store (stw r28,0xb0) at the top; use CopyConstructInPlace instead.
- char-array storage vs struct storage: slots do move with the storage type, but neither reproduces retail's 0x290 frame (retail gives the pad string's inlined cMemoryBlock its own slot at 0x1d0, and blocks at 0x110/0x150).
## Watch out
- Remaining: slot offsets, r26/r27 register swap, RetMaxMemTypeAllocated indexing (retail add r11,Instance,offset + ld 0x290; ours pre-biased index 0x290..0x4d0). Same stack-slot blocker as cFile::DelTree.
In the code: src/shared/fundamental/Memory.cpp MemoryLimitTerm, src/shared/fundamental/cString.h (operator+ specialisation, CopyConstructInPlace).
