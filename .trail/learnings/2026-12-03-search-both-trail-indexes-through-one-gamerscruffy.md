---
title: Search both trail indexes through one wrapper instead of indexing Ghidra output
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 5, tokens: 21272 }
id: l-cc22408b
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/damage/cDamageMorphManager.cpp
  - src/shared/damage/cDamageMorphManager.h
  - src/shared/gamerenderer/cClump.cpp
  - src/shared/gamerenderer/cClump.h
  - src/shared/gamerenderer/cFrame.cpp
  - src/shared/gamerenderer/cFrameData.h
  - src/shared/gamerenderer/cFrameManager.cpp
---

## Decided
- The user chose to search the Decomp index (src + tools) and the CD2 decomp copy together through a small wrapper that runs the same trail grep/ask on each root; Ghidra output stays out of trail and is read per function with fn.py.
## Tried and ruled out
- Indexing Decomp/ghidra/decomp (~34k Ghidra C files) as a third index: slow to build, heavy on disk, would swamp ranking, and Ghidra names are the weakest evidence.
- The parent folder's .trail cache: a half-finished whole-tree build with cards but no graph, so trail cannot query it ("no graph"); the user is deleting it.
## Watch out
- trail takes one root per command, so a plain `trail grep` from Decomp never sees the CD2 index; use the wrapper when CD2 code matters.
In the code: tools/tsearch.py (`python -I tools/tsearch.py grep|ask [trail options] <pattern|query>`; CD2 searched with --no-refresh); docs/REFERENCE.md "trail has two indexes"; .claude/CLAUDE.md Workflow step 5.
