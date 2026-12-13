---
title: Delete our hand-written XDK wrappers so the shipped library objects can link and match
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 1, tokens: 1060 }
id: l-c5d58c7b
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - src/shared/fundamental/Memory.cpp
---

## Decided
When a hand-written copy of an SDK function collides with the SDK's own object, the object stays unlinked and every function in it is lost. Removing the copy, and supplying the one game-side override the object expects (the size query for the memory hooks), linked the voice, UI, audio and online libraries and added several hundred matches.

## Tried and ruled out
The library matcher never retries objects it once switched off, so a clean rerun looked converged when it was not. Force the libraries by name.

## Watch out
Library functions are only compared when the mapping file lists them, even when the tracker already names them. Pruned tracker rows break the matcher until the scan is regenerated.

In the code: work/libiter.py (takes library names), work/libscan.py, work/linkpulls.py, tools/objdiff_map.txt, XMemSize in src/shared/fundamental/Memory.cpp.
