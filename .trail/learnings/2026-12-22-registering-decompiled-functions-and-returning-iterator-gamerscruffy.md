---
title: Registering decompiled functions and returning iterator structs have two silent pitfalls
author: Gamerscruffy
date: 2026-12-22
branch: main
cost: { minutes: 1, tokens: 1351 }
id: l-be41c0a6
scope: repo
status: active
src: agent
---

## Decided
Iterator-like 8-byte structs returned through a hidden result pointer are declared with a user constructor.
## Watch out
- The registration script ignores addresses written with a 0x prefix, without any error.
- A plain 8-byte struct comes back in a register, so retail's hidden-pointer shape needs that constructor.
In the code: `src/shared/live/utility/XL_U_cRefPtr.cpp` (sPairIterator); registration is `work/reg.py ADDR=Name`.
