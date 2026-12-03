---
title: "Trail's only-dir flag filters after walking the whole tree, so external code gets its own small index root"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 39, tokens: 106670 }
id: l-9336539e
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/crowd/hierarchy/hierarchyrtw.cpp
  - src/shared/crowd/hierarchy/hierarchyrtw.h
  - src/shared/crowd/rwstudio/cCrowdAnimResourceHandler.cpp
  - src/shared/crowd/rwstudio/cCrowdSkinResourceHandler.cpp
  - src/shared/damage/cDamageMorphManager.cpp
  - src/shared/damage/cDamageMorphManager.h
  - src/shared/gamerenderer/cClump.cpp
---

## Decided
- The CD2 decomp is indexed from its own root, a copy at E:\downloads\crackdown\cd2_decomp outside any git repo, and queried from Decomp with `trail grep X ../cd2_decomp`. The Decomp index stays src + tools.
## Tried and ruled out
- Building from the parent folder with `--only-dir Decomp/src --only-dir Decomp/orig/cd2_decomp`: the parent is not a git repo, so trail lists every file on disk (ISO extract, ghidra, orig/pdb_refs, xdk) before the only-dir filter, which is slow and looks like it indexes them.
- Rooting the index at Decomp/orig/cd2_decomp: git hides orig/ there, so trail indexes zero files.
## Watch out
- Build the copy with `--no-gitignore --no-ignore`; it writes about one card per source file (~1,560) under the copy only.
In the code: trail dist graph/build.js (walkDir then filterByOnlyDirs); docs/REFERENCE.md "trail has two indexes".
