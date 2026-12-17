---
title: "Don't give an unnamed function a library name when several library functions have identical code"
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 39, tokens: 248035 }
id: l-7e2cea8c
scope: repo
status: active
src: agent
touches:
  - src/xdk/d3dx9/cline.cpp
  - work/libmark.py
  - src/shared/ai/cAiObstacleHolder.h
  - src/shared/ai/cAiObstacleHolder.cpp
  - src/shared/vfx/texfile.cpp
  - work/registrars.py
  - work/strrefs.py
  - work/pairs.py
  - HANDOFF.md
---

## Decided
Library functions linked into the build are marked functional in the tracker, but only when the retail address has a single possible name.

## Tried and ruled out
Taking the first candidate name for code identical to several library functions, and adding it to the comparison map: one wrong pick made seven previously matching callers differ, so the names and map lines were reverted.

## Watch out
Compare the full-build match count after naming work; a wrong name only shows up in the callers.

In the code: work/libmark.py (needs a candidate-count check from work/libscan.csv before running with write), tools/objdiff_map.txt.
