---
title: Check matched rows against the build log after adding library mappings
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 1, tokens: 1757 }
id: l-be5963a1
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - HANDOFF.md
---

## Decided
Give a static that exists once per object file (narrow and wide CRT copies) one mapping line per copy, in link order, because a single line sends every copy to one address and that turned previously matched callers into one-word mismatches. After adding mappings, compare matched rows against the build log, because the status is sticky and a rising match total hid 25 broken rows.

## Watch out
Adding libraries can replace our own inline or template function with the library copy, because the linker keeps only one of them.

In the code: tools/objdiff_map.txt repeated name lines; work/chk_matched.py lists matched rows with no MATCH line.
