---
title: Clone functions with unknown owners are not kept as address-named matches
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 1, tokens: 805 }
id: l-7cae7ae6
scope: repo
status: active
src: agent
touches:
  - src/shared/core/StaticContainerDtors.cpp
  - src/shared/core/HandSmall13.cpp
  - tools/pediff.py
  - functions.csv
---

## Decided
The user will remove the clone matches made by copying already-matched helpers into new by-shape files with address-suffixed names. The project rules forbid grab-bag files and placeholder names; spend matching effort on real-named functions in their owner class files, even though clones match on the first build.
## Tried and ruled out
Keeping them as placeholders like the older by-shape files: offered, user chose removal.
## Watch out
Shape-twin search finds many cheap matches; only use it when the owner class and a real name can be identified.
In the code: src/shared/core/StaticContainerDtors.cpp (older by-shape precedent), src/shared/core/HandSmall13.cpp, tools/pediff.py (names come from functions.csv).
