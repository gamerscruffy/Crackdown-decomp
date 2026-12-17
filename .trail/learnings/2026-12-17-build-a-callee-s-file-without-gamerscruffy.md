---
title: "Build a callee's file without link-time optimisation when linking it breaks its many callers"
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 14, tokens: 64992 }
id: l-2029c7b7
scope: repo
status: active
src: agent
touches:
  - tools/tuflags.txt
  - src/shared/rws/classfactory.cpp
  - HANDOFF.md
  - src/shared/rws/classfactory.h
  - src/shared/fundamental/Memory.h
---

## Decided
Factory registrar constructor/destructor are now built: the file gets /GL- so link-time code generation cannot drop the unused arguments at its ~190 callers.
## Tried and ruled out
Previously the bodies were left under #if 0, which kept callers matching but the two functions unbuilt.
## Watch out
Without /GL the compiler stops inlining across the file's own helpers: the map getter needed __declspec(noinline) to stay a call in the destructor.
In the code: tools/tuflags.txt, src/shared/rws/classfactory.cpp. Try the same before giving up on a "linking it breaks callers" case.
