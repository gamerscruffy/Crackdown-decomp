---
title: Console command handlers get their real names from the registration calls in the retail image
author: Gamerscruffy
date: 2026-12-22
branch: main
cost: { minutes: 57, tokens: 405904 }
id: l-9f959344
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/ai/navigationmanager/cNavNodeXml.cpp
  - src/shared/fundamental/Memory.h
  - src/shared/core/cDebugConsoleCommands6.cpp
  - src/shared/xuifrontend/cXUIFrontEnd.cpp
  - src/shared/fundamental/cRandGen.h
  - src/shared/vfx/cAmbientVFXManager.cpp
---

## Decided
Name todo handlers by scanning every call to the console command registration: the name string and handler address are loaded into registers just before the call. About 80 handlers that looked anonymous had names this way, and many are short.
## Tried and ruled out
Naming a handler from its output message: two water-box teleport commands print nearly the same text but have four different registered names, and the guess was wrong.
## Watch out
Handlers find the local player through different globals (82DE3F3C, or 82DE27E4+0x418+0x1DC); read the disassembly, not the decompiler. A registration with `tail` on the output of work/reg.py can fail unnoticed; check the functions.csv row.
In the code: work/cmdscan.py lists the todo handlers with names (default.pe is a flat image: file offset = address - 0x82000000).
