---
title: Newly instantiated container templates are only compared once their symbols are mapped and anchored
author: Gamerscruffy
date: 2026-12-21
branch: main
cost: { minutes: 1, tokens: 2006 }
id: l-35eb5284
scope: repo
status: active
src: agent
touches:
  - work/note_st.md
  - tools/objdiff_map.txt
  - tools/anchors.txt
  - functions.csv
---

## Decided
The SpeedTree vectors use a second allocator that calls FunMalloc (type 0x3E) with __FILE__/__LINE__ of Memory.h; one file instantiates std::vector over sized element stand-ins.
In the code: src/middleware/speedtree/SpeedTreeContainers.cpp. After registering names, add each mangled name (from build/undname.json) to tools/objdiff_map.txt and tools/anchors.txt, then run work/automap2.py write and a full runbuild --all --update.

## Tried and ruled out
Registering names in functions.csv alone: template members are flagged "f i" in the map and are silently not compared. Without anchoring, LTCG specialises _Buy and _Destroy to our few callers (136 vs 164 bytes).
Instantiating more cAllocator memory type and size pairs for the remaining callers of the out-of-line allocate(): zero new matches, at least one of their element types holds floats, not the unsigned stand-ins.
