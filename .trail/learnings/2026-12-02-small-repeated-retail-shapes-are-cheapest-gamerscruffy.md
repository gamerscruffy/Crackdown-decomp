---
title: Small repeated retail shapes are cheapest to recover by clustering and generating one function per member
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 31, tokens: 236262 }
id: l-d36c3d82
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/core/FreeStatics.cpp
  - src/shared/core/MultiVtableDeletingDtors.cpp
  - src/shared/core/ShutdownTails.cpp
  - src/shared/core/BodyOnlyDeletingDtors.cpp
  - src/shared/core/ErrorSetters.cpp
  - src/shared/core/PassThroughWrappers.cpp
  - src/shared/core/SlotDeletingDtors.cpp
---

## Decided
- Cluster todo functions by normalised opcode shape, read the varying words (vtable, global, callee), and emit one function per member; keep retail callees/globals as externs.
- ExposeRegisterSecond is __declspec(noinline): retail calls it out of line, our partial program inlined it (160 vs 132 bytes).
- Fun_Runtime::cMemoryBlock(p, eMemCtorType_New) + Deallocate() reproduces the inlined delete in deleting dtors.
## Tried and ruled out
- Secondary-base (this-0x7C) deleting dtors: retail keeps the null test of the adjusted pointer, ours folds it (108 vs 116 B); cast via unsigned, conditional adjust, forceinline outer function all failed. Left functional.
- `or r8,r8,r8` stubs: __emit(0x7D084378) is emitted before `li r3,1`, retail has it after. Left functional.
- vector<T*> families (82139D80) call out-of-line leaf helpers inside the function range; not attempted.
## Watch out
- Fun_Runtime types need the namespace prefix. Passing a call result through a named local fixed an arg-order scheduling diff (ErrorSetters).
In the code: src/shared/core/*DeletingDtors.cpp, src/shared/script/ExposedFunctionRegistrations.cpp
