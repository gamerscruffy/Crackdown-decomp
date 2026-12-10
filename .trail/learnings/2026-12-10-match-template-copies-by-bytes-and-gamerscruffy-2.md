---
title: "Match template copies by bytes and callees together, from real source files only"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 8, tokens: 17256 }
id: l-4417324d
scope: repo
status: active
replaces: l-5dce87f0
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - tools/objdiff_map.txt
---

## Decided
Many unmatched retail functions are template instantiations our build already emits; pair them automatically by bytes plus callee agreement instead of writing new source. Instantiations belong only in the source file of a real original owner.
## Tried and ruled out
A made-up file that only instantiates CRT string and stream templates: it matched about 30 functions but is not a retail source file, so it was removed. Pairing on bytes alone: unresolved branch targets are masked, so a wrong pairing counts as matched and forces other callers onto that address.
## Watch out
After adding map lines, compare the matched set against the previous build and drop the symbols that callers disagree with. Identical bodies for different element types get the name of the nearest source file.
In the code: work/automap2.py, work/offend.py (gitignored helpers), tools/objdiff_map.txt.
