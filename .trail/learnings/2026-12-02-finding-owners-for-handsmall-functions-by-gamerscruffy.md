---
title: Finding owners for HandSmall functions by caller or source path does not work
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 4, tokens: 65734 }
id: l-171d56b9
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Tried and ruled out
- Grouping the ~560 HandSmall functions by the class names of their callers: callers are almost all unnamed todo functions, so nothing groups.
- Mapping retail functions to source files via 2006 Release assert paths places only 386 functions, mostly the XDK shader compiler (compilertossm, linkedlist, xltconvert, compiledshader, cfg), which has paths but no class or method names anywhere. Naming them would be invention.

## Decided
- cRandGen is finished; no HandSmall function belongs to it.
- Next module should be a game module where the Burn PDB supplies method names and layouts can tie retail functions to them.

## Watch out
In the code: work/modmap.py needs an empty work/paths_ret.txt (touch it) and writes work/retail_files.csv.
