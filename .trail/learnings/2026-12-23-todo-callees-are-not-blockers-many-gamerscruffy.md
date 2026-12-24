---
title: Todo callees are not blockers; many BLOCKED.md entries are stale
author: Gamerscruffy
date: 2026-12-23
branch: main
cost: { minutes: 1, tokens: 0 }
id: l-80689468
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - docs/BLOCKED.md
  - src/shared/animation/cAnimActions.cpp
---

## Decided
Declare todo callees as extern sub_ADDR (one arity per address) and write the function anyway, because a todo callee only needs a declaration to compile. Re-check status in functions.csv before trusting a BLOCKED.md line, since many are stale (e.g. 821388E8 was already functional).

## Watch out
work/reg.py ignores a 0x prefix on ADDR without any error, so the function stays todo; it prints nothing on success, so verify with grep in functions.csv. cAnimActions.cpp holds about 20 foreign classes, so adding to it breaks the owner-file rule.

In the code: docs/BLOCKED.md, work/reg.py, src/shared/animation/cAnimActions.cpp
