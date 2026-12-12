---
title: XDK library code must be built without LTCG and size-optimised to match retail
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 9, tokens: 146142 }
id: l-6b5b969f
scope: repo
status: active
src: agent
touches:
  - work/fix_paths.py
  - work/slotnames.py
  - src/xdk/xonline/xsession.cpp
  - tools/tuflags.txt
  - HANDOFF.md
  - src/shared/core/SingletonDeletingDtors.cpp
  - src/shared/live/utility/XL_U_cSingleton.h
---

## Decided
Static XDK library functions live under src/xdk/ and get their own compiler flags: not link-time codegen, optimise for size. Why: the retail game is speed-optimised LTCG, but Microsoft's libraries are not; their prologues call the shared register-save helpers. The first thin wrapper matched exactly once built this way.

In the code: tools/tuflags.txt line `xdk/ /GL- /O1`; first example src/xdk/xonline/xsession.cpp (XSessionStart, MATCH).

## Watch out
The supplied XDK has only win32 headers, so Xbox API prototypes and XAM import names are declared locally in each file.
