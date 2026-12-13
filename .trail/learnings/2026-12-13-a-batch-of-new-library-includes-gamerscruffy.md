---
title: "A batch of new library includes can break the link through a chain of objects, so drop only the culprit and retry"
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 7, tokens: 100298 }
id: l-162021e7
scope: repo
status: active
src: agent
touches:
  - work/libwhy.py
  - work/libiter.py
  - HANDOFF.md
---

## Decided
Settle ambiguous library candidates by building in rounds; on a link failure, trace the duplicate-definition object back through what referenced it, drop only that round's picks responsible, and retry.

## Tried and ruled out
Including every candidate at once with no collision handling: the link failed outright. A d3dx9 object needed XMemSize, which pulled the xapilib memory object, which redefines XMemAlloc/XMemFree that our own C++ already defines. The build log shows only the generic multiply-defined error.

## Watch out
Deleting files is blocked by a hook here, so a manifest that must be backed out is reduced to its header lines instead.

In the code: work/libiter.py (rounds), work/linkpulls.py writes the verbose link log to work/linkverb.txt with the culprit chain.
