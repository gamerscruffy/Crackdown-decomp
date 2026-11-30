---
title: Memory manager singleton is placement-constructed into static storage so it is never destroyed
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 4, tokens: 97174 }
id: l-cb02f709
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.cpp
---

## Decided
Retail cAllocationTypeSize::Instance (823807D0) constructs the object inline into a .bss block (82D81A08) behind a
function-local static pointer (guard bit 835CBA74, pointer 835CBA70) and registers no atexit entry, although Burn's
Mutex members have destructors. So it is written as `static storage + static T* p = new (storage) T`, not `static T s`.
## Watch out
The C-style allocators (FunMalloc/FunMalloc_Contiguous/FunRealloc/FunFree) are not in pdb_types.py's class output;
their names and full signatures (with ctorType/file/line) came from scanning Burn's PDB for mangled
`?Fun...@Fun_Runtime@@` strings. Callers still pass file/line in Final. FunRealloc passes ctor type 0 literally.
In the code: src/shared/fundamental/Memory.cpp (cAllocationTypeSize::Instance, FunRealloc).
