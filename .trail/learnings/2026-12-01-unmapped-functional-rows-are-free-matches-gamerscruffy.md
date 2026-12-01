---
title: Unmapped functional rows are free matches; cMemoryBlock ctor body order decides retail scheduling
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 18, tokens: 156979 }
id: l-d98b9dce
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/cPool.h
  - src/shared/fundamental/cLog.cpp
  - src/shared/fundamental/Memory.cpp
---

## Decided
- Before reshaping source, check that a "functional" row is even compared: pediff skips functions it cannot name (templates, overloads, C++-mangled dlmalloc statics, operator new/delete, dynamic initializers). Adding their mangled name to the name->address override map matched 17 functions with no code change.
- cMemoryBlock built from Normal attributes: assign the attributes in the constructor body, then set the type; from Contiguous: set the type, then assign. That order matches retail scheduling in FunMalloc_Contiguous, FunRealloc and both operator new.
- cPoolBase destructor and ReturnOne are called out of line in retail; pin them noinline.

## Watch out
- ~cVectorip<cSafeDeletablePointer<cBody>> (82375D48) calls a virtual destructor per element; our cSafeDeletablePointer has none, so pinning the vector destructor noinline alone does not match it.

In the code: tools/objdiff_map.txt, src/shared/fundamental/Memory.h (cMemoryBlock ctors), src/shared/fundamental/cPool.h
