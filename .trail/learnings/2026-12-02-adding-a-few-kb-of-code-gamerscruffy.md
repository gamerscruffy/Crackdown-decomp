---
title: Adding a few KB of code flips LTCG inlining of AllocateNormal in matched functions
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 25, tokens: 53685 }
id: l-c71c25e2
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.h
---

## Watch out
Adding ~7 KB of new initialiser code made 144 already-matched functions (cAllocator<T>::allocate instances etc.) stop inlining AllocateNormal under /LTCG: not one bad function, a whole-program inlining budget (63 shutdown thunks passed, 64 failed; splitting across TUs did not help).
## Decided
Pin the retail-inlined body with __forceinline AllocateNormalForced, used by cAllocator::allocate, Memory.cpp and cLog.cpp.
## Tried and ruled out
Making plain AllocateNormal __forceinline everywhere (14 other matched functions still regress); bisecting for a bad function.
In the code: src/shared/fundamental/Memory.h; 14 rows (cStringc ctors, cSpew::RemoveInclusion, cRandManager::Create...) stay demoted to functional until the byte pass.
