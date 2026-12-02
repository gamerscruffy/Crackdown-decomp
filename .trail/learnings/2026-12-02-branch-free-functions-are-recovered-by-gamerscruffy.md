---
title: "Branch-free functions are recovered by symbolically executing their instructions into C, not by hand"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 31, tokens: 262511 }
id: l-a99ae5e9
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/core/LinearFuncs2.cpp
  - tools/scratch_gen/gen10.py
  - tools/scratch_gen/gen9.py
  - tools/scratch_gen/lib.py
  - tools/scratch_gen/lin.py
  - tools/scratch_gen/sym.py
  - tools/scratch_gen/unren.py
---

## Decided
Straight-line todo functions (no branches) are decompiled by a symbolic executor that tracks registers as expressions, treats stack-address arguments as a local char array, and infers call arity from registers set up since the last call and not yet consumed. About 56% of generated functions matched on the first runs.

## Tried and ruled out
Calibrating stack-frame size by compiling many arrays and reading the map: the map addresses did not line up with cd.pe, so output was garbage. Use the empirical rule instead.

## Watch out
Stack local sizing: if frame-0x50 <= 0x10 use max(need,4), else frame-0x50-16. Address constants in 0x82000000-0x83FFFFFF must be extern symbols, not hex literals, or the compiler emits lis/ori instead of lis/addi. Joining statement text for a used-variable regex needs a separator or v3 glues onto the next token. A global hook blocks some python heredocs as false-positive deletes; use the Edit tool.
In the code: tools/scratch_gen/lin.py, gen10.py, gen9.py, unren.py; output src/shared/core/LinearFuncs*.cpp.
