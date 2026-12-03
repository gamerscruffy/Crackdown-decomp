---
title: "Retail manager methods read the global instead of this, so write them that way"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 1, tokens: 1177 }
id: l-e9687e58
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cLODClumpManager.cpp
  - src/shared/fundamental/cPool.h
---

## Decided
- Retail's cLODClumpManager and cFrameManager methods never use `this`: they reload the global manager pointer, so write the C++ reading the global too. cClump::Init passes the global as `this` itself.
- cClump.cpp has its own file-static Ret_OK (83076354) and Ret_FAIL (82C4309C, value -1), as Burn declares them per file.
- The cPool constructor is __forceinline because retail inlines it into the manager Init functions. The frame pool's GetOne is a separate out-of-line function (823BE9D0), hence GetOneOutOfLine.

## Tried and ruled out
- Using `this` in those methods: the bytes show the global load instead.

## Watch out
- Branch order matters: AddExtraFrame only matched once the success path was written first.
In the code: src/shared/gamerenderer/cLODClumpManager.cpp, cFrameManager.cpp, cClump.cpp, src/shared/fundamental/cPool.h.
