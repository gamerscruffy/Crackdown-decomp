---
title: "Console command callbacks: toggle shape and GDb output helpers"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 27, tokens: 176128 }
id: l-f38302fc
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - src/shared/physics/vehiclepartnames.h
  - src/shared/character/cCharacterController.h
  - src/shared/character/cCharacterInterface.cpp
  - src/shared/fundamental/cRandManager.cpp
---

## Decided
- Console toggles that print ON/OFF match only when written as if/else on the OLD value with constant stores (`if (g) { g = false; Output(OFF); } else { g = true; Output(ON); }`); `g = !g` emits cntlzw and misses by 4-8 bytes.
- Retail 82321490 (GDb::ConsoleOutputChannel) and 82321630 (GDb::ConsoleOutputA) are defined in core/cDebugConsoleCommands3.cpp: while they were undefined, LTCG tail-called them and every caller diffed.
## Watch out
- Ghidra drops the scanned local in swscanf/cParser::HaveInt32 callbacks (shows `g = 0` or a constant); read the asm before trusting stored values or vararg arguments.
- Remaining todo callbacks (~115) are 200+ byte bodies: vtable calls on game objects, Havok filters, cString temporaries, tsm/front-end 8260xxxx family.
