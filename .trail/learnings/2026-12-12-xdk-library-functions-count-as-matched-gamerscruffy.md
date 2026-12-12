---
title: XDK library functions count as matched only when the real library object is linked and the build compares it equal
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 1, tokens: 2443 }
id: l-03e1eab7
scope: repo
status: active
replaces: l-5d793698
src: agent
touches:
  - tools/objdiff_map.txt
  - HANDOFF.md
---

## Decided
- The owner asked for library-identical functions to be placed under src/ and marked matched as long as they are 100% identical. "Identical" means build.py prints MATCH (relocation targets checked), not the masked byte scan.
- There is no library source: each src/xdk/<lib>/<object>.cpp is only a manifest that makes the linker pull the shipped object. No XDK binaries are committed.
- Where a library object defines symbols our own C++ already defines, the C++ wins and the manifest is left as a comment.

In the code: `python -I work/libscan.py`, `python -I work/libplace.py <lib>...` (writes manifests and tools/objdiff_map.txt lines; the comparison includes any symbol listed there, even from a .lib), `python -I work/libfix.py` (turns off colliding manifests until the link is clean), work/liboff.py.

## Watch out
- Which of our functions get compared depends on tools/objdiff_map.txt; an empty map silently drops thousands of comparisons and looks like a regression.
- A colliding object can force a whole library out of the link when our own code is what pulls it.
