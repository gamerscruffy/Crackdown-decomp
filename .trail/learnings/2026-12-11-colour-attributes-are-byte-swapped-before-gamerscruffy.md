---
title: Colour attributes are byte-swapped before their bytes are reordered
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 16, tokens: 138222 }
id: l-14c6e8b2
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/AIUtil.cpp
  - src/shared/character/cGlobalControlsProfile.cpp
  - src/shared/character/cGlobalControlsProfile.h
  - src/shared/core/cDebugConsoleCommands5.cpp
  - src/shared/gameobjectmanager/GOMManager.h
  - src/shared/gameobjectmanager/cGameObjectManager.cpp
---

## Decided
Attribute colours are swapped from little-endian first, then reordered to bytes 1,2,3,0. Both steps are needed.

## Watch out
When summarising handler cases from disassembly, do not filter out the rotate/move instructions as noise: that hid the swap, and the handler built green while storing wrong colours. A green build and a diff count do not check behaviour; compare function size and one full case against retail.

In the code: RotateColourBytes in src/shared/vfx/cAgencyVision.cpp (retail 825AB6C8, case at 825AB804).
