---
title: "Retail inlines empty std::map construction around an out-of-line node allocate; model with forceinline explicit specialisations"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 22, tokens: 163623 }
id: l-9d324a76
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cClass.cpp
  - src/shared/fundamental/cThread.cpp
  - HANDOFF.md
  - tools/pediff.py
  - src/shared/fundamental/cLog.cpp
  - src/shared/fundamental/Memory.cpp
---

## Decided
- Function-local static maps (RetIDToClassMap 8237D4A0) and cThreadManager's ctor (823790B0) inline map(), _Tree(), _Init() and _Buynode(); only cAllocator::allocate (82711D00) is called. Our partial program leaves them out of line. Fix: explicit specialisations for that map's _Tmap_traits with __forceinline, stock VS2005 bodies (no EH, so _Buynode's try block is just the three constructs). _Buynode's return type _Nodeptr is protected, so its body is written into the _Init specialisation.
- Constructors that retail never emits out of line (cAllocationTypeSize, cMemoryLimit) are __forceinline in the .cpp.
- Loop shape: `unsigned int` index gives retail's count-down (ctr-style) loop where `int` walks pointers; an `int` index with `!=` gives cmpwi+bne where `<` gives blt. QueryPerformanceCounter into a LARGE_INTEGER local, then copied to the member, matches MemoryLimitInit.
- cFile::CreateDir matches only with one combined test: `if (narrowPath.c_str() == 0 || !CreateDirectoryA(...)) return false;`.

## Tried and ruled out
- cLog::OutputString (1 word, sthx base/index order): i[p], *(i+p), int index, != condition all unchanged.
- LockAccessToThreads: handle-array init order/locals unchanged (as earlier). InitString: push_back(pText) and named local unchanged.

## Watch out
- Python text-mode writes on Windows turn LF files into CRLF; run sed -i 's/\r$//' on edited files.

In the code: src/shared/fundamental/cClass.cpp, cThread.cpp, Memory.cpp, cFile.cpp; tools/pediff.py (PEDIFF_CONTEXT / PEDIFF_MAX)
