---
title: "The movable light class has no PDB or CD2 counterpart, so its names come from retail strings and CD2's successor class"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 21, tokens: 231039 }
id: l-acda6182
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/commandprocessor/cCommandProcessor.h
  - src/shared/commandprocessor/cConsoleCommand.cpp
  - src/shared/commandprocessor/cConsoleCommand.h
  - src/shared/vfx/cSkybox.cpp
  - src/shared/vfx/cSkybox.h
---

## Decided
- The class is GameRenderer::cMovableLight. The namespace comes from assert strings in the 2007 Release build (MAX_VEHICLE_PALETTE_COLOR); no PDB dump and not the CD2 decomp has the class.
- CD2 replaced it with cCD2Lighting (RuffKing/Burn dumps). That class has the same bases and the same "params[8] + current" block at +0x30, so it is the source for provisional names only; the sizes differ.
- Every attribute-handler class has the same three vtable slots after the ten modelled ones: +0x28 is Burn's AllocatedFromFixedPool (base body returns 0), +0x2C is RetClassName (returns the class name string), and +0x30 is Destruct (shared body: calls slot 0 with flags 0).
- Retail 82321728 is cConsoleCommand::Add, not a constructor: it returns void, and member commands are zeroed by the default constructor before it is called.

## Watch out
- HandleEvents, RetClassName and several small helpers have no .pdata, so fn.py cannot show them and they have no functions.csv row. Read them with ppcdis at a fixed instruction count.
- The 0x78-byte block built by 825B1EF8 belongs to vfx/cSkybox.cpp (it starts right after cSkidMarks), not to the movable light file.

In the code: vtables 820A41DC / 820A4210; work/cMovableLight.h.draft holds the drafted layout; `tools/ppcdis/target/release/ppcdis.exe orig/default.pe 0x823AAFD0 26`.
