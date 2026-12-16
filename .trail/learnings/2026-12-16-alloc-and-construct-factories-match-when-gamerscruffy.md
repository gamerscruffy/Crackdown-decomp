---
title: Alloc-and-construct factories match when the success path sits inside the null check
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 26, tokens: 90111 }
id: l-733ac7e1
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - docs/StaticCallPairNames.txt
  - functions.csv
  - src/shared/ai/cAiNodeFactories.cpp
  - src/shared/ai/cAiPathChecks.cpp
  - src/shared/ai/cAiPlayer.cpp
  - src/shared/core/StaticCallInits.cpp
  - src/shared/core/TrivialVirtualClasses.cpp
---

## Decided
Write pool-allocate factories as `p = alloc(n); if (p) { ctor(p, ...); vtbl store; return p; } return 0;`. Retail puts the constructor path first and the null return last, which this shape reproduces.

## Tried and ruled out
`if (!p) return 0;` as an early return gives a different branch layout (14 words differ).
Factories in 82A0xxxx to 82A4xxxx use cr0 compares and are not matchable (see docs/BLOCKED.md).

## Watch out
In the code: src/shared/ai/cAiNodeFactories.cpp has 12 matching examples. Unmodeled callees can be declared extern with a guessed signature, and the match still holds with calls unverified.
