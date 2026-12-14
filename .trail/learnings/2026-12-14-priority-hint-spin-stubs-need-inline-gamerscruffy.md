---
title: "Priority-hint spin stubs need inline assembly, not the emit intrinsic"
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 82, tokens: 766230 }
id: l-07105efb
scope: repo
status: active
src: agent
touches:
  - work/basecall.py
  - work/owners.py
  - work/add_init.py
  - work/comp_many.py
  - work/where.py
  - work/add_over4.py
  - work/add_over5.py
  - work/add_over6.py
  - HANDOFF.md
---

## Decided
- Write the tiny "return true with a priority hint" stubs as an `__asm` block (li then or). This matches retail's instruction order.
- Pool-owning list constructors match when the head and count are zeroed in the body and only pool and tail are in the initialiser list.
## Tried and ruled out
- `__emit` before `return 1`: the compiler always places the emitted word before the return value load.
- Retail's zero-extending register move (clrrwi) in smart-pointer release code: casts to integer types, 64-bit and pointer qualifiers did not produce it.
## Watch out
- When scanning orig/default.pe by address, file offset is the RVA, not the section raw offset.
In the code: src/shared/core/SpinReturnTrue.cpp, src/shared/fundamental/cQList.h, work/prop.py, work/clone.py.
