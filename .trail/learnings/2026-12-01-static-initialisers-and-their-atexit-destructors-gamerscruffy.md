---
title: "Static initialisers and their atexit destructors need explicit objdiff map lines, and cRandManager Register stays out of line"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 35, tokens: 214680 }
id: l-f64a71cc
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - src/shared/physics/vehiclepartnames.h
  - src/shared/character/cCharacterController.h
  - src/shared/character/cCharacterInterface.cpp
  - tools/objdiff_map.txt
  - src/shared/fundamental/cRandManager.cpp
  - src/shared/fundamental/cClass.h
---

## Decided
- Dynamic initialisers (??__E) and atexit destructors (??__F) of our statics are paired with retail rows only through tools/objdiff_map.txt lines (one per copy); naming the csv row "`dynamic initializer for 'X''" alone does not make pediff match them.
- cRandManager::Register/Unregister are __declspec(noinline): retail calls them from ~130 inlined cRandGen constructors (header static CHARACTER::gRandGen in character/characterconsts.h); with them inlinable none of the 63 copies matched, with noinline all did.
- Class inheritance registrars (child/parent RetClass + 2x cVector push_back + RecursivelyAddParent) are static Fun_Runtime::cInheritanceRegistrar objects appended to the child's .cpp; 223 generated, all match.
## Tried and ruled out
- Toggle-with-two-messages console commands (phy* in cDebugConsoleCommands_8249CFE8.cpp): if/else on the old value with constant stores gives 80 bytes, an int local for !flag 108; retail 96, `g = !g` 100. Left functional.
## Watch out
- cString arrays with partial initialisers (physics/vehiclepartnames.h) stay functional: retail inlines basic_string::_Tidy inside the compiler-generated construct/destruct loops, ours calls the noinline _Tidy specialisation.
- orig/default.pe is laid out raw == VA (offset = addr - 0x82000000); its section headers are stale, so do not map through them.
- build.py takes a lock on build/.lock so a subagent's build and ours serialise; a half-edited file from the other session still fails the shared compile.
In the code: tools/objdiff_map.txt, tools/build.py build_lock(), src/shared/fundamental/cRandManager.cpp, src/shared/fundamental/cClass.h
