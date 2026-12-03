---
title: Moving a matched deleting destructor out of a legacy file needs an objdiff map entry or it silently stops being compared
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 17, tokens: 245134 }
id: l-f2a63890
scope: repo
status: active
src: agent
touches:
  - src/shared/savegame/xenon/SG_X_cIORequest.h
  - src/shared/savegame/xenon/SG_X_cFile.h
  - src/shared/savegame/xenon/SG_X_cFile.cpp
  - src/shared/savegame/xenon/SG_X_cPtr.h
  - src/shared/savegame/xenon/SG_X_cIORequest.cpp
  - HANDOFF.md
  - tools/objdiff_map.txt
---

## Watch out
Legacy grab-bag files define deleting destructors as plain named functions (DeletingDtor_<addr>), which the build compares by name. Once the same destructor becomes a real class's compiler-generated `scalar deleting destructor' (map flag "f i"), pediff ignores it unless tools/objdiff_map.txt names it, so the row quietly falls from matched to functional and the matched total drops.

In the code: add "??_G<Class>@<Namespace>@@UAAPAXI@Z <ADDR>" (no 0x prefix) to tools/objdiff_map.txt, then build.py --update. Session 64: cIORequest 8254E9C0, cReadFileRequest 82551110, cWriteFileRequest 825515B0 went back to matched this way.
