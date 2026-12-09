---
title: A linear-search register function matched only with the count read once up front and an early return on hit
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 20, tokens: 156288 }
id: l-ad792d22
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/xui/XuiClassRegister.cpp
  - tools/objdiff_map.txt
  - tools/tuflags.txt
  - src/middleware/kynapse/ClassRegistrar.h
---

## Decided
For the Kynapse registrar's Register, cache the name pointer and then the item count before the loop, keep the loop condition on the member, and return from inside the loop on a hit. All 18 instantiations then match.
## Tried and ruled out
A break plus `if (i < count)` after the loop: adds one compare (204 vs 200 bytes) and a different register allocation.
## Watch out
The order of the two locals sets the order of the first instructions.
In the code: src/middleware/kynapse/ClassRegistrar.h
