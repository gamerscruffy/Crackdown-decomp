---
title: Specialised constructors of a template are only compared when the general one is defined outside the class
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 25, tokens: 198146 }
id: l-10952c7e
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cQList.h
  - tools/pediff.py
  - src/shared/equipment/cAmmoBox.cpp
  - src/shared/fundamental/cPool.h
---

## Decided
The default constructor of the queue list template is declared in the class and defined below it, and the pool-allocating versions are explicit specialisations of it.
In the code: `src/shared/fundamental/cQList.h`, macros `QLIST_WITH_POOL_DECLARE` / `QLIST_WITH_POOL_CTOR`.

## Tried and ruled out
- Specialising a constructor whose general form is written inside the class: the linker map flags the result `f i` and `tools/pediff.py` silently skips it, so it is never compared.
- A derived "list with pool" class: it adds a second vtable store that retail does not have.

## Watch out
- Read pool item count and node size from the constants in retail's code; a scripted reading gave 1000 items of 0xFF8 bytes where the real list is 100 items of 0xA01C.
