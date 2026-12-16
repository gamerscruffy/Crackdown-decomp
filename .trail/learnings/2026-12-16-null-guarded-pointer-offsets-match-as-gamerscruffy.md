---
title: Null-guarded pointer offsets match as a not-equal ternary
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 1, tokens: 0 }
id: l-c5a6e671
scope: repo
status: active
src: agent
---

## Decided
For `p ? p + N : 0` pointer adjusts in destructors write `(p != 0) ? p + N : (char*)0`.

## Tried and ruled out
`if (p == 0) r = 0;` after the add, and the `== 0 ? 0 : p+N` ternary, both swap the cmplwi/addi order. A separate bool temp was worse.

## Watch out
In the code: Dtor_82609E50 and Dtor_8264F4D8 in src/shared/core/DtorBodies.cpp went from 2-word diffs to MATCH.
