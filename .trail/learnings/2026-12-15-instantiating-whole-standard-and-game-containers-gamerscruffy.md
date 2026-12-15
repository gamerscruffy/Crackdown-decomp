---
title: "Instantiating whole standard and game containers, then auto-matching our own linked build, names many unknown functions at once"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 22, tokens: 100059 }
id: l-4ef4ab87
scope: repo
status: active
src: agent
touches:
  - work/byname.py
  - tools/objdiff_map.txt
---

## Decided
Add explicit template instantiations (standard streams, containers, the game vector with its allocator ids), then let the auto-mapper compare every unmapped symbol in our link with unnamed retail functions by bytes and callees. One day's run added about 100 matches this way.
In the code: src/shared/core/StdContainers.cpp, StdFileBuf.cpp, src/shared/fundamental/cVectorInstances.cpp; `touch work/offend.txt; python work/automap2.py write`, then runbuild --all --update, repeat until "syms 0".

## Watch out
Inline and compiler-generated symbols are only compared when tools/objdiff_map.txt names them, so a member can be in the link and still show no result. A new instantiation can change inlining elsewhere and lose a few matches; compare the totals. Names on built-in element types may be folded copies of a game type.
