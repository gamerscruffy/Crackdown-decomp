---
title: "Match template copies by bytes and callees together, never by bytes alone"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 28, tokens: 168486 }
id: l-5dce87f0
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
---

## Decided
Many unmatched retail functions are template instantiations our build already emits; pair them automatically by bytes plus callee agreement instead of writing new source. Instantiating the CRT string and stream templates explicitly adds more.
## Tried and ruled out
Pairing on bytes alone: unresolved branch targets are masked, so a wrong pairing counts as matched and then forces every other caller onto that address (about 340 matches turned into diffs once). Explicitly instantiating the default-allocator wide string changes how two already matched members compile.
## Watch out
After adding map lines, compare the matched set against the previous build and drop the symbols that callers disagree with. Addresses loaded as constants are still masked, so identical bodies for different element types get the name of the nearest source file.
In the code: work/automap2.py, work/seed.py, work/solve.py, work/offend.py (gitignored helpers), tools/objdiff_map.txt, src/shared/fundamental/StdTemplates.cpp.
