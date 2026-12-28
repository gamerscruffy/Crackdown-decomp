---
title: "Full builds are slow because of the single-threaded LTCG link, not the surrounding scripts"
author: Gamerscruffy
date: 2026-12-28
branch: main
cost: { minutes: 58, tokens: 623626 }
id: l-2db290c8
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/middleware/kynapse/Agents.cpp
  - src/middleware/kynapse/Avoidance.cpp
  - src/middleware/kynapse/Filters.cpp
  - src/middleware/kynapse/Graph.cpp
  - src/shared/SpeedTree/cSpeedTree.cpp
  - src/shared/activitymanager/SpawnPoint/cSpawnPoint.cpp
  - src/shared/ai/cAiManager.cpp
---

## Decided
Leave the full LTCG build alone and run it once per batch, checking single files with the one-file compile. The old XDK linker generates all code itself on one thread.

Timed with no source changes (2026-12-28): staleness check of 1698 objects 1.2 s, LTCG link 90 s, compare 3.6 s.

In the code: tools/build.py link(); work/runbuild.py already speeds up the other steps.

## Tried and ruled out
LTCG-linking only a subset of objects is not a usable shortcut: inlining changes, so match results cannot be trusted (reasoned, not tried).

## Watch out
A link check without /GL into a separate object folder should be much faster for the functional pass, but is neither written nor measured.
