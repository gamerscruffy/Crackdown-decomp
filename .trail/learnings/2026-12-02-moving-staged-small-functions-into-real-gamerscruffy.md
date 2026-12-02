---
title: "Moving staged small functions into real modules needs shape or string evidence, not address neighbours"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 7, tokens: 37975 }
id: l-155360be
scope: repo
status: active
src: agent
touches:
  - docs/REFERENCE.md
  - src/shared/core/HandSmall14.cpp
  - src/shared/core/HandSmall16.cpp
  - src/shared/core/HandSmall20.cpp
  - src/shared/core/HandSmall22.cpp
  - src/shared/script/ScriptGlue.cpp
  - work/reloc.py
  - work/mv5.py
---

## Decided
Staged small functions are moved into a real module file only when their shape, strings or source-path evidence says so. Rebuild after each move and confirm the matched total is unchanged.

## Tried and ruled out
Placing a function by the nearest retail-address anchor, or by "sandwiched between two functions of one source file": 225 of 565 staged functions qualified, but nearly all sat between generated bag files, and the nearest-neighbour directory was the catch-all core folder for 27 of 31. Only 4 landed in genuine module files, and one of those was not script-related.

## Watch out
Files written by the Write tool are CRLF: normalise line endings in any move script. Moved glue functions must take a void pointer for the VM argument, because the shared handle getter is declared that way.

In the code: work/reloc.py (dry-run finder), work/mv5.py (the move), src/shared/script/ScriptGlue.cpp (target for the 5 moved wrappers), docs/REFERENCE.md (HandSmall section).
