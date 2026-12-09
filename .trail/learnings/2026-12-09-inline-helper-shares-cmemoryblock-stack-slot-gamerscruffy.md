---
title: Inline helper shares cMemoryBlock stack slot; MakeNew early-return form matches
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 37, tokens: 147665 }
id: l-b7e4dcf7
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cLog.cpp
  - src/shared/gamerenderer/cLODClump.cpp
  - src/shared/gamerenderer/cMorphBufferManager.cpp
  - src/shared/crowd/rwstudio/cCrowdSkinResourceHandler.cpp
  - tools/pediff.py
  - src/shared/fundamental/cParser.cpp
  - src/shared/ai/AIUtil.cpp
---

## Decided
When a function with several inlined scoped cMemoryBlock locals has a frame too big, route each through one __forceinline helper: the locals then share a stack slot. A MakeNew stub that tests the pointer and returns null compiles to retail with `if (p) return f(p); return 0;`, not `p = f(p); return p;`.

## Watch out
Use tools/pediff.py build/cd.pe --fn X --diff for instant diffs after one build; left column is ours.

In the code: ClassFactoryMakers.cpp, cCrowdSkinResourceHandler.cpp.
